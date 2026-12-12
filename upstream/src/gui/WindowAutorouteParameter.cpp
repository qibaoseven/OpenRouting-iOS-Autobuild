#include "gui/WindowAutorouteParameter.h"
#include "gui/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "interactive/BoardHandling.h"
#include "interactive/AutorouteSettings.h"

namespace gui {
WindowAutorouteParameter::WindowAutorouteParameter(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 38), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    this->setDefaultCloseOperation(DISPOSE_ON_CLOSE);
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);
    auto* grid = new QGridLayout();
    lay->addLayout(grid);
    java::swing::JLabel* layer_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72", 5))));
    java::swing::JLabel* active_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x61\x63\x74\x69\x76\x65", 6))));
    java::swing::JLabel* preferred_direction_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e", 19))));
    grid->addWidget(layer_label, 0, 0);
    grid->addWidget(active_label, 0, 1);
    grid->addWidget(preferred_direction_label, 0, 2);
    (java::fr_assign(this->horizontal, resources.getString(QString::fromUtf8("\x68\x6f\x72\x69\x7a\x6f\x6e\x74\x61\x6c", 10))));
    (java::fr_assign(this->vertical, resources.getString(QString::fromUtf8("\x76\x65\x72\x74\x69\x63\x61\x6c", 8))));
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(board_handling->get_routing_board()->layer_structure);
    int32_t signal_layer_count = java::fr_num(layer_structure->signal_layer_count());
    (java::fr_assign(this->signal_layer_name_arr, java::Array<java::swing::JLabel*>(signal_layer_count)));
    (java::fr_assign(this->signal_layer_active_arr, java::Array<java::swing::JCheckBox*>(signal_layer_count)));
    (java::fr_assign(this->combo_box_arr, java::Array<java::swing::JComboBox*>(signal_layer_count)));
    for (int32_t i = 0; (java::fr_cmp(i, signal_layer_count) < 0); ++i) {
        (java::fr_assign(this->signal_layer_name_arr[i], new java::swing::JLabel()));
        board::Layer* curr_signal_layer = java::narrow<board::Layer*>(layer_structure->get_signal_layer(java::fr_num(i)));
        this->signal_layer_name_arr[i]->setText(curr_signal_layer->name);
        (java::fr_assign(this->signal_layer_active_arr[i], new java::swing::JCheckBox()));
        this->signal_layer_active_arr[i]->addActionListener(new gui::WindowAutorouteParameter_LayerActiveListener(this, i));
        (java::fr_assign(this->combo_box_arr[i], new java::swing::JComboBox()));
        this->combo_box_arr[i]->addItem(this->horizontal);
        this->combo_box_arr[i]->addItem(this->vertical);
        this->combo_box_arr[i]->addActionListener(new gui::WindowAutorouteParameter_PreferredDirectionListener(this, i));
        grid->addWidget(this->signal_layer_name_arr[i], i + 1, 0);
        grid->addWidget(this->signal_layer_active_arr[i], i + 1, 1);
        grid->addWidget(this->combo_box_arr[i], i + 1, 2);
    }
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 42)));
    lay->addWidget(separator);
    java::swing::JLabel* vias_allowed_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x76\x69\x61\x73\x5f\x61\x6c\x6c\x6f\x77\x65\x64", 12))));
    lay->addWidget(vias_allowed_label);
    (java::fr_assign(this->vias_allowed, new java::swing::JCheckBox()));
    this->vias_allowed->addActionListener(new gui::WindowAutorouteParameter_ViasAllowedListener(this));
    lay->addWidget(this->vias_allowed);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 42))));
    lay->addWidget(separator);
    java::swing::JLabel* passes_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x61\x73\x73\x65\x73", 6))));
    lay->addWidget(passes_label);
    (java::fr_assign(this->fanout_pass_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74", 6)))));
    (java::fr_assign(this->autoroute_pass_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65", 9)))));
    (java::fr_assign(this->postroute_pass_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x70\x6f\x73\x74\x72\x6f\x75\x74\x65", 9)))));
    fanout_pass_button->addActionListener(new gui::WindowAutorouteParameter_FanoutListener(this));
    autoroute_pass_button->addActionListener(new gui::WindowAutorouteParameter_AutorouteListener(this));
    postroute_pass_button->addActionListener(new gui::WindowAutorouteParameter_PostrouteListener(this));
    fanout_pass_button->setSelected(false);
    autoroute_pass_button->setSelected(true);
    autoroute_pass_button->setSelected(true);
    lay->addWidget(this->fanout_pass_button);
    lay->addWidget(this->autoroute_pass_button);
    lay->addWidget(this->postroute_pass_button);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 42))));
    lay->addWidget(separator);
    (java::fr_assign(this->detail_window, new gui::WindowAutorouteDetailParameter(p_board_frame)));
    java::swing::JButton* detail_button = java::narrow<java::swing::JButton*>(new java::swing::JButton(resources.getString(QString::fromUtf8("\x64\x65\x74\x61\x69\x6c\x5f\x70\x61\x72\x61\x6d\x65\x74\x65\x72", 16))));
    (java::fr_assign(this->detail_listener, new gui::WindowAutorouteParameter_DetailListener(this)));
    detail_button->addActionListener(this->detail_listener);
    lay->addWidget(detail_button);
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 24));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

