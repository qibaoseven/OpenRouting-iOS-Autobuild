#include <QtWidgets/QFrame>
#include "gui/fr_package.h"
#include "board/ItemSelectionFilter.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowSelectParameter::WindowSelectParameter(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x53\x65\x6c\x65\x63\x74\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 35), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);


    java::swing::JLabel* selection_layer_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x73", 16))));
    lay->addWidget(selection_layer_label);
    (java::fr_assign(this->all_visible_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x61\x6c\x6c\x5f\x76\x69\x73\x69\x62\x6c\x65", 11)))));
    all_visible_button->setToolTipText(resources.getString(QString::fromUtf8("\x61\x6c\x6c\x5f\x76\x69\x73\x69\x62\x6c\x65\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 19)));
    (java::fr_assign(this->current_only_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6f\x6e\x6c\x79", 12)))));
    current_only_button->setToolTipText(resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6f\x6e\x6c\x79\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 20)));
    all_visible_button->addActionListener(new gui::WindowSelectParameter_AllVisibleListener(this));
    current_only_button->addActionListener(new gui::WindowSelectParameter_CurrentOnlyListener(this));
    java::swing::ButtonGroup* selection_layer_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    selection_layer_button_group->add(this->all_visible_button);
    selection_layer_button_group->add(this->current_only_button);
    lay->addWidget(this->all_visible_button);
    lay->addWidget(this->current_only_button);
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    java::swing::JLabel* selectable_items_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65\x5f\x69\x74\x65\x6d\x73", 16))));
    lay->addWidget(selectable_items_label);
    java::Array<board::ItemSelectionFilter_SelectableChoices*> filter_values = board::ItemSelectionFilter_SelectableChoices::values();
    (java::fr_assign(this->item_selection_choices, java::Array<java::swing::JCheckBox*>(filter_values.length)));
    for (int32_t i = 0; (java::fr_cmp(i, filter_values.length) < 0); ++i) {
        (java::fr_assign(this->item_selection_choices[i], new java::swing::JCheckBox(resources.getString(filter_values[i]->toString()))));
        lay->addWidget(this->item_selection_choices[i]);
        this->item_selection_choices[i]->addActionListener(new gui::WindowSelectParameter_ItemSelectionListener(this, i));
    }
    java::swing::JLabel* separator2 = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator2);
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->board_handling->get_routing_board()->layer_structure);
    int32_t signal_layer_count = java::fr_num(layer_structure->signal_layer_count());
    java::swing::JLabel* current_layer_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6c\x61\x79\x65\x72", 13))));
    current_layer_label->setToolTipText(resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6c\x61\x79\x65\x72\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 21)));
    lay->addWidget(current_layer_label);
    (java::fr_assign(this->layer_name_arr, java::Array<java::swing::JRadioButton*>(signal_layer_count)));
    java::swing::ButtonGroup* current_layer_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    for (int32_t i = 0; (java::fr_cmp(i, signal_layer_count) < 0); ++i) {
        board::Layer* curr_signal_layer = java::narrow<board::Layer*>(layer_structure->get_signal_layer(java::fr_num(i)));
        (java::fr_assign(this->layer_name_arr[i], new java::swing::JRadioButton()));
        this->layer_name_arr[i]->setText(curr_signal_layer->name);
        lay->addWidget(this->layer_name_arr[i]);
        current_layer_button_group->add(this->layer_name_arr[i]);
        int32_t layer_no = java::fr_num(layer_structure->get_no(curr_signal_layer));
        this->layer_name_arr[i]->addActionListener(new gui::WindowSelectParameter_CurrentLayerListener(this, i, layer_no));
    }
    java::swing::JLabel* empty_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel());
    lay->addWidget(empty_label);
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x53\x65\x6c\x65\x63\x74\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 21));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

