#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class Stoppable : public virtual java::lang::Object {
public:
    virtual void request_stop() = 0;
    virtual bool is_stop_requested() = 0;
    virtual ~Stoppable() = default;
};
}
