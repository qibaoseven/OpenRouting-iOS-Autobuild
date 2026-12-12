#include "autoroute/BumpArena.h"

#include <atomic>
#include <cstdlib>

namespace autoroute {
namespace {
thread_local BumpArena* g_conn = nullptr;
std::atomic<std::size_t> g_conn_reserved{0};
thread_local int g_scratch_suspend = 0;
thread_local int g_scratch_capture = 0;
BumpArena& scratch_instance()
{
    static thread_local BumpArena arena;
    return arena;
}
}

void BumpArena::add_block(std::size_t n)
{
    std::size_t cap = 1u << 20;
    if (n > cap)
        cap = n;
    Block block;
    block.data = static_cast<char*>(std::malloc(cap));
    block.cap = block.data ? cap : 0;
    blocks_.push_back(block);
    if (g_conn == this)
        g_conn_reserved.store(reserved(), std::memory_order_relaxed);
}

void* BumpArena::alloc(std::size_t n, std::size_t align)
{
    if (n == 0)
        n = 1;
    if (align == 0)
        align = 1;
    if (blocks_.empty())
        add_block(n + align);
    for (;;) {
        std::size_t base = reinterpret_cast<std::size_t>(blocks_[index_].data);
        std::size_t aligned = (base + offset_ + align - 1) & ~(align - 1);
        std::size_t start = aligned - base;
        if (blocks_[index_].data && start + n <= blocks_[index_].cap) {
            offset_ = start + n;
            used_ += n;
            return blocks_[index_].data + start;
        }
        if (index_ + 1 < blocks_.size()) {
            ++index_;
            offset_ = 0;
            continue;
        }
        add_block(n + align);
        index_ = blocks_.size() - 1;
        offset_ = 0;
    }
}

std::size_t BumpArena::reserved() const
{
    std::size_t n = 0;
    for (const Block& block : blocks_)
        n += block.cap;
    return n;
}

void BumpArena::reset()
{
    for (Block& block : blocks_)
        std::free(block.data);
    blocks_.clear();
    index_ = 0;
    offset_ = 0;
    used_ = 0;
    if (g_conn == this)
        g_conn_reserved.store(0, std::memory_order_relaxed);
}

bool BumpArena::contains(const void* p) const
{
    if (p == nullptr)
        return false;
    auto addr = reinterpret_cast<const char*>(p);
    for (const Block& block : blocks_) {
        if (block.data && addr >= block.data && addr < block.data + block.cap)
            return true;
    }
    return false;
}

std::size_t BumpArena::mark() const
{
    return (index_ << 32) | static_cast<std::uint32_t>(offset_);
}

void BumpArena::release(std::size_t mark)
{
    index_ = mark >> 32;
    offset_ = mark & 0xffffffffu;
}

void BumpArena::bind_conn(BumpArena* arena) { g_conn = arena; }
void BumpArena::unbind_conn(BumpArena* arena)
{
    if (g_conn == arena)
        g_conn = nullptr;
}
BumpArena* BumpArena::conn() { return g_conn; }
std::size_t BumpArena::conn_reserved()
{
    return g_conn_reserved.load(std::memory_order_relaxed);
}
bool BumpArena::conn_contains(const void* p) { return g_conn && g_conn->contains(p); }

BumpArena& BumpArena::scratch() { return scratch_instance(); }
std::size_t BumpArena::scratch_mark()
{
    if (g_scratch_suspend > 0)
        return scratch_instance().used_;
    return scratch_instance().mark();
}
void BumpArena::scratch_release(std::size_t mark)
{
    if (g_scratch_suspend > 0)
        return;
    scratch_instance().release(mark);
}
bool BumpArena::scratch_contains(const void* p)
{
    return scratch_instance().contains(p);
}
void BumpArena::suspend_scratch() { ++g_scratch_suspend; }
void BumpArena::resume_scratch()
{
    if (g_scratch_suspend > 0)
        --g_scratch_suspend;
}

ScratchScope::ScratchScope(bool capture)
    : mark(BumpArena::scratch_mark()), armed(capture)
{
    if (armed)
        ++g_scratch_capture;
}

ScratchScope::~ScratchScope()
{
    if (armed)
        --g_scratch_capture;
    BumpArena::scratch_release(mark);
}

bool scratch_capture_on()
{
    return g_scratch_capture > 0 && g_scratch_suspend == 0;
}

}
