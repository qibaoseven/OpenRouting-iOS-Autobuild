#include "gui/WindowSnapshotSettings.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"
#include "interactive/SnapShot.h"
#include "interactive/SnapShot.h"

namespace gui {
WindowSnapshotSettings::WindowSnapshotSettings(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x53\x6e\x61\x70\x73\x68\x6f\x74\x53\x65\x74\x74\x69\x6e\x67\x73", 36), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);


    (java::fr_assign(this->object_color_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x6f\x62\x6a\x65\x63\x74\x5f\x63\x6f\x6c\x6f\x72\x73", 13)))));
    lay->addWidget(this->object_color_check_box);
    this->object_color_check_box->addActionListener(new gui::WindowSnapshotSettings_ObjectColorListener(this));
    (java::fr_assign(this->object_visibility_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x6f\x62\x6a\x65\x63\x74\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 17)))));
    lay->addWidget(this->object_visibility_check_box);
    this->object_visibility_check_box->addActionListener(new gui::WindowSnapshotSettings_ObjectVisibilityListener(this));
    (java::fr_assign(this->layer_visibility_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 16)))));
    lay->addWidget(this->layer_visibility_check_box);
    this->layer_visibility_check_box->addActionListener(new gui::WindowSnapshotSettings_LayerVisibilityListener(this));
    (java::fr_assign(this->display_region_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x64\x69\x73\x70\x6c\x61\x79\x5f\x72\x65\x67\x69\x6f\x6e", 14)))));
    lay->addWidget(this->display_region_check_box);
    this->display_region_check_box->addActionListener(new gui::WindowSnapshotSettings_DisplayRegionListener(this));
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    (java::fr_assign(this->interactive_state_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x5f\x73\x74\x61\x74\x65", 17)))));
    lay->addWidget(this->interactive_state_check_box);
    this->interactive_state_check_box->addActionListener(new gui::WindowSnapshotSettings_InteractiveStateListener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->selection_layers_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x73", 16)))));
    lay->addWidget(this->selection_layers_check_box);
    this->selection_layers_check_box->addActionListener(new gui::WindowSnapshotSettings_SelectionLayersListener(this));
    (java::fr_assign(this->selectable_items_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65\x5f\x69\x74\x65\x6d\x73", 16)))));
    lay->addWidget(this->selectable_items_check_box);
    this->selectable_items_check_box->addActionListener(new gui::WindowSnapshotSettings_SelectableItemsListener(this));
    (java::fr_assign(this->current_layer_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6c\x61\x79\x65\x72", 13)))));
    lay->addWidget(this->current_layer_check_box);
    this->current_layer_check_box->addActionListener(new gui::WindowSnapshotSettings_CurrentLayerListener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->rule_selection_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x72\x75\x6c\x65\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e", 14)))));
    lay->addWidget(this->rule_selection_check_box);
    this->rule_selection_check_box->addActionListener(new gui::WindowSnapshotSettings_RuleSelectionListener(this));
    (java::fr_assign(this->manual_rule_settings_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x6d\x61\x6e\x75\x61\x6c\x5f\x72\x75\x6c\x65\x5f\x73\x65\x74\x74\x69\x6e\x67\x73", 20)))));
    lay->addWidget(this->manual_rule_settings_check_box);
    this->manual_rule_settings_check_box->addActionListener(new gui::WindowSnapshotSettings_ManualRuleSettingsListener(this));
    (java::fr_assign(this->push_and_shove_enabled_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x70\x75\x73\x68\x26\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64", 18)))));
    lay->addWidget(this->push_and_shove_enabled_check_box);
    this->push_and_shove_enabled_check_box->addActionListener(new gui::WindowSnapshotSettings_PushAndShoveEnabledListener(this));
    (java::fr_assign(this->drag_components_enabled_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64", 23)))));
    lay->addWidget(this->drag_components_enabled_check_box);
    this->drag_components_enabled_check_box->addActionListener(new gui::WindowSnapshotSettings_DragComponentsEnabledListener(this));
    (java::fr_assign(this->pull_tight_region_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e", 17)))));
    lay->addWidget(this->pull_tight_region_check_box);
    this->pull_tight_region_check_box->addActionListener(new gui::WindowSnapshotSettings_PullTightRegionListener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->component_grid_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x67\x72\x69\x64", 14)))));
    lay->addWidget(this->component_grid_check_box);
    this->component_grid_check_box->addActionListener(new gui::WindowSnapshotSettings_ComponentGridListener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->info_list_filter_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x69\x6e\x66\x6f\x5f\x6c\x69\x73\x74\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x73", 20)))));
    lay->addWidget(this->info_list_filter_check_box);
    this->info_list_filter_check_box->addActionListener(new gui::WindowSnapshotSettings_InfoListFilterListener(this));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x53\x6e\x61\x70\x73\x68\x6f\x74\x73\x5f\x53\x6e\x61\x70\x73\x68\x6f\x74\x53\x65\x74\x74\x69\x6e\x67\x73", 32));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

void WindowSnapshotSettings::refresh() {
    interactive::SnapShot_Attributes* attributes = java::narrow<interactive::SnapShot_Attributes*>(this->board_handling->settings->get_snapshot_attributes());
    this->object_color_check_box->setSelected(attributes->object_colors);
    this->object_visibility_check_box->setSelected(attributes->object_visibility);
    this->layer_visibility_check_box->setSelected(attributes->layer_visibility);
    this->display_region_check_box->setSelected(attributes->display_region);
    this->interactive_state_check_box->setSelected(attributes->interactive_state);
    this->selection_layers_check_box->setSelected(attributes->selection_layers);
    this->selectable_items_check_box->setSelected(attributes->selectable_items);
    this->current_layer_check_box->setSelected(attributes->current_layer);
    this->rule_selection_check_box->setSelected(attributes->rule_selection);
    this->manual_rule_settings_check_box->setSelected(attributes->manual_rule_settings);
    this->push_and_shove_enabled_check_box->setSelected(attributes->push_and_shove_enabled);
    this->drag_components_enabled_check_box->setSelected(attributes->drag_components_enabled);
    this->pull_tight_region_check_box->setSelected(attributes->pull_tight_region);
    this->component_grid_check_box->setSelected(attributes->component_grid);
    info_list_filter_check_box->setSelected(attributes->info_list_selections);
}

WindowSnapshotSettings_ObjectColorListener::WindowSnapshotSettings_ObjectColorListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_ObjectColorListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->object_colors, this$0->object_color_check_box->isSelected()));
}

WindowSnapshotSettings_ObjectVisibilityListener::WindowSnapshotSettings_ObjectVisibilityListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_ObjectVisibilityListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->object_visibility, this$0->object_visibility_check_box->isSelected()));
}

WindowSnapshotSettings_LayerVisibilityListener::WindowSnapshotSettings_LayerVisibilityListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_LayerVisibilityListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->layer_visibility, this$0->layer_visibility_check_box->isSelected()));
}

WindowSnapshotSettings_DisplayRegionListener::WindowSnapshotSettings_DisplayRegionListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_DisplayRegionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->display_region, this$0->display_region_check_box->isSelected()));
}

WindowSnapshotSettings_InteractiveStateListener::WindowSnapshotSettings_InteractiveStateListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_InteractiveStateListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->interactive_state, this$0->interactive_state_check_box->isSelected()));
}

WindowSnapshotSettings_SelectionLayersListener::WindowSnapshotSettings_SelectionLayersListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_SelectionLayersListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->selection_layers, this$0->selection_layers_check_box->isSelected()));
}

WindowSnapshotSettings_SelectableItemsListener::WindowSnapshotSettings_SelectableItemsListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_SelectableItemsListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->selectable_items, this$0->selectable_items_check_box->isSelected()));
}

