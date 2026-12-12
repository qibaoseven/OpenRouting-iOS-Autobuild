#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class IdNoGenerator : public virtual java::lang::Object {
public:
    virtual int32_t new_no() = 0;
    virtual int32_t max_generated_no() = 0;
    virtual ~IdNoGenerator() = default;
};
}
