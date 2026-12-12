#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowRouteDetail : public gui::BoardSavableSubWindow {
public:
    WindowRouteDetail(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    interactive::BoardHandling* board_handling = nullptr;
    QSlider* accuracy_slider = nullptr;
    java::swing::JRadioButton* on_button = nullptr;
    java::swing::JRadioButton* off_button = nullptr;
    java::swing::JCheckBox* outline_keepout_check_box = nullptr;
    static constexpr int32_t c_max_slider_value = 100;
    static constexpr int32_t c_accuracy_scale_factor = 20;
    using gui::BoardSavableSubWindow::refresh;
    WindowRouteDetail() = default;
    virtual ~WindowRouteDetail() = default;
};
class WindowRouteDetail_CompensationOnListener : public virtual java::lang::Object {
public:
    gui::WindowRouteDetail* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteDetail_CompensationOnListener(gui::WindowRouteDetail* p_this$0);
    WindowRouteDetail_CompensationOnListener() = default;
    virtual ~WindowRouteDetail_CompensationOnListener() = default;
};
class WindowRouteDetail_CompensationOffListener : public virtual java::lang::Object {
public:
    gui::WindowRouteDetail* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteDetail_CompensationOffListener(gui::WindowRouteDetail* p_this$0);
    WindowRouteDetail_CompensationOffListener() = default;
    virtual ~WindowRouteDetail_CompensationOffListener() = default;
};
class WindowRouteDetail_SliderChangeListener : public virtual java::lang::Object {
public:
    gui::WindowRouteDetail* this$0 = nullptr;
    virtual void stateChanged(javax::swing::event::ChangeEvent* evt);
    WindowRouteDetail_SliderChangeListener(gui::WindowRouteDetail* p_this$0);
    WindowRouteDetail_SliderChangeListener() = default;
    virtual ~WindowRouteDetail_SliderChangeListener() = default;
};
class WindowRouteDetail_OutLineKeepoutListener : public virtual java::lang::Object {
public:
    gui::WindowRouteDetail* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteDetail_OutLineKeepoutListener(gui::WindowRouteDetail* p_this$0);
    WindowRouteDetail_OutLineKeepoutListener() = default;
    virtual ~WindowRouteDetail_OutLineKeepoutListener() = default;
};
}
