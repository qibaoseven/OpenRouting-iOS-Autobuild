#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowAutorouteDetailParameter : public gui::BoardSavableSubWindow {
public:
    WindowAutorouteDetailParameter(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    interactive::BoardHandling* board_handling = nullptr;
    java::swing::JFormattedTextField* via_cost_field = nullptr;
    java::swing::JFormattedTextField* plane_via_cost_field = nullptr;
    java::swing::JFormattedTextField* start_ripup_costs = nullptr;
    java::swing::JFormattedTextField* start_pass_no = nullptr;
    java::swing::JComboBox* speed_combo_box = nullptr;
    QString speed_fast{};
    QString speed_slow{};
    java::Array<java::swing::JLabel*> layer_name_arr{};
    java::Array<java::swing::JFormattedTextField*> preferred_direction_trace_cost_arr{};
    java::Array<java::swing::JFormattedTextField*> against_preferred_direction_trace_cost_arr{};
    bool via_cost_input_completed = false;
    bool plane_via_cost_input_completed = false;
    bool start_ripup_cost_input_completed = false;
    java::Array<int8_t> preferred_direction_trace_costs_input_completed{};
    java::Array<int8_t> against_preferred_direction_trace_costs_input_completed{};
    using gui::BoardSavableSubWindow::refresh;
    WindowAutorouteDetailParameter();
    virtual ~WindowAutorouteDetailParameter() = default;
};
class WindowAutorouteDetailParameter_ViaCostFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowAutorouteDetailParameter_ViaCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_ViaCostFieldKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_ViaCostFieldKeyListener() = default;
};
class WindowAutorouteDetailParameter_ViaCostFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowAutorouteDetailParameter_ViaCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_ViaCostFieldFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_ViaCostFieldFocusListener() = default;
};
class WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener() = default;
};
class WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener() = default;
};
class WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener() = default;
};
class WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener() = default;
};
class WindowAutorouteDetailParameter_StartPassFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowAutorouteDetailParameter_StartPassFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_StartPassFieldKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_StartPassFieldKeyListener() = default;
};
class WindowAutorouteDetailParameter_StartPassFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowAutorouteDetailParameter_StartPassFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_StartPassFieldFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_StartPassFieldFocusListener() = default;
};
class WindowAutorouteDetailParameter_SpeedListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowAutorouteDetailParameter_SpeedListener(gui::WindowAutorouteDetailParameter* p_this$0);
    WindowAutorouteDetailParameter_SpeedListener() = default;
    virtual ~WindowAutorouteDetailParameter_SpeedListener() = default;
};
class WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no);
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener() = default;
};
class WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no);
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener() = default;
};
class WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no);
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener() = default;
    virtual ~WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener() = default;
};
class WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener : public virtual java::lang::Object {
public:
    gui::WindowAutorouteDetailParameter* this$0 = nullptr;
    WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no);
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    int32_t signal_layer_no = 0;
    WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener() = default;
    virtual ~WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener() = default;
};
}
