#include "gui/WindowAutorouteDetailParameter.h"
#include "gui/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/TestLevel.h"
#include "interactive/BoardHandling.h"
#include "interactive/AutorouteSettings.h"

namespace gui {
WindowAutorouteDetailParameter::WindowAutorouteDetailParameter(gui::BoardFrame* p_board_frame) {
    this->via_cost_input_completed = true;
    this->plane_via_cost_input_completed = true;
    this->start_ripup_cost_input_completed = true;
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 38), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x64\x65\x74\x61\x69\x6c\x5f\x61\x75\x74\x6f\x72\x6f\x75\x74\x65\x5f\x70\x61\x72\x61\x6d\x65\x74\x65\x72", 26)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);


    java::swing::JLabel* via_cost_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x63\x6f\x73\x74\x73", 9))));
    lay->addWidget(via_cost_label);
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getIntegerInstance(p_board_frame->get_locale()));
    (java::fr_assign(this->via_cost_field, new java::swing::JFormattedTextField(number_format)));
    this->via_cost_field->setColumns(3);
    this->via_cost_field->addKeyListener(new gui::WindowAutorouteDetailParameter_ViaCostFieldKeyListener(this));
    this->via_cost_field->addFocusListener(new gui::WindowAutorouteDetailParameter_ViaCostFieldFocusListener(this));
    lay->addWidget(this->via_cost_field);
    (java::fr_assign(this->plane_via_cost_field, new java::swing::JFormattedTextField(number_format)));
    this->plane_via_cost_field->setColumns(3);
    this->plane_via_cost_field->addKeyListener(new gui::WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener(this));
    this->plane_via_cost_field->addFocusListener(new gui::WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener(this));
    java::swing::JLabel* plane_via_cost_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x6c\x61\x6e\x65\x5f\x76\x69\x61\x5f\x63\x6f\x73\x74\x73", 15))));
    lay->addWidget(plane_via_cost_label);
    lay->addWidget(this->plane_via_cost_field);
    java::swing::JLabel* start_pass_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x73\x74\x61\x72\x74\x5f\x70\x61\x73\x73", 10))));
    lay->addWidget(start_pass_label);
    (java::fr_assign(this->start_pass_no, new java::swing::JFormattedTextField(number_format)));
    start_pass_no->setColumns(2);
    this->start_pass_no->addKeyListener(new gui::WindowAutorouteDetailParameter_StartPassFieldKeyListener(this));
    this->start_pass_no->addFocusListener(new gui::WindowAutorouteDetailParameter_StartPassFieldFocusListener(this));
    lay->addWidget(this->start_pass_no);
    java::swing::JLabel* start_ripup_costs_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel());
    start_ripup_costs_label->setText(resources.getString(QString::fromUtf8("\x73\x74\x61\x72\x74\x5f\x72\x69\x70\x75\x70\x5f\x63\x6f\x73\x74\x73", 17)));
    lay->addWidget(start_ripup_costs_label);
    (java::fr_assign(this->start_ripup_costs, new java::swing::JFormattedTextField(number_format)));
    start_ripup_costs->setColumns(3);
    this->start_ripup_costs->addKeyListener(new gui::WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener(this));
    this->start_ripup_costs->addFocusListener(new gui::WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener(this));
    lay->addWidget(this->start_ripup_costs);
    (java::fr_assign(this->speed_fast, resources.getString(QString::fromUtf8("\x66\x61\x73\x74", 4))));
    (java::fr_assign(this->speed_slow, resources.getString(QString::fromUtf8("\x73\x6c\x6f\x77", 4))));
    (java::fr_assign(this->speed_combo_box, new java::swing::JComboBox()));
    speed_combo_box->addItem(this->speed_fast);
    speed_combo_box->addItem(this->speed_slow);
    speed_combo_box->addActionListener(new gui::WindowAutorouteDetailParameter_SpeedListener(this));
    if ((!java::fr_eq(this->board_handling->get_routing_board()->get_test_level(), board::TestLevel::RELEASE_VERSION))) {
        java::swing::JLabel* speed_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel());
        speed_label->setText(resources.getString(QString::fromUtf8("\x73\x70\x65\x65\x64", 5)));
        lay->addWidget(speed_label);
        lay->addWidget(this->speed_combo_box);
    }
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 66)));
    lay->addWidget(separator);
    java::swing::JLabel* layer_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x63\x6f\x73\x74\x73\x5f\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 20))));
    lay->addWidget(layer_label);
    java::swing::JLabel* pref_dir_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x69\x6e\x5f\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e", 22))));
    lay->addWidget(pref_dir_label);
    java::swing::JLabel* against_pref_dir_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x61\x67\x61\x69\x6e\x73\x74\x5f\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e", 27))));
    lay->addWidget(against_pref_dir_label);
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->board_handling->get_routing_board()->layer_structure);
    int32_t signal_layer_count = java::fr_num(layer_structure->signal_layer_count());
    (java::fr_assign(this->layer_name_arr, java::Array<java::swing::JLabel*>(signal_layer_count)));
    (java::fr_assign(this->preferred_direction_trace_cost_arr, java::Array<java::swing::JFormattedTextField*>(signal_layer_count)));
    (java::fr_assign(this->against_preferred_direction_trace_cost_arr, java::Array<java::swing::JFormattedTextField*>(signal_layer_count)));
    (java::fr_assign(this->preferred_direction_trace_costs_input_completed, java::Array<bool>(signal_layer_count)));
    (java::fr_assign(this->against_preferred_direction_trace_costs_input_completed, java::Array<bool>(signal_layer_count)));
    (java::fr_assign(number_format, java::text::NumberFormat::getInstance(p_board_frame->get_locale())));
    number_format->setMaximumFractionDigits(2);
    int32_t TEXT_FIELD_LENGTH = java::fr_num(2);
    for (int32_t i = 0; (java::fr_cmp(i, signal_layer_count) < 0); ++i) {
        (java::fr_assign(this->layer_name_arr[i], new java::swing::JLabel()));
        board::Layer* curr_signal_layer = java::narrow<board::Layer*>(layer_structure->get_signal_layer(java::fr_num(i)));
        this->layer_name_arr[i]->setText(curr_signal_layer->name);
        lay->addWidget(this->layer_name_arr[i]);
        (java::fr_assign(this->preferred_direction_trace_cost_arr[i], new java::swing::JFormattedTextField(number_format)));
        this->preferred_direction_trace_cost_arr[i]->setColumns(TEXT_FIELD_LENGTH);
        this->preferred_direction_trace_cost_arr[i]->addKeyListener(new gui::WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener(this, i));
        this->preferred_direction_trace_cost_arr[i]->addFocusListener(new gui::WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener(this, i));
        lay->addWidget(this->preferred_direction_trace_cost_arr[i]);
        (java::fr_assign(this->against_preferred_direction_trace_cost_arr[i], new java::swing::JFormattedTextField(number_format)));
        this->against_preferred_direction_trace_cost_arr[i]->setColumns(TEXT_FIELD_LENGTH);
        this->against_preferred_direction_trace_cost_arr[i]->addKeyListener(new gui::WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener(this, i));
        this->against_preferred_direction_trace_cost_arr[i]->addFocusListener(new gui::WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener(this, i));
        lay->addWidget(this->against_preferred_direction_trace_cost_arr[i]);
        (java::fr_assign(this->preferred_direction_trace_costs_input_completed[i], true));
        (java::fr_assign(this->against_preferred_direction_trace_costs_input_completed[i], true));
    }
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x44\x65\x74\x61\x69\x6c\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 30));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

