#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
template<typename ObjectType>
class Observers : public virtual java::lang::Object {
public:
    virtual void notify_deleted(ObjectType p_object) = 0;
    virtual void notify_changed(ObjectType p_object) = 0;
    virtual void notify_new(ObjectType p_object) = 0;
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual bool is_active() = 0;
    virtual ~Observers() = default;
};

}
