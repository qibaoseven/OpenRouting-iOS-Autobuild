#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowMoveParameter : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777207LL;
    WindowMoveParameter(gui::BoardFrame* p_board_frame);
    virtual void set_horizontal_grid_field(double p_value);
    virtual void set_vertical_grid_field(double p_value);
    interactive::BoardHandling* board_handling = nullptr;
    java::swing::JFormattedTextField* horizontal_grid_field = nullptr;
    java::swing::JFormattedTextField* vertical_grid_field = nullptr;
    bool key_input_completed = false;
    java::swing::JRadioButton* zoom_button = nullptr;
    java::swing::JRadioButton* rotate_button = nullptr;
    WindowMoveParameter();
    virtual ~WindowMoveParameter() = default;
};
class WindowMoveParameter_HorizontalGridFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowMoveParameter_HorizontalGridFieldKeyListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_HorizontalGridFieldKeyListener() = default;
    virtual ~WindowMoveParameter_HorizontalGridFieldKeyListener() = default;
};
class WindowMoveParameter_HorizontalGridFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowMoveParameter_HorizontalGridFieldFocusListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_HorizontalGridFieldFocusListener() = default;
    virtual ~WindowMoveParameter_HorizontalGridFieldFocusListener() = default;
};
class WindowMoveParameter_VerticalGridFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowMoveParameter_VerticalGridFieldKeyListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_VerticalGridFieldKeyListener() = default;
    virtual ~WindowMoveParameter_VerticalGridFieldKeyListener() = default;
};
class WindowMoveParameter_VerticalGridFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowMoveParameter_VerticalGridFieldFocusListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_VerticalGridFieldFocusListener() = default;
    virtual ~WindowMoveParameter_VerticalGridFieldFocusListener() = default;
};
class WindowMoveParameter_ZoomButtonListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowMoveParameter_ZoomButtonListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_ZoomButtonListener() = default;
    virtual ~WindowMoveParameter_ZoomButtonListener() = default;
};
class WindowMoveParameter_RotateButtonListener : public virtual java::lang::Object {
public:
    gui::WindowMoveParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowMoveParameter_RotateButtonListener(gui::WindowMoveParameter* p_this$0);
    WindowMoveParameter_RotateButtonListener() = default;
    virtual ~WindowMoveParameter_RotateButtonListener() = default;
};
}
