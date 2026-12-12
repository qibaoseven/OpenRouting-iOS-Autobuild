#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/BoardObservers.h"
namespace board {
class BoardObserverAdaptor : public virtual java::lang::Object, public virtual board::BoardObservers {
public:
    virtual void notify_deleted(board::Item* p_item);
    virtual void notify_changed(board::Item* p_item);
    virtual void notify_new(board::Item* p_item);
    virtual void notify_moved(board::Component* p_component);
    virtual void activate();
    virtual void deactivate();
    virtual bool is_active();
    bool active = false;
    using board::BoardObservers::notify_moved;
    BoardObserverAdaptor();
    virtual ~BoardObserverAdaptor() = default;
};
}
