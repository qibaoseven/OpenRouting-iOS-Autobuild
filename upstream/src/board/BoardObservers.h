#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/Observers.h"
namespace board {
class BoardObservers : public virtual java::lang::Object, public virtual datastructures::Observers<board::Item*> {
public:
    virtual void notify_moved(board::Component* p_component) = 0;
    virtual ~BoardObservers() = default;
};
}
