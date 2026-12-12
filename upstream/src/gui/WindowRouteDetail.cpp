#include "gui/WindowRouteDetail.h"
#include "gui/fr_package.h"
#include "board/BasicBoard.h"
#include "board/BoardOutline.h"
#include "board/BasicBoard.h"
#include "board/BoardOutline.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowRouteDetail::WindowRouteDetail(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x52\x6f\x75\x74\x65\x44\x65\x74\x61\x69\x6c", 31), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);

    java::swing::JLabel* clearance_compensation_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e", 22))));
    clearance_compensation_label->setToolTipText(resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 30)));
    lay->addWidget(clearance_compensation_label);
    (java::fr_assign(this->on_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6f\x6e", 2)))));
    (java::fr_assign(this->off_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6f\x66\x66", 3)))));
    on_button->addActionListener(new gui::WindowRouteDetail_CompensationOnListener(this));
    off_button->addActionListener(new gui::WindowRouteDetail_CompensationOffListener(this));
    java::swing::ButtonGroup* clearance_compensation_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    clearance_compensation_button_group->add(this->on_button);
    clearance_compensation_button_group->add(this->off_button);
    off_button->setSelected(true);
    lay->addWidget(this->on_button);
    lay->addWidget(this->off_button);
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    java::swing::JLabel* pull_tight_accuracy_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79", 19))));
    pull_tight_accuracy_label->setToolTipText(resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 27)));
    lay->addWidget(pull_tight_accuracy_label);
    this->accuracy_slider = new QSlider(Qt::Horizontal);
    accuracy_slider->setMaximum(this->c_max_slider_value);
    QObject::connect(accuracy_slider, &QSlider::valueChanged, this, [this](int) {
        WindowRouteDetail_SliderChangeListener lis(this);
        javax::swing::event::ChangeEvent ev;
        lis.stateChanged(&ev);
    });
    lay->addWidget(this->accuracy_slider);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->outline_keepout_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x6f\x75\x74\x73\x69\x64\x65\x5f\x6f\x75\x74\x6c\x69\x6e\x65", 23)))));
    this->outline_keepout_check_box->setSelected(false);
    this->outline_keepout_check_box->addActionListener(new gui::WindowRouteDetail_OutLineKeepoutListener(this));
    this->outline_keepout_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x6f\x75\x74\x73\x69\x64\x65\x5f\x6f\x75\x74\x6c\x69\x6e\x65\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 31)));
    lay->addWidget(this->outline_keepout_check_box);
    (java::fr_assign(separator, new java::swing::JLabel()));
    lay->addWidget(separator);
    this->refresh();
    this->pack();
    this->setResizable(false);
}

void WindowRouteDetail::refresh() {
    if (this->board_handling->get_routing_board()->search_tree_manager->is_clearance_compensation_used()) {
        this->on_button->setSelected(true);
    } else {
        this->off_button->setSelected(true);
    }
    board::BoardOutline* outline = java::narrow<board::BoardOutline*>(this->board_handling->get_routing_board()->get_outline());
    if ((!java::fr_eq(outline, nullptr))) {
        this->outline_keepout_check_box->setSelected(outline->keepout_outside_outline_generated());
    }
    int32_t accuracy_slider_value = java::fr_num(((this->c_max_slider_value - (this->board_handling->settings->get_trace_pull_tight_accuracy() / this->c_accuracy_scale_factor)) + 1));
    accuracy_slider->setValue(accuracy_slider_value);
}

WindowRouteDetail_CompensationOnListener::WindowRouteDetail_CompensationOnListener(gui::WindowRouteDetail* p_this$0) : this$0(p_this$0) {
}

void WindowRouteDetail_CompensationOnListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->set_clearance_compensation(java::fr_num(true));
}

WindowRouteDetail_CompensationOffListener::WindowRouteDetail_CompensationOffListener(gui::WindowRouteDetail* p_this$0) : this$0(p_this$0) {
}

void WindowRouteDetail_CompensationOffListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->set_clearance_compensation(java::fr_num(false));
}

WindowRouteDetail_SliderChangeListener::WindowRouteDetail_SliderChangeListener(gui::WindowRouteDetail* p_this$0) : this$0(p_this$0) {
}

void WindowRouteDetail_SliderChangeListener::stateChanged(javax::swing::event::ChangeEvent* evt) {
    int32_t new_accurracy = java::fr_num((((this$0->c_max_slider_value - this$0->accuracy_slider->value()) + 1) * this$0->c_accuracy_scale_factor));
    this$0->board_handling->settings->set_current_pull_tight_accuracy(java::fr_num(new_accurracy));
}

WindowRouteDetail_OutLineKeepoutListener::WindowRouteDetail_OutLineKeepoutListener(gui::WindowRouteDetail* p_this$0) : this$0(p_this$0) {
}

void WindowRouteDetail_OutLineKeepoutListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_handling->is_board_read_only()) {
        return;
    }
    board::BoardOutline* outline = java::narrow<board::BoardOutline*>(this$0->board_handling->get_routing_board()->get_outline());
    if ((!java::fr_eq(outline, nullptr))) {
        outline->generate_keepout_outside(java::fr_num(this$0->outline_keepout_check_box->isSelected()));
    }
}
}
