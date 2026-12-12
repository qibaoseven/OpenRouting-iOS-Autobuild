#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowDisplayMisc : public gui::BoardSavableSubWindow {
public:
    WindowDisplayMisc(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    gui::BoardPanel* panel = nullptr;
    java::swing::JRadioButton* small_cursor_checkbox = nullptr;
    java::swing::JRadioButton* big_cursor_checkbox = nullptr;
    java::swing::JRadioButton* rotation_none_checkbox = nullptr;
    java::swing::JRadioButton* rotation_90_degree_checkbox = nullptr;
    java::swing::JRadioButton* rotation_180_degree_checkbox = nullptr;
    java::swing::JRadioButton* rotation_270_degree_checkbox = nullptr;
    java::swing::JRadioButton* mirror_none_checkbox = nullptr;
    java::swing::JRadioButton* vertical_mirror_checkbox = nullptr;
    java::swing::JRadioButton* horizontal_mirror_checkbox = nullptr;
    QSlider* auto_layer_dim_slider = nullptr;
    static constexpr int32_t MAX_SLIDER_VALUE = 100;
    using gui::BoardSavableSubWindow::refresh;
    WindowDisplayMisc() = default;
    virtual ~WindowDisplayMisc() = default;
};
class WindowDisplayMisc_SmallCursorListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_SmallCursorListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_SmallCursorListener() = default;
    virtual ~WindowDisplayMisc_SmallCursorListener() = default;
};
class WindowDisplayMisc_BigCursorListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_BigCursorListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_BigCursorListener() = default;
    virtual ~WindowDisplayMisc_BigCursorListener() = default;
};
class WindowDisplayMisc_RotationNoneListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_RotationNoneListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_RotationNoneListener() = default;
    virtual ~WindowDisplayMisc_RotationNoneListener() = default;
};
class WindowDisplayMisc_Rotation90Listener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_Rotation90Listener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_Rotation90Listener() = default;
    virtual ~WindowDisplayMisc_Rotation90Listener() = default;
};
class WindowDisplayMisc_Rotation180Listener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_Rotation180Listener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_Rotation180Listener() = default;
    virtual ~WindowDisplayMisc_Rotation180Listener() = default;
};
class WindowDisplayMisc_Rotation270Listener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_Rotation270Listener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_Rotation270Listener() = default;
    virtual ~WindowDisplayMisc_Rotation270Listener() = default;
};
class WindowDisplayMisc_MirrorNoneListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_MirrorNoneListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_MirrorNoneListener() = default;
    virtual ~WindowDisplayMisc_MirrorNoneListener() = default;
};
class WindowDisplayMisc_VerticalMirrorListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_VerticalMirrorListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_VerticalMirrorListener() = default;
    virtual ~WindowDisplayMisc_VerticalMirrorListener() = default;
};
class WindowDisplayMisc_HorizontalMirrorListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowDisplayMisc_HorizontalMirrorListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_HorizontalMirrorListener() = default;
    virtual ~WindowDisplayMisc_HorizontalMirrorListener() = default;
};
class WindowDisplayMisc_SliderChangeListener : public virtual java::lang::Object {
public:
    gui::WindowDisplayMisc* this$0 = nullptr;
    virtual void stateChanged(javax::swing::event::ChangeEvent* evt);
    WindowDisplayMisc_SliderChangeListener(gui::WindowDisplayMisc* p_this$0);
    WindowDisplayMisc_SliderChangeListener() = default;
    virtual ~WindowDisplayMisc_SliderChangeListener() = default;
};
}
