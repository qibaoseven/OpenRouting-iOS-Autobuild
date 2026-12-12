#include "gui/WindowManualRules.h"
#include "gui/fr_package.h"
#include "board/RoutingBoard.h"
#include "rules/ClearanceMatrix.h"
#include "interactive/BoardHandling.h"

namespace gui {
double WindowManualRules::scale_factor = 1;

WindowManualRules::WindowManualRules(gui::BoardFrame* p_board_frame) {
    this->key_input_completed = true;
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x4d\x61\x6e\x75\x61\x6c\x52\x75\x6c\x65", 30), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);

    java::swing::JLabel* via_rule_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65", 8))));
    lay->addWidget(via_rule_label);
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_handling->get_routing_board());
    (java::fr_assign(this->via_rule_combo_box, new java::swing::JComboBox(routing_board->rules->via_rules)));
    lay->addWidget(this->via_rule_combo_box);
    this->via_rule_combo_box->addActionListener(new gui::WindowManualRules_ViaRuleComboBoxListener(this));
    java::swing::JLabel* class_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 21))));
    lay->addWidget(class_label);
    (java::fr_assign(this->clearance_combo_box, new gui::ComboBoxClearance(routing_board->rules->clearance_matrix)));
    lay->addWidget(this->clearance_combo_box);
    this->clearance_combo_box->addActionListener(new gui::WindowManualRules_ClearanceComboBoxListener(this));
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    java::swing::JLabel* width_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x77\x69\x64\x74\x68", 11))));
    lay->addWidget(width_label);
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_board_frame->get_locale()));
    number_format->setMaximumFractionDigits(7);
    (java::fr_assign(this->trace_width_field, new java::swing::JFormattedTextField(number_format)));
    this->trace_width_field->setColumns(7);
    int32_t curr_half_width = java::fr_num(this->board_handling->settings->get_manual_trace_half_width(java::fr_num(0)));
    this->set_trace_width_field(java::fr_num(curr_half_width));
    lay->addWidget(this->trace_width_field);
    trace_width_field->addKeyListener(new gui::WindowManualRules_TraceWidthFieldKeyListener(this));
    trace_width_field->addFocusListener(new gui::WindowManualRules_TraceWidthFieldFocusListener(this));
    java::swing::JLabel* layer_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))));
    lay->addWidget(layer_label);
    (java::fr_assign(this->layer_combo_box, new gui::ComboBoxLayer(this->board_handling->get_routing_board()->layer_structure, p_board_frame->get_locale())));
    lay->addWidget(this->layer_combo_box);
    this->layer_combo_box->addActionListener(new gui::WindowManualRules_LayerComboBoxListener(this));
    java::swing::JLabel* empty_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel());
    lay->addWidget(empty_label);
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4d\x61\x6e\x75\x61\x6c\x52\x75\x6c\x65\x73", 17));
    this->pack();
    this->setResizable(false);
}

WindowManualRules::WindowManualRules() {
    this->key_input_completed = true;
}

void WindowManualRules::refresh() {
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(board_handling->get_routing_board());
    javax::swing::ComboBoxModel* new_model = java::narrow<javax::swing::ComboBoxModel*>(new javax::swing::DefaultComboBoxModel(routing_board->rules->via_rules));
    this->via_rule_combo_box->setModel(new_model);
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(board_handling->get_routing_board()->rules->clearance_matrix);
    if ((!java::fr_eq(this->clearance_combo_box->get_class_count(), routing_board->rules->clearance_matrix->get_class_count()))) {
        this->clearance_combo_box->adjust(java::narrow<rules::ClearanceMatrix*>(clearance_matrix));
    }
    this->clearance_combo_box->setSelectedIndex(this->board_handling->settings->get_manual_trace_clearance_class());
    int32_t via_rule_index = java::fr_num(this->board_handling->settings->get_manual_via_rule_index());
    if ((java::fr_cmp(via_rule_index, this->via_rule_combo_box->getItemCount()) < 0)) {
        this->via_rule_combo_box->setSelectedIndex(this->board_handling->settings->get_manual_via_rule_index());
    }
    this->set_selected_layer(java::narrow<gui::ComboBoxLayer_Layer*>(this->layer_combo_box->get_selected_layer()));
    this->repaint();
}

void WindowManualRules::set_trace_width_field(int32_t p_half_width) {
    if ((java::fr_cmp(p_half_width, 0) < 0)) {
        this->trace_width_field->setText(QString());
    } else {
        java::lang::Float* trace_width = java::lang::Float::valueOf(java::fr_num(static_cast<float>(this->board_handling->coordinate_transform->board_to_user((2 * p_half_width)))));
        this->trace_width_field->setValue(trace_width);
    }
}