void WindowSelectParameter::refresh() {
    if (this->board_handling->settings->get_select_on_all_visible_layers()) {
        all_visible_button->setSelected(true);
    } else {
        current_only_button->setSelected(true);
    }
    board::ItemSelectionFilter* item_selection_filter = java::narrow<board::ItemSelectionFilter*>(this->board_handling->settings->get_item_selection_filter());
    if (java::fr_eq(item_selection_filter, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x6c\x65\x63\x74\x50\x61\x72\x61\x6d\x65\x74\x65\x72\x57\x69\x6e\x64\x6f\x77\x2e\x72\x65\x66\x72\x65\x73\x68\x3a\x20\x69\x74\x65\x6d\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x66\x69\x6c\x74\x65\x72\x20\x69\x73\x20\x6e\x75\x6c\x6c", 60));
    } else {
        java::Array<board::ItemSelectionFilter_SelectableChoices*> filter_values = board::ItemSelectionFilter_SelectableChoices::values();
        for (int32_t i = 0; (java::fr_cmp(i, filter_values.length) < 0); ++i) {
            this->item_selection_choices[i]->setSelected(item_selection_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(filter_values[i])));
        }
    }
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->board_handling->get_routing_board()->layer_structure);
    board::Layer* current_layer = java::narrow<board::Layer*>(layer_structure->arr[this->board_handling->settings->get_layer()]);
    this->layer_name_arr[layer_structure->get_signal_layer_no(java::narrow<board::Layer*>(current_layer))]->setSelected(true);
}

void WindowSelectParameter::select(int32_t p_signal_layer_no) {
    if (p_signal_layer_no < 0 || p_signal_layer_no >= layer_name_arr.length)
        return;
    if (this->layer_name_arr[p_signal_layer_no] && this->layer_name_arr[p_signal_layer_no]->isSelected())
        return;
    this->layer_name_arr[p_signal_layer_no]->setSelected(true);
}

WindowSelectParameter_CurrentLayerListener::WindowSelectParameter_CurrentLayerListener(gui::WindowSelectParameter* p_this$0, int32_t p_signal_layer_no, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_signal_layer_no));
    (java::fr_assign(this->layer_no, p_layer_no));
}

void WindowSelectParameter_CurrentLayerListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->set_current_layer(java::fr_num(this->layer_no));
}

WindowSelectParameter_AllVisibleListener::WindowSelectParameter_AllVisibleListener(gui::WindowSelectParameter* p_this$0) : this$0(p_this$0) {
}

void WindowSelectParameter_AllVisibleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_select_on_all_visible_layers(java::fr_num(true));
}

WindowSelectParameter_CurrentOnlyListener::WindowSelectParameter_CurrentOnlyListener(gui::WindowSelectParameter* p_this$0) : this$0(p_this$0) {
}

void WindowSelectParameter_CurrentOnlyListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_select_on_all_visible_layers(java::fr_num(false));
}

WindowSelectParameter_ItemSelectionListener::WindowSelectParameter_ItemSelectionListener(gui::WindowSelectParameter* p_this$0, int32_t p_item_no) : this$0(p_this$0) {
    (java::fr_assign(this->item_no, p_item_no));
}

void WindowSelectParameter_ItemSelectionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    bool is_selected = java::fr_num(this$0->item_selection_choices[this->item_no]->isSelected());
    board::ItemSelectionFilter_SelectableChoices* item_type = java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::values()[this->item_no]);
    this$0->board_handling->set_selectable(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(item_type), java::fr_num(is_selected));
    if (java::fr_eq(item_type, board::ItemSelectionFilter_SelectableChoices::FIXED)) {
        int32_t unfixed_no = java::fr_num(board::ItemSelectionFilter_SelectableChoices::UNFIXED->ordinal());
        if ((!is_selected && !this$0->item_selection_choices[unfixed_no]->isSelected())) {
            this$0->item_selection_choices[unfixed_no]->setSelected(true);
            this$0->board_handling->set_selectable(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::UNFIXED), java::fr_num(true));
        }
    } else     if (java::fr_eq(item_type, board::ItemSelectionFilter_SelectableChoices::UNFIXED)) {
        int32_t fixed_no = java::fr_num(board::ItemSelectionFilter_SelectableChoices::FIXED->ordinal());
        if ((!is_selected && !this$0->item_selection_choices[fixed_no]->isSelected())) {
            this$0->item_selection_choices[fixed_no]->setSelected(true);
            this$0->board_handling->set_selectable(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::FIXED), java::fr_num(true));
        }
    }
}
}
