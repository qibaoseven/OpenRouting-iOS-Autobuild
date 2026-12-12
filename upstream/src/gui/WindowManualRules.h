#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowManualRules : public gui::BoardSavableSubWindow {
public:
    WindowManualRules(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void set_trace_width_field(int32_t p_half_width);
    virtual void set_selected_layer(gui::ComboBoxLayer_Layer* p_layer);
    interactive::BoardHandling* board_handling = nullptr;
    gui::ComboBoxLayer* layer_combo_box = nullptr;
    gui::ComboBoxClearance* clearance_combo_box = nullptr;
    java::swing::JComboBox* via_rule_combo_box = nullptr;
    java::swing::JFormattedTextField* trace_width_field = nullptr;
    bool key_input_completed = false;
    static constexpr int32_t max_slider_value = 15000;
    static double scale_factor;
    using gui::BoardSavableSubWindow::refresh;
    WindowManualRules();
    virtual ~WindowManualRules() = default;
};
class WindowManualRules_LayerComboBoxListener : public virtual java::lang::Object {
public:
    gui::WindowManualRules* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent evt);
    WindowManualRules_LayerComboBoxListener(gui::WindowManualRules* p_this$0);
    WindowManualRules_LayerComboBoxListener() = default;
    virtual ~WindowManualRules_LayerComboBoxListener() = default;
};
class WindowManualRules_ClearanceComboBoxListener : public virtual java::lang::Object {
public:
    gui::WindowManualRules* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent evt);
    WindowManualRules_ClearanceComboBoxListener(gui::WindowManualRules* p_this$0);
    WindowManualRules_ClearanceComboBoxListener() = default;
    virtual ~WindowManualRules_ClearanceComboBoxListener() = default;
};
class WindowManualRules_ViaRuleComboBoxListener : public virtual java::lang::Object {
public:
    gui::WindowManualRules* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent evt);
    WindowManualRules_ViaRuleComboBoxListener(gui::WindowManualRules* p_this$0);
    WindowManualRules_ViaRuleComboBoxListener() = default;
    virtual ~WindowManualRules_ViaRuleComboBoxListener() = default;
};
class WindowManualRules_TraceWidthFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowManualRules* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowManualRules_TraceWidthFieldKeyListener(gui::WindowManualRules* p_this$0);
    WindowManualRules_TraceWidthFieldKeyListener() = default;
    virtual ~WindowManualRules_TraceWidthFieldKeyListener() = default;
};
class WindowManualRules_TraceWidthFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowManualRules* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowManualRules_TraceWidthFieldFocusListener(gui::WindowManualRules* p_this$0);
    WindowManualRules_TraceWidthFieldFocusListener() = default;
    virtual ~WindowManualRules_TraceWidthFieldFocusListener() = default;
};
}
