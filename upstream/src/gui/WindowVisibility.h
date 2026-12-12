#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include "gui/BoardSavableSubWindow.h"

namespace gui {
class WindowVisibility : public gui::BoardSavableSubWindow {
public:
    WindowVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr);
    virtual void set_slider_value(int32_t p_no, double p_value);
    virtual interactive::BoardHandling* get_board_handling();
    virtual void set_all_minimum();
    virtual void set_all_maximum();
    virtual void set_changed_value(int32_t p_index, double p_value) = 0;
    gui::BoardPanel* board_panel = nullptr;
    QLabel* header_message = nullptr;
    java::Array<QLabel*> message_arr{};
    java::Array<QSlider*> slider_arr{};
    static constexpr int32_t MAX_SLIDER_VALUE = 100;
    WindowVisibility() = default;
    virtual ~WindowVisibility() = default;
};
}