void WindowAutorouteParameter::refresh() {
    interactive::AutorouteSettings* settings = java::narrow<interactive::AutorouteSettings*>(this->board_handling->settings->autoroute_settings);
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->board_handling->get_routing_board()->layer_structure);
    this->vias_allowed->setSelected(settings->get_vias_allowed());
    this->fanout_pass_button->setSelected(settings->get_with_fanout());
    this->autoroute_pass_button->setSelected(settings->get_with_autoroute());
    this->postroute_pass_button->setSelected(settings->get_with_postroute());
    for (int32_t i = 0; (java::fr_cmp(i, signal_layer_active_arr.length) < 0); ++i) {
        this->signal_layer_active_arr[i]->setSelected(settings->get_layer_active(java::fr_num(layer_structure->get_layer_no(java::fr_num(i)))));
    }
    for (int32_t i = 0; (java::fr_cmp(i, combo_box_arr.length) < 0); ++i) {
        if (settings->get_preferred_direction_is_horizontal(java::fr_num(layer_structure->get_layer_no(java::fr_num(i))))) {
            this->combo_box_arr[i]->setSelectedItem(this->horizontal);
        } else {
            this->combo_box_arr[i]->setSelectedItem(this->vertical);
        }
    }
    this->detail_window->refresh();
}

void WindowAutorouteParameter::dispose() {
    detail_window->dispose();
    gui::BoardSavableSubWindow::dispose();
}

void WindowAutorouteParameter::parent_iconified() {
    detail_window->parent_iconified();
    gui::BoardSavableSubWindow::parent_iconified();
}

void WindowAutorouteParameter::parent_deiconified() {
    detail_window->parent_deiconified();
    gui::BoardSavableSubWindow::parent_deiconified();
}

WindowAutorouteParameter_DetailListener::WindowAutorouteParameter_DetailListener(gui::WindowAutorouteParameter* p_this$0) : this$0(p_this$0) {
    this->first_time = true;
}

void WindowAutorouteParameter_DetailListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this->first_time) {
        java::awt::Point location = this$0->getLocation();
        this$0->detail_window->setLocation((static_cast<int32_t>(location.getX()) + 200), (static_cast<int32_t>(location.getY()) + 100));
        (java::fr_assign(this->first_time, false));
    }
    this$0->detail_window->setVisible(true);
}

WindowAutorouteParameter_LayerActiveListener::WindowAutorouteParameter_LayerActiveListener(gui::WindowAutorouteParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteParameter_LayerActiveListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    int32_t curr_layer_no = java::fr_num(this$0->board_handling->get_routing_board()->layer_structure->get_layer_no(java::fr_num(this->signal_layer_no)));
    this$0->board_handling->settings->autoroute_settings->set_layer_active(java::fr_num(curr_layer_no), java::fr_num(this$0->signal_layer_active_arr[this->signal_layer_no]->isSelected()));
}

WindowAutorouteParameter_PreferredDirectionListener::WindowAutorouteParameter_PreferredDirectionListener(gui::WindowAutorouteParameter* p_this$0, int32_t p_layer_no) : this$0(p_this$0) {
    (java::fr_assign(this->signal_layer_no, p_layer_no));
}

void WindowAutorouteParameter_PreferredDirectionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    int32_t curr_layer_no = java::fr_num(this$0->board_handling->get_routing_board()->layer_structure->get_layer_no(java::fr_num(this->signal_layer_no)));
    this$0->board_handling->settings->autoroute_settings->set_preferred_direction_is_horizontal(java::fr_num(curr_layer_no), java::fr_num(java::fr_eq(this$0->combo_box_arr[this->signal_layer_no]->getSelectedItem(), this$0->horizontal)));
}

WindowAutorouteParameter_ViasAllowedListener::WindowAutorouteParameter_ViasAllowedListener(gui::WindowAutorouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteParameter_ViasAllowedListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->autoroute_settings->set_vias_allowed(java::fr_num(this$0->vias_allowed->isSelected()));
}

WindowAutorouteParameter_FanoutListener::WindowAutorouteParameter_FanoutListener(gui::WindowAutorouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteParameter_FanoutListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    interactive::AutorouteSettings* autoroute_settings = java::narrow<interactive::AutorouteSettings*>(this$0->board_handling->settings->autoroute_settings);
    autoroute_settings->set_with_fanout(java::fr_num(this$0->fanout_pass_button->isSelected()));
    autoroute_settings->set_pass_no(java::fr_num(1));
}

WindowAutorouteParameter_AutorouteListener::WindowAutorouteParameter_AutorouteListener(gui::WindowAutorouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteParameter_AutorouteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    interactive::AutorouteSettings* autoroute_settings = java::narrow<interactive::AutorouteSettings*>(this$0->board_handling->settings->autoroute_settings);
    autoroute_settings->set_with_autoroute(java::fr_num(this$0->autoroute_pass_button->isSelected()));
    autoroute_settings->set_pass_no(java::fr_num(1));
}

WindowAutorouteParameter_PostrouteListener::WindowAutorouteParameter_PostrouteListener(gui::WindowAutorouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowAutorouteParameter_PostrouteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    interactive::AutorouteSettings* autoroute_settings = java::narrow<interactive::AutorouteSettings*>(this$0->board_handling->settings->autoroute_settings);
    autoroute_settings->set_with_postroute(java::fr_num(this$0->postroute_pass_button->isSelected()));
    autoroute_settings->set_pass_no(java::fr_num(1));
}
}
