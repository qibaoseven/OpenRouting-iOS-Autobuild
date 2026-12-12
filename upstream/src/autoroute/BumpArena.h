#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <new>
#include <vector>

namespace autoroute {

// Bump allocator. reset() drops every block. Individual free is a no-op so a
// connection graph can be released the way the Java collector drops it.
class BumpArena {
public:
    void* alloc(std::size_t n, std::size_t align);
    void reset();
    bool contains(const void* p) const;
    std::size_t mark() const;
    void release(std::size_t mark);

    static void bind_conn(BumpArena* arena);
    static void unbind_conn(BumpArena* arena);
    static BumpArena* conn();
    static bool conn_contains(const void* p);
    static std::size_t conn_reserved();
    std::size_t reserved() const;

    static BumpArena& scratch();
    static std::size_t scratch_mark();
    static void scratch_release(std::size_t mark);
    static bool scratch_contains(const void* p);
    static void suspend_scratch();
    static void resume_scratch();

private:
    struct Block {
        char* data = nullptr;
        std::size_t cap = 0;
    };
    std::vector<Block> blocks_;
    std::size_t index_ = 0;
    std::size_t offset_ = 0;
    std::size_t used_ = 0;
    void add_block(std::size_t n);
};

struct ScratchScope {
    std::size_t mark;
    bool armed;
    explicit ScratchScope(bool capture = true);
    ~ScratchScope();
};

bool scratch_capture_on();

template <class T, class... Args>
T* scratch_new(Args&&... args)
{
    void* mem = BumpArena::scratch().alloc(sizeof(T), alignof(T));
    return new (mem) T(std::forward<Args>(args)...);
}

inline void* conn_alloc(std::size_t n)
{
    if (BumpArena* arena = BumpArena::conn())
        return arena->alloc(n, alignof(std::max_align_t));
    return ::operator new(n);
}

inline void conn_free(void* p) noexcept
{
    if (p == nullptr || BumpArena::conn_contains(p) || BumpArena::scratch_contains(p))
        return;
    ::operator delete(p);
}

#define FR_CONN_ARENA_OBJECT \
    void* operator new(std::size_t n) { return autoroute::conn_alloc(n); } \
    void operator delete(void* p) noexcept { autoroute::conn_free(p); } \
    void operator delete(void* p, std::size_t) noexcept { autoroute::conn_free(p); }

#define FR_SCRATCH_OBJECT \
    void* operator new(std::size_t n) { \
        if (autoroute::scratch_capture_on()) \
            return autoroute::BumpArena::scratch().alloc(n, alignof(std::max_align_t)); \
        return ::operator new(n); \
    } \
    void operator delete(void* p) noexcept { autoroute::conn_free(p); } \
    void operator delete(void* p, std::size_t) noexcept { autoroute::conn_free(p); }

}
