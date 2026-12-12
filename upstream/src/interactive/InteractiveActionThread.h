#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/Stoppable.h"
#include "interactive/InteractiveActionThread.h"
namespace interactive {
class InteractiveActionThread : public java::lang::Thread, public virtual datastructures::Stoppable {
public:
    static interactive::InteractiveActionThread* get_autoroute_instance(interactive::BoardHandling* p_board_handling);
    static interactive::InteractiveActionThread* get_batch_autorouter_instance(interactive::BoardHandling* p_board_handling);
    static interactive::InteractiveActionThread* get_fanout_instance(interactive::BoardHandling* p_board_handling);
    static interactive::InteractiveActionThread* get_pull_tight_instance(interactive::BoardHandling* p_board_handling);
    static interactive::InteractiveActionThread* get_read_logfile_instance(interactive::BoardHandling* p_board_handling, java::io::InputStream* p_input_stream);
    InteractiveActionThread(interactive::BoardHandling* p_board_handling);
    virtual void thread_action() = 0;
    virtual void run();
    virtual void request_stop();
    virtual bool is_stop_requested();
    virtual void draw(java::awt::Graphics* p_graphics);
    bool stop_requested = false;
    interactive::BoardHandling* hdlg = nullptr;
    InteractiveActionThread();
    virtual ~InteractiveActionThread() = default;
};
class InteractiveActionThread_AutorouteThread : public interactive::InteractiveActionThread {
public:
    InteractiveActionThread_AutorouteThread(interactive::BoardHandling* p_board_handling);
    virtual void thread_action();
    using interactive::InteractiveActionThread::thread_action;
    InteractiveActionThread_AutorouteThread() = default;
    virtual ~InteractiveActionThread_AutorouteThread() = default;
};
class InteractiveActionThread_FanoutThread : public interactive::InteractiveActionThread {
public:
    InteractiveActionThread_FanoutThread(interactive::BoardHandling* p_board_handling);
    virtual void thread_action();
    using interactive::InteractiveActionThread::thread_action;
    InteractiveActionThread_FanoutThread() = default;
    virtual ~InteractiveActionThread_FanoutThread() = default;
};
class InteractiveActionThread_PullTightThread : public interactive::InteractiveActionThread {
public:
    InteractiveActionThread_PullTightThread(interactive::BoardHandling* p_board_handling);
    virtual void thread_action();
    using interactive::InteractiveActionThread::thread_action;
    InteractiveActionThread_PullTightThread() = default;
    virtual ~InteractiveActionThread_PullTightThread() = default;
};
class InteractiveActionThread_ReadLogfileThread : public interactive::InteractiveActionThread {
public:
    InteractiveActionThread_ReadLogfileThread(interactive::BoardHandling* p_board_handling, java::io::InputStream* p_input_stream);
    virtual void thread_action();
    java::io::InputStream* input_stream = nullptr;
    using interactive::InteractiveActionThread::thread_action;
    InteractiveActionThread_ReadLogfileThread() = default;
    virtual ~InteractiveActionThread_ReadLogfileThread() = default;
};
}