void WindowManualRules::set_selected_layer(gui::ComboBoxLayer_Layer* p_layer) {
    int32_t curr_half_width;
    if (java::fr_eq(p_layer->index, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
        bool trace_widths_layer_dependent = java::fr_num(false);
        int32_t first_half_width = java::fr_num(this->board_handling->settings->get_manual_trace_half_width(java::fr_num(0)));
        for (int32_t i = 1; (java::fr_cmp(i, this->board_handling->get_layer_count()) < 0); ++i) {
            if ((!java::fr_eq(this->board_handling->settings->get_manual_trace_half_width(java::fr_num(i)), first_half_width))) {
                (java::fr_assign(trace_widths_layer_dependent, true));
                break;
            }
        }
        if (trace_widths_layer_dependent) {
            (java::fr_assign(curr_half_width, -1));
        } else {
            (java::fr_assign(curr_half_width, first_half_width));
        }
    } else     if (java::fr_eq(p_layer->index, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
        bool trace_widths_layer_dependent = java::fr_num(false);
        int32_t first_half_width = java::fr_num(this->board_handling->settings->get_manual_trace_half_width(java::fr_num(1)));
        for (int32_t i = 2; (java::fr_cmp(i, (this->board_handling->get_layer_count() - 1)) < 0); ++i) {
            if ((!java::fr_eq(this->board_handling->settings->get_manual_trace_half_width(java::fr_num(i)), first_half_width))) {
                (java::fr_assign(trace_widths_layer_dependent, true));
                break;
            }
        }
        if (trace_widths_layer_dependent) {
            (java::fr_assign(curr_half_width, -1));
        } else {
            (java::fr_assign(curr_half_width, first_half_width));
        }
    } else {
        (java::fr_assign(curr_half_width, this->board_handling->settings->get_manual_trace_half_width(java::fr_num(p_layer->index))));
    }
    this->set_trace_width_field(java::fr_num(curr_half_width));
}

WindowManualRules_LayerComboBoxListener::WindowManualRules_LayerComboBoxListener(gui::WindowManualRules* p_this$0) : this$0(p_this$0) {
}

void WindowManualRules_LayerComboBoxListener::actionPerformed(java::awt::event::ActionEvent evt) {
    gui::ComboBoxLayer_Layer* new_selected_layer = java::narrow<gui::ComboBoxLayer_Layer*>(this$0->layer_combo_box->get_selected_layer());
    this$0->set_selected_layer(new_selected_layer);
}

WindowManualRules_ClearanceComboBoxListener::WindowManualRules_ClearanceComboBoxListener(gui::WindowManualRules* p_this$0) : this$0(p_this$0) {
}

void WindowManualRules_ClearanceComboBoxListener::actionPerformed(java::awt::event::ActionEvent evt) {
    int32_t new_index = java::fr_num(this$0->clearance_combo_box->get_selected_class_index());
    this$0->board_handling->settings->set_manual_trace_clearance_class(java::fr_num(new_index));
}

WindowManualRules_ViaRuleComboBoxListener::WindowManualRules_ViaRuleComboBoxListener(gui::WindowManualRules* p_this$0) : this$0(p_this$0) {
}

void WindowManualRules_ViaRuleComboBoxListener::actionPerformed(java::awt::event::ActionEvent evt) {
    int32_t new_index = java::fr_num(this$0->via_rule_combo_box->getSelectedIndex());
    this$0->board_handling->settings->set_manual_via_rule_index(java::fr_num(new_index));
}

WindowManualRules_TraceWidthFieldKeyListener::WindowManualRules_TraceWidthFieldKeyListener(gui::WindowManualRules* p_this$0) : this$0(p_this$0) {
}

void WindowManualRules_TraceWidthFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        (java::fr_assign(this$0->key_input_completed, true));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->trace_width_field->getValue());
        if (!(java::narrow<Number*>(input) != nullptr)) {
            return;
        }
        double input_value = java::fr_num(java::narrow<Number*>(input)->doubleValue());
        if ((java::fr_cmp(input_value, 0) <= 0)) {
            return;
        }
        double board_value = java::fr_num(this$0->board_handling->coordinate_transform->user_to_board(input_value));
        int32_t new_half_width = java::fr_num(static_cast<int32_t>(java::lang::Math::round((0.5 * board_value))));
        this$0->board_handling->set_manual_trace_half_width(java::fr_num(this$0->layer_combo_box->get_selected_layer()->index), java::fr_num(new_half_width));
        this$0->set_trace_width_field(new_half_width);
    } else {
        (java::fr_assign(this$0->key_input_completed, false));
    }
}

WindowManualRules_TraceWidthFieldFocusListener::WindowManualRules_TraceWidthFieldFocusListener(gui::WindowManualRules* p_this$0) : this$0(p_this$0) {
}

void WindowManualRules_TraceWidthFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->key_input_completed) {
        this$0->set_selected_layer(this$0->layer_combo_box->get_selected_layer());
        (java::fr_assign(this$0->key_input_completed, true));
    }
}

void WindowManualRules_TraceWidthFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}
}
