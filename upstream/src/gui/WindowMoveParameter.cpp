#include "gui/WindowMoveParameter.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowMoveParameter::WindowMoveParameter(gui::BoardFrame* p_board_frame) {
    this->key_input_completed = true;
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x4d\x6f\x76\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 33), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);


    java::swing::JLabel* horizontal_grid_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x68\x6f\x72\x69\x7a\x6f\x6e\x74\x61\x6c\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x67\x72\x69\x64", 25))));
    lay->addWidget(horizontal_grid_label);
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_board_frame->get_locale()));
    number_format->setMaximumFractionDigits(7);
    (java::fr_assign(this->horizontal_grid_field, new java::swing::JFormattedTextField(number_format)));
    this->horizontal_grid_field->setColumns(5);
    lay->addWidget(this->horizontal_grid_field);
    this->set_horizontal_grid_field(java::fr_num(this->board_handling->settings->get_horizontal_component_grid()));
    horizontal_grid_field->addKeyListener(new gui::WindowMoveParameter_HorizontalGridFieldKeyListener(this));
    horizontal_grid_field->addFocusListener(new gui::WindowMoveParameter_HorizontalGridFieldFocusListener(this));
    java::swing::JLabel* vertical_grid_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x76\x65\x72\x74\x69\x63\x61\x6c\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x67\x72\x69\x64", 23))));
    lay->addWidget(vertical_grid_label);
    (java::fr_assign(this->vertical_grid_field, new java::swing::JFormattedTextField(number_format)));
    this->vertical_grid_field->setColumns(5);
    lay->addWidget(this->vertical_grid_field);
    this->set_vertical_grid_field(java::fr_num(this->board_handling->settings->get_vertical_component_grid()));
    vertical_grid_field->addKeyListener(new gui::WindowMoveParameter_VerticalGridFieldKeyListener(this));
    vertical_grid_field->addFocusListener(new gui::WindowMoveParameter_VerticalGridFieldFocusListener(this));
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 51)));
    lay->addWidget(separator);
    java::swing::JLabel* wheel_function_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x77\x68\x65\x65\x6c\x5f\x66\x75\x6e\x63\x74\x69\x6f\x6e", 14))));
    lay->addWidget(wheel_function_label);
    wheel_function_label->setToolTipText(resources.getString(QString::fromUtf8("\x77\x68\x65\x65\x6c\x5f\x66\x75\x6e\x63\x74\x69\x6f\x6e\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 22)));
    (java::fr_assign(this->zoom_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x7a\x6f\x6f\x6d", 4)))));
    (java::fr_assign(this->rotate_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x72\x6f\x74\x61\x74\x65", 6)))));
    zoom_button->addActionListener(new gui::WindowMoveParameter_ZoomButtonListener(this));
    rotate_button->addActionListener(new gui::WindowMoveParameter_RotateButtonListener(this));
    java::swing::ButtonGroup* button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    button_group->add(this->zoom_button);
    button_group->add(this->rotate_button);
    if (this->board_handling->settings->get_zoom_with_wheel()) {
        zoom_button->setSelected(true);
    } else {
        rotate_button->setSelected(true);
    }
    lay->addWidget(this->zoom_button);
    lay->addWidget(this->rotate_button);
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4d\x6f\x76\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 19));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

WindowMoveParameter::WindowMoveParameter() {
    this->key_input_completed = true;
}

void WindowMoveParameter::set_horizontal_grid_field(double p_value) {
    if ((java::fr_cmp(p_value, 0) <= 0)) {
        this->horizontal_grid_field->setValue(0);
    } else {
        java::lang::Float* grid_width = java::lang::Float::valueOf(java::fr_num(static_cast<float>(this->board_handling->coordinate_transform->board_to_user(p_value))));
        this->horizontal_grid_field->setValue(grid_width);
    }
}

void WindowMoveParameter::set_vertical_grid_field(double p_value) {
    if ((java::fr_cmp(p_value, 0) <= 0)) {
        this->vertical_grid_field->setValue(0);
    } else {
        java::lang::Float* grid_width = java::lang::Float::valueOf(java::fr_num(static_cast<float>(this->board_handling->coordinate_transform->board_to_user(p_value))));
        this->vertical_grid_field->setValue(grid_width);
    }
}

WindowMoveParameter_HorizontalGridFieldKeyListener::WindowMoveParameter_HorizontalGridFieldKeyListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_HorizontalGridFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        (java::fr_assign(this$0->key_input_completed, true));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->horizontal_grid_field->getValue());
        double input_value;
        if (!(java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, 0));
        }
        (java::fr_assign(input_value, java::narrow<Number*>(input)->doubleValue()));
        if ((java::fr_cmp(input_value, 0) < 0)) {
            (java::fr_assign(input_value, 0));
        }
        this$0->board_handling->settings->set_horizontal_component_grid(java::fr_num(static_cast<int32_t>(java::lang::Math::round(this$0->board_handling->coordinate_transform->user_to_board(input_value)))));
        this$0->set_horizontal_grid_field(this$0->board_handling->settings->get_horizontal_component_grid());
    } else {
        (java::fr_assign(this$0->key_input_completed, false));
    }
}

WindowMoveParameter_HorizontalGridFieldFocusListener::WindowMoveParameter_HorizontalGridFieldFocusListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_HorizontalGridFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->key_input_completed) {
        this$0->set_horizontal_grid_field(this$0->board_handling->settings->get_horizontal_component_grid());
        (java::fr_assign(this$0->key_input_completed, true));
    }
}

void WindowMoveParameter_HorizontalGridFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowMoveParameter_VerticalGridFieldKeyListener::WindowMoveParameter_VerticalGridFieldKeyListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_VerticalGridFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        (java::fr_assign(this$0->key_input_completed, true));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->vertical_grid_field->getValue());
        double input_value;
        if (!(java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(input_value, 0));
        }
        (java::fr_assign(input_value, java::narrow<Number*>(input)->doubleValue()));
        if ((java::fr_cmp(input_value, 0) < 0)) {
            (java::fr_assign(input_value, 0));
        }
        this$0->board_handling->settings->set_vertical_component_grid(java::fr_num(static_cast<int32_t>(java::lang::Math::round(this$0->board_handling->coordinate_transform->user_to_board(input_value)))));
        this$0->set_vertical_grid_field(this$0->board_handling->settings->get_vertical_component_grid());
    } else {
        (java::fr_assign(this$0->key_input_completed, false));
    }
}

WindowMoveParameter_VerticalGridFieldFocusListener::WindowMoveParameter_VerticalGridFieldFocusListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_VerticalGridFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->key_input_completed) {
        this$0->set_vertical_grid_field(this$0->board_handling->settings->get_vertical_component_grid());
        (java::fr_assign(this$0->key_input_completed, true));
    }
}

void WindowMoveParameter_VerticalGridFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowMoveParameter_ZoomButtonListener::WindowMoveParameter_ZoomButtonListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_ZoomButtonListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_zoom_with_wheel(java::fr_num(true));
}

WindowMoveParameter_RotateButtonListener::WindowMoveParameter_RotateButtonListener(gui::WindowMoveParameter* p_this$0) : this$0(p_this$0) {
}

void WindowMoveParameter_RotateButtonListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_zoom_with_wheel(java::fr_num(false));
}
}
