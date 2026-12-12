#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowVisibility.h"
namespace gui {
class WindowLayerVisibility : public gui::WindowVisibility {
public:
    static gui::WindowLayerVisibility* get_instance(gui::BoardFrame* p_board_frame);
    WindowLayerVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr);
    virtual void set_changed_value(int32_t p_index, double p_value);
    virtual void set_all_minimum();
    virtual void refresh();
    using gui::BoardSavableSubWindow::refresh;
    using gui::WindowVisibility::set_all_minimum;
    using gui::WindowVisibility::set_changed_value;
    WindowLayerVisibility() = default;
    virtual ~WindowLayerVisibility() = default;
};
}
