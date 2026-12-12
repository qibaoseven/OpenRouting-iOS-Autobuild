#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveActionThread.h"
namespace interactive {
class BatchAutorouterThread : public interactive::InteractiveActionThread {
public:
    BatchAutorouterThread(interactive::BoardHandling* p_board_handling);
    virtual void thread_action();
    virtual void draw(java::awt::Graphics* p_graphics);
    using interactive::InteractiveActionThread::thread_action;
    using interactive::InteractiveActionThread::draw;
    BatchAutorouterThread() = default;
    virtual ~BatchAutorouterThread() = default;
};
}
