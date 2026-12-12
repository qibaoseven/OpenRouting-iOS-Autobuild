#pragma once
#include "gui/BoardSubWindow.h"

namespace gui {
class WindowMessage : public gui::BoardSubWindow {
public:
    static gui::WindowMessage* show(QString p_message);
    static gui::WindowMessage* show(java::Array<QString> p_messages);
    static bool confirm(QString p_message);
    static void ok(QString p_message);
    WindowMessage(java::Array<QString> p_message_arr);
    WindowMessage() = default;
    virtual ~WindowMessage() = default;
};
}
