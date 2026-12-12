#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowAutorouteParameter : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777212LL;
    WindowAutorouteParameter(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void dispose();
    virtual void parent_iconified();
    virtual void parent_deiconified();
    interactive::BoardHandling* board_handling = nullptr;
    java::Array<java::swing::JLabel*> signal_layer_name_arr{};
    java::Array<java::swing::JCheckBox*> signal_layer_active_arr{};
    java::Array<java::swing::JComboBox*> combo_box_arr{};
    java::swing::JCheckBox* vias_allowed = nullptr;
    java::swing::JRadioButton* fanout_pass_button = nullptr;
    java::swing::JRadioButton* autoroute_pass_button = nullptr;
    java::swing::JRadioButton* postroute_pass_button = nullptr;
    gui::WindowAutorouteDetailParameter* detail_window = nullptr;
    gui::WindowAutorouteParameter_DetailListener* detail_listener = nullptr;
    QString horizontal{};
    QString vertical{};
    using gui::BoardSubWindow::parent_iconified;
    using gui::BoardSavableSubWindow::refresh;
    using gui::BoardSubWindow::parent_deiconified;
    WindowAutorouteParameter() = default;
    virtual ~WindowAutorouteParameter() = default;
};
class WindowAutorouteParameter_DetailListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    bool first_time = false;
    WindowAutorouteParameter_DetailListener(gui::WindowAutorouteParameter* p_this$0);
    WindowAutorouteParameter_DetailListener() = default;
    virtual ~WindowAutorouteParameter_DetailListener() = default;
};
class WindowAutorouteParameter_LayerActiveListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    WindowAutorouteParameter_LayerActiveListener(gui::WindowAutorouteParameter* p_this$0, int32_t p_layer_no);
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteParameter_LayerActiveListener() = default;
    virtual ~WindowAutorouteParameter_LayerActiveListener() = default;
};
class WindowAutorouteParameter_PreferredDirectionListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    WindowAutorouteParameter_PreferredDirectionListener(gui::WindowAutorouteParameter* p_this$0, int32_t p_layer_no);
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteParameter_PreferredDirectionListener() = default;
    virtual ~WindowAutorouteParameter_PreferredDirectionListener() = default;
};
class WindowAutorouteParameter_ViasAllowedListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowAutorouteParameter_ViasAllowedListener(gui::WindowAutorouteParameter* p_this$0);
    WindowAutorouteParameter_ViasAllowedListener() = default;
    virtual ~WindowAutorouteParameter_ViasAllowedListener() = default;
};
class WindowAutorouteParameter_FanoutListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowAutorouteParameter_FanoutListener(gui::WindowAutorouteParameter* p_this$0);
    WindowAutorouteParameter_FanoutListener() = default;
    virtual ~WindowAutorouteParameter_FanoutListener() = default;
};
class WindowAutorouteParameter_AutorouteListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowAutorouteParameter_AutorouteListener(gui::WindowAutorouteParameter* p_this$0);
    WindowAutorouteParameter_AutorouteListener() = default;
    virtual ~WindowAutorouteParameter_AutorouteListener() = default;
};
class WindowAutorouteParameter_PostrouteListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowAutorouteParameter_PostrouteListener(gui::WindowAutorouteParameter* p_this$0);
    WindowAutorouteParameter_PostrouteListener() = default;
    virtual ~WindowAutorouteParameter_PostrouteListener() = default;
};
}