WindowSnapshotSettings_CurrentLayerListener::WindowSnapshotSettings_CurrentLayerListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_CurrentLayerListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->current_layer, this$0->current_layer_check_box->isSelected()));
}

WindowSnapshotSettings_RuleSelectionListener::WindowSnapshotSettings_RuleSelectionListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_RuleSelectionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->rule_selection, this$0->rule_selection_check_box->isSelected()));
}

WindowSnapshotSettings_ManualRuleSettingsListener::WindowSnapshotSettings_ManualRuleSettingsListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_ManualRuleSettingsListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->manual_rule_settings, this$0->manual_rule_settings_check_box->isSelected()));
}

WindowSnapshotSettings_PushAndShoveEnabledListener::WindowSnapshotSettings_PushAndShoveEnabledListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_PushAndShoveEnabledListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->push_and_shove_enabled, this$0->push_and_shove_enabled_check_box->isSelected()));
}

WindowSnapshotSettings_DragComponentsEnabledListener::WindowSnapshotSettings_DragComponentsEnabledListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_DragComponentsEnabledListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->drag_components_enabled, this$0->drag_components_enabled_check_box->isSelected()));
}

WindowSnapshotSettings_PullTightRegionListener::WindowSnapshotSettings_PullTightRegionListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_PullTightRegionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->pull_tight_region, this$0->pull_tight_region_check_box->isSelected()));
}

WindowSnapshotSettings_ComponentGridListener::WindowSnapshotSettings_ComponentGridListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_ComponentGridListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->component_grid, this$0->component_grid_check_box->isSelected()));
}

WindowSnapshotSettings_InfoListFilterListener::WindowSnapshotSettings_InfoListFilterListener(gui::WindowSnapshotSettings* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshotSettings_InfoListFilterListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    (java::fr_assign(this$0->board_handling->settings->get_snapshot_attributes()->info_list_selections, this$0->info_list_filter_check_box->isSelected()));
}
}