WindowAutorouteDetailParameter::WindowAutorouteDetailParameter() {
    this->via_cost_input_completed = true;
    this->plane_via_cost_input_completed = true;
    this->start_ripup_cost_input_completed = true;
}

void WindowAutorouteDetailParameter::refresh() {
    interactive::AutorouteSettings* settings = java::narrow<interactive::AutorouteSettings*>(this->board_handling->settings->autoroute_settings);
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->board_handling->get_routing_board()->layer_structure);
    this->via_cost_field->setValue(settings->get_via_costs());
    this->plane_via_cost_field->setValue(settings->get_plane_via_costs());
    this->start_ripup_costs->setValue(settings->get_start_ripup_costs());
    this->start_pass_no->setValue(settings->get_pass_no());
    for (int32_t i = 0; (java::fr_cmp(i, preferred_direction_trace_cost_arr.length) < 0); ++i) {
        this->preferred_direction_trace_cost_arr[i]->setValue(settings->get_preferred_direction_trace_costs(java::fr_num(layer_structure->get_layer_no(java::fr_num(i)))));
    }
    for (int32_t i = 0; (java::fr_cmp(i, against_preferred_direction_trace_cost_arr.length) < 0); ++i) {
        this->against_preferred_direction_trace_cost_arr[i]->setValue(settings->get_against_preferred_direction_trace_costs(java::fr_num(layer_structure->get_layer_no(java::fr_num(i)))));
    }
}

