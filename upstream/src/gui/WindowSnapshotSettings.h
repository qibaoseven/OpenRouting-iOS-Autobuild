#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowSnapshotSettings : public gui::BoardSavableSubWindow {
public:
    WindowSnapshotSettings(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    interactive::BoardHandling* board_handling = nullptr;
    java::swing::JCheckBox* object_color_check_box = nullptr;
    java::swing::JCheckBox* object_visibility_check_box = nullptr;
    java::swing::JCheckBox* layer_visibility_check_box = nullptr;
    java::swing::JCheckBox* display_region_check_box = nullptr;
    java::swing::JCheckBox* interactive_state_check_box = nullptr;
    java::swing::JCheckBox* selection_layers_check_box = nullptr;
    java::swing::JCheckBox* selectable_items_check_box = nullptr;
    java::swing::JCheckBox* current_layer_check_box = nullptr;
    java::swing::JCheckBox* rule_selection_check_box = nullptr;
    java::swing::JCheckBox* manual_rule_settings_check_box = nullptr;
    java::swing::JCheckBox* push_and_shove_enabled_check_box = nullptr;
    java::swing::JCheckBox* drag_components_enabled_check_box = nullptr;
    java::swing::JCheckBox* pull_tight_region_check_box = nullptr;
    java::swing::JCheckBox* component_grid_check_box = nullptr;
    java::swing::JCheckBox* info_list_filter_check_box = nullptr;
    using gui::BoardSavableSubWindow::refresh;
    WindowSnapshotSettings() = default;
    virtual ~WindowSnapshotSettings() = default;
};
class WindowSnapshotSettings_ObjectColorListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_ObjectColorListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_ObjectColorListener() = default;
    virtual ~WindowSnapshotSettings_ObjectColorListener() = default;
};
class WindowSnapshotSettings_ObjectVisibilityListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_ObjectVisibilityListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_ObjectVisibilityListener() = default;
    virtual ~WindowSnapshotSettings_ObjectVisibilityListener() = default;
};
class WindowSnapshotSettings_LayerVisibilityListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_LayerVisibilityListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_LayerVisibilityListener() = default;
    virtual ~WindowSnapshotSettings_LayerVisibilityListener() = default;
};
class WindowSnapshotSettings_DisplayRegionListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_DisplayRegionListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_DisplayRegionListener() = default;
    virtual ~WindowSnapshotSettings_DisplayRegionListener() = default;
};
class WindowSnapshotSettings_InteractiveStateListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_InteractiveStateListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_InteractiveStateListener() = default;
    virtual ~WindowSnapshotSettings_InteractiveStateListener() = default;
};
class WindowSnapshotSettings_SelectionLayersListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_SelectionLayersListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_SelectionLayersListener() = default;
    virtual ~WindowSnapshotSettings_SelectionLayersListener() = default;
};
class WindowSnapshotSettings_SelectableItemsListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_SelectableItemsListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_SelectableItemsListener() = default;
    virtual ~WindowSnapshotSettings_SelectableItemsListener() = default;
};
class WindowSnapshotSettings_CurrentLayerListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_CurrentLayerListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_CurrentLayerListener() = default;
    virtual ~WindowSnapshotSettings_CurrentLayerListener() = default;
};
class WindowSnapshotSettings_RuleSelectionListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_RuleSelectionListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_RuleSelectionListener() = default;
    virtual ~WindowSnapshotSettings_RuleSelectionListener() = default;
};
class WindowSnapshotSettings_ManualRuleSettingsListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_ManualRuleSettingsListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_ManualRuleSettingsListener() = default;
    virtual ~WindowSnapshotSettings_ManualRuleSettingsListener() = default;
};
class WindowSnapshotSettings_PushAndShoveEnabledListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_PushAndShoveEnabledListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_PushAndShoveEnabledListener() = default;
    virtual ~WindowSnapshotSettings_PushAndShoveEnabledListener() = default;
};
class WindowSnapshotSettings_DragComponentsEnabledListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_DragComponentsEnabledListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_DragComponentsEnabledListener() = default;
    virtual ~WindowSnapshotSettings_DragComponentsEnabledListener() = default;
};
class WindowSnapshotSettings_PullTightRegionListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_PullTightRegionListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_PullTightRegionListener() = default;
    virtual ~WindowSnapshotSettings_PullTightRegionListener() = default;
};
class WindowSnapshotSettings_ComponentGridListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_ComponentGridListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_ComponentGridListener() = default;
    virtual ~WindowSnapshotSettings_ComponentGridListener() = default;
};
class WindowSnapshotSettings_InfoListFilterListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshotSettings* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshotSettings_InfoListFilterListener(gui::WindowSnapshotSettings* p_this$0);
    WindowSnapshotSettings_InfoListFilterListener() = default;
    virtual ~WindowSnapshotSettings_InfoListFilterListener() = default;
};
}
