#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class TimeLimit : public virtual java::lang::Object {
public:
    TimeLimit(int32_t p_milli_seconds);
    virtual bool limit_exceeded();
    virtual void muultiply(double p_factor);
    int64_t time_stamp = 0;
    int32_t time_limit = 0;
    TimeLimit() = default;
    virtual ~TimeLimit() = default;
};
}
