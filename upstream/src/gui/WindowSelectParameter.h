#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowSelectParameter : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777205LL;
    WindowSelectParameter(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void select(int32_t p_signal_layer_no);
    interactive::BoardHandling* board_handling = nullptr;
    java::Array<java::swing::JRadioButton*> layer_name_arr{};
    java::Array<java::swing::JCheckBox*> item_selection_choices{};
    java::swing::JRadioButton* all_visible_button = nullptr;
    java::swing::JRadioButton* current_only_button = nullptr;
    using gui::BoardSavableSubWindow::refresh;
    WindowSelectParameter() = default;
    virtual ~WindowSelectParameter() = default;
};
class WindowSelectParameter_CurrentLayerListener : public virtual java::lang::Object {
public:
    gui::WindowSelectParameter* this$0 = nullptr;
    WindowSelectParameter_CurrentLayerListener(gui::WindowSelectParameter* p_this$0, int32_t p_signal_layer_no, int32_t p_layer_no);
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    int32_t signal_layer_no = 0;
    int32_t layer_no = 0;
    WindowSelectParameter_CurrentLayerListener() = default;
    virtual ~WindowSelectParameter_CurrentLayerListener() = default;
};
class WindowSelectParameter_AllVisibleListener : public virtual java::lang::Object {
public:
    gui::WindowSelectParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSelectParameter_AllVisibleListener(gui::WindowSelectParameter* p_this$0);
    WindowSelectParameter_AllVisibleListener() = default;
    virtual ~WindowSelectParameter_AllVisibleListener() = default;
};
class WindowSelectParameter_CurrentOnlyListener : public virtual java::lang::Object {
public:
    gui::WindowSelectParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSelectParameter_CurrentOnlyListener(gui::WindowSelectParameter* p_this$0);
    WindowSelectParameter_CurrentOnlyListener() = default;
    virtual ~WindowSelectParameter_CurrentOnlyListener() = default;
};
class WindowSelectParameter_ItemSelectionListener : public virtual java::lang::Object {
public:
    gui::WindowSelectParameter* this$0 = nullptr;
    WindowSelectParameter_ItemSelectionListener(gui::WindowSelectParameter* p_this$0, int32_t p_item_no);
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    int32_t item_no = 0;
    WindowSelectParameter_ItemSelectionListener() = default;
    virtual ~WindowSelectParameter_ItemSelectionListener() = default;
};
}
