#include "gui/WindowLengthViolations.h"
#include "gui/fr_package.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "rules/NetClass.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "board/Item.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "interactive/RatsNest.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowLengthViolations::WindowLengthViolations(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x4c\x65\x6e\x67\x74\x68\x56\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 36), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    this->list_empty_message->setText(resources.getString(QString::fromUtf8("\x6c\x69\x73\x74\x5f\x65\x6d\x70\x74\x79", 10)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x4c\x65\x6e\x67\x74\x68\x56\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 33));
}

void WindowLengthViolations::fill_list() {
    interactive::RatsNest* ratsnest = java::narrow<interactive::RatsNest*>(this->board_frame->board_panel->board_handling->get_ratsnest());
    rules::Nets* net_list = java::narrow<rules::Nets*>(this->board_frame->board_panel->board_handling->get_routing_board()->rules->nets);
    java::util::TreeSet<gui::WindowLengthViolations_LengthViolation*>* length_violations = java::narrow<java::util::TreeSet<gui::WindowLengthViolations_LengthViolation*>*>(new java::util::TreeSet<gui::WindowLengthViolations_LengthViolation*>());
    for (int32_t net_index = 1; (java::fr_cmp(net_index, net_list->max_net_no()) <= 0); ++net_index) {
        double curr_violation_length = java::fr_num(ratsnest->get_length_violation(java::fr_num(net_index)));
        if ((!java::fr_eq(curr_violation_length, 0))) {
            gui::WindowLengthViolations_LengthViolation* curr_length_violation = java::narrow<gui::WindowLengthViolations_LengthViolation*>(new gui::WindowLengthViolations_LengthViolation(this, net_list->get(net_index), curr_violation_length));
            length_violations->add(curr_length_violation);
        }
    }
    for (auto* fr_fe_curr_violation : java::iterate(length_violations)) {
        gui::WindowLengthViolations_LengthViolation* curr_violation = java::narrow<gui::WindowLengthViolations_LengthViolation*>(fr_fe_curr_violation);
{
        this->add_to_list(curr_violation);
    }
    }
    this->list->setVisibleRowCount(java::lang::Math::min(length_violations->size(), DEFAULT_TABLE_SIZE));
}

void WindowLengthViolations::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_violations = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_violations->size(), 0) <= 0)) {
        return;
    }
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_violations->size()) < 0); ++i) {
        gui::WindowLengthViolations_LengthViolation* curr_violation = java::narrow<gui::WindowLengthViolations_LengthViolation*>(java::narrow<gui::WindowLengthViolations_LengthViolation*>(selected_violations->get(i)));
        selected_items->addAll(curr_violation->net->get_items());
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
    board_handling->select_items(selected_items);
    board_handling->zoom_selection();
}

WindowLengthViolations_LengthViolation::WindowLengthViolations_LengthViolation(gui::WindowLengthViolations* p_this$0, rules::Net* p_net, double p_violation_length) : this$0(p_this$0) {
    (java::fr_assign(this->net, p_net));
    (java::fr_assign(this->violation_length, p_violation_length));
}

int32_t WindowLengthViolations_LengthViolation::compareTo(gui::WindowLengthViolations_LengthViolation* p_other) {
    return java::fr_num(this->net->name.compare(p_other->net->name, Qt::CaseInsensitive));
}

QString WindowLengthViolations_LengthViolation::toString() {
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    rules::NetClass* net_class = java::narrow<rules::NetClass*>(this->net->get_class());
    java::lang::Float* allowed_length = nullptr;
    QString allowed_string;
    if ((java::fr_cmp(this->violation_length, 0) > 0)) {
        (java::fr_assign(allowed_length, static_cast<float>(coordinate_transform->board_to_user(net_class->get_maximum_trace_length()))));
        (java::fr_assign(allowed_string, ((QString::fromUtf8("\x20", 1) + this$0->resources.getString(QString::fromUtf8("\x6d\x61\x78\x69\x6d\x75\x6d\x5f\x61\x6c\x6c\x6f\x77\x65\x64", 15))) + QString::fromUtf8("\x20", 1))));
    } else {
        (java::fr_assign(allowed_length, static_cast<float>(coordinate_transform->board_to_user(net_class->get_minimum_trace_length()))));
        (java::fr_assign(allowed_string, ((QString::fromUtf8("\x20", 1) + this$0->resources.getString(QString::fromUtf8("\x6d\x69\x6e\x69\x6d\x75\x6d\x5f\x61\x6c\x6c\x6f\x77\x65\x64", 15))) + QString::fromUtf8("\x20", 1))));
    }
    java::lang::Float* length = java::lang::Float::valueOf(java::fr_num(static_cast<float>(coordinate_transform->board_to_user(this->net->get_trace_length()))));
    QString result = (((((((this$0->resources.getString(QString::fromUtf8("\x6e\x65\x74", 3)) + QString::fromUtf8("\x20", 1)) + this->net->name) + this$0->resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x6c\x65\x6e\x67\x74\x68", 12))) + QString::fromUtf8("\x20", 1)) + length->toString()) + allowed_string) + allowed_length);
    return result;
}
}
