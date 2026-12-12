#pragma once

#include "jcompat/jcompat.h"

#include <cstddef>
#include <unordered_map>
#include <unordered_set>

namespace board {
class BasicBoard;
}

// With FR_DEBUG_LEAKS set, living instances register themselves. report() marks what
// the board still reaches and prints, per class, the objects nothing registered still points at.
class debugMemoryLeak {
public:
    class Mark {
    public:
        void edge(debugMemoryLeak* target);
    private:
        friend class debugMemoryLeak;
        explicit Mark(void* walk);
        void* walk_;
    };

    debugMemoryLeak();
    debugMemoryLeak(const debugMemoryLeak&);
    debugMemoryLeak& operator=(const debugMemoryLeak&);
    virtual ~debugMemoryLeak();

    virtual void trace(Mark& mark);
    virtual const char* type_name() const;
    void root_callers(void** a, void** b) const
    {
        *a = caller_[0];
        *b = caller_[1];
    }

    static void report(board::BasicBoard* board);
    static void dump_tree(board::BasicBoard* board);
    static void keep(debugMemoryLeak* obj);
    static void clear_keep();
    static void hold(debugMemoryLeak* obj);

private:
    static void mark_reachable(board::BasicBoard* board, std::unordered_set<debugMemoryLeak*>& marked,
        std::unordered_map<debugMemoryLeak*, debugMemoryLeak*>* parent = nullptr);

private:
    void* caller_[2] = {};
};

template <typename T>
void debugMemoryLeak_trace_ptr(debugMemoryLeak::Mark& mark, T* obj)
{
    mark.edge(dynamic_cast<debugMemoryLeak*>(obj));
}

template <typename T>
void debugMemoryLeak_trace_arr(debugMemoryLeak::Mark& mark, java::Array<T*>& arr)
{
    for (int32_t i = 0; i < arr.length; ++i)
        debugMemoryLeak_trace_ptr(mark, arr[i]);
}