WindowAutorouteDetailParameter_ViaCostFieldKeyListener::WindowAutorouteDetailParameter_ViaCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_ViaCostFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_via_costs());
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->via_cost_field->getValue());
        int32_t input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->intValue()));
            if ((java::fr_cmp(input_value, 0) <= 0)) {
                (java::fr_assign(input_value, 1));
                this$0->via_cost_field->setValue(input_value);
            }
        } else {
            (java::fr_assign(input_value, old_value));
            this$0->via_cost_field->setValue(old_value);
        }
        this$0->board_handling->settings->autoroute_settings->set_via_costs(java::fr_num(input_value));
        this$0->via_cost_field->setValue(input_value);
        (java::fr_assign(this$0->via_cost_input_completed, true));
    } else {
        (java::fr_assign(this$0->via_cost_input_completed, false));
    }
}

WindowAutorouteDetailParameter_ViaCostFieldFocusListener::WindowAutorouteDetailParameter_ViaCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_ViaCostFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->via_cost_input_completed) {
        (java::fr_assign(this$0->via_cost_input_completed, true));
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_ViaCostFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener::WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_PlaneViaCostFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_plane_via_costs());
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->plane_via_cost_field->getValue());
        int32_t input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->intValue()));
            if ((java::fr_cmp(input_value, 0) <= 0)) {
                (java::fr_assign(input_value, 1));
                this$0->plane_via_cost_field->setValue(input_value);
            }
        } else {
            (java::fr_assign(input_value, old_value));
            this$0->plane_via_cost_field->setValue(old_value);
        }
        this$0->board_handling->settings->autoroute_settings->set_plane_via_costs(java::fr_num(input_value));
        this$0->plane_via_cost_field->setValue(input_value);
        (java::fr_assign(this$0->plane_via_cost_input_completed, true));
    } else {
        (java::fr_assign(this$0->plane_via_cost_input_completed, false));
    }
}

WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener::WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->plane_via_cost_input_completed) {
        (java::fr_assign(this$0->plane_via_cost_input_completed, true));
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_PlaneViaCostFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener::WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_StartRipupCostFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_start_ripup_costs());
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->start_ripup_costs->getValue());
        int32_t input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->intValue()));
            if ((java::fr_cmp(input_value, 0) <= 0)) {
                (java::fr_assign(input_value, 1));
            }
        } else {
            (java::fr_assign(input_value, old_value));
        }
        this$0->board_handling->settings->autoroute_settings->set_start_ripup_costs(java::fr_num(input_value));
        this$0->start_ripup_costs->setValue(input_value);
        (java::fr_assign(this$0->start_ripup_cost_input_completed, true));
    } else {
        (java::fr_assign(this$0->start_ripup_cost_input_completed, false));
    }
}

WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener::WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->start_ripup_cost_input_completed) {
        (java::fr_assign(this$0->start_ripup_cost_input_completed, true));
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_StartRipupCostFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowAutorouteDetailParameter_StartPassFieldKeyListener::WindowAutorouteDetailParameter_StartPassFieldKeyListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_StartPassFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_pass_no());
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->start_pass_no->getValue());
        int32_t input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->intValue()));
            if ((java::fr_cmp(input_value, 1) < 0)) {
                (java::fr_assign(input_value, 1));
            }
            if ((java::fr_cmp(input_value, 99) > 0)) {
                (java::fr_assign(input_value, 99));
            }
        } else {
            (java::fr_assign(input_value, old_value));
        }
        this$0->board_handling->settings->autoroute_settings->set_pass_no(java::fr_num(input_value));
        this$0->start_pass_no->setValue(input_value);
    }
}

