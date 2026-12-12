#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowVisibility.h"
namespace gui {
class WindowObjectVisibility : public gui::WindowVisibility {
public:
    static gui::WindowObjectVisibility* get_instance(gui::BoardFrame* p_board_frame);
    WindowObjectVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr);
    virtual void refresh();
    virtual void set_changed_value(int32_t p_index, double p_value);
    using gui::BoardSavableSubWindow::refresh;
    using gui::WindowVisibility::set_changed_value;
    WindowObjectVisibility() = default;
    virtual ~WindowObjectVisibility() = default;
};
}