WindowAutorouteDetailParameter_StartPassFieldFocusListener::WindowAutorouteDetailParameter_StartPassFieldFocusListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_StartPassFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->start_ripup_cost_input_completed) {
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_StartPassFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowAutorouteDetailParameter_SpeedListener::WindowAutorouteDetailParameter_SpeedListener(gui::WindowAutorouteDetailParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteDetailParameter_SpeedListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    bool old_is_slow = java::fr_num(this$0->board_handling->get_routing_board()->rules->get_slow_autoroute_algorithm());
    bool new_is_slow = java::fr_num(java::fr_eq(this$0->speed_combo_box->getSelectedItem(), this$0->speed_slow));
    if ((!java::fr_eq(old_is_slow, new_is_slow))) {
        this$0->board_handling->get_routing_board()->rules->set_slow_autoroute_algorithm(java::fr_num(new_is_slow));
        this$0->board_handling->get_routing_board()->search_tree_manager->reset_compensated_trees();
    }
}

WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener::WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteDetailParameter_PreferredDirectionTraceCostKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t curr_layer_no = java::fr_num(this$0->board_handling->get_routing_board()->layer_structure->get_layer_no(java::fr_num(this->signal_layer_no)));
        double old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_preferred_direction_trace_costs(java::fr_num(curr_layer_no)));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->preferred_direction_trace_cost_arr[this->signal_layer_no]->getValue());
        double input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->doubleValue()));
            if ((java::fr_cmp(input_value, 0) <= 0)) {
                (java::fr_assign(input_value, old_value));
            }
        } else {
            (java::fr_assign(input_value, old_value));
        }
        this$0->board_handling->settings->autoroute_settings->set_preferred_direction_trace_costs(java::fr_num(curr_layer_no), java::fr_num(input_value));
        this$0->preferred_direction_trace_cost_arr[this->signal_layer_no]->setValue(input_value);
        (java::fr_assign(this$0->preferred_direction_trace_costs_input_completed[this->signal_layer_no], true));
    } else {
        (java::fr_assign(this$0->preferred_direction_trace_costs_input_completed[this->signal_layer_no], false));
    }
}

WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener::WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->preferred_direction_trace_costs_input_completed[this->signal_layer_no]) {
        (java::fr_assign(this$0->start_ripup_cost_input_completed, true));
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_PreferredDirectionTraceCostFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener::WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        int32_t curr_layer_no = java::fr_num(this$0->board_handling->get_routing_board()->layer_structure->get_layer_no(java::fr_num(this->signal_layer_no)));
        double old_value = java::fr_num(this$0->board_handling->settings->autoroute_settings->get_against_preferred_direction_trace_costs(java::fr_num(curr_layer_no)));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->against_preferred_direction_trace_cost_arr[this->signal_layer_no]->getValue());
        double input_value;
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, java::narrow<Number*>(input)->doubleValue()));
            if ((java::fr_cmp(input_value, 0) <= 0)) {
                (java::fr_assign(input_value, old_value));
            }
        } else {
            (java::fr_assign(input_value, old_value));
        }
        this$0->board_handling->settings->autoroute_settings->set_against_preferred_direction_trace_costs(java::fr_num(curr_layer_no), java::fr_num(input_value));
        this$0->against_preferred_direction_trace_cost_arr[this->signal_layer_no]->setValue(input_value);
        (java::fr_assign(this$0->against_preferred_direction_trace_costs_input_completed[this->signal_layer_no], true));
    } else {
        (java::fr_assign(this$0->against_preferred_direction_trace_costs_input_completed[this->signal_layer_no], false));
    }
}

WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener::WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener(gui::WindowAutorouteDetailParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->against_preferred_direction_trace_costs_input_completed[this->signal_layer_no]) {
        (java::fr_assign(this$0->start_ripup_cost_input_completed, true));
        this$0->refresh();
    }
}

void WindowAutorouteDetailParameter_AgainstPreferredDirectionTraceCostFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}
}
