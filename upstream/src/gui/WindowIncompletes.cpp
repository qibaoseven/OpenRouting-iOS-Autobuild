#include "gui/WindowIncompletes.h"
#include "gui/fr_package.h"
#include "interactive/RatsNest.h"
#include "board/Item.h"
#include "interactive/RatsNest.h"

namespace gui {
WindowIncompletes::WindowIncompletes(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73", 11)));
    this->list_empty_message->setText(resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x65\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 15)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x49\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73", 28));
}

void WindowIncompletes::fill_list() {
    interactive::RatsNest* ratsnest = java::narrow<interactive::RatsNest*>(this->board_frame->board_panel->board_handling->get_ratsnest());
    java::Array<interactive::RatsNest_AirLine*> sorted_arr = ratsnest->get_airlines();
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        this->add_to_list(sorted_arr[i]);
    }
    this->list->setVisibleRowCount(java::lang::Math::min(sorted_arr.length, DEFAULT_TABLE_SIZE));
}

void WindowIncompletes::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_incompletes = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_incompletes->size(), 0) <= 0)) {
        return;
    }
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_incompletes->size()) < 0); ++i) {
        interactive::RatsNest_AirLine* curr_airline = java::narrow<interactive::RatsNest_AirLine*>(java::narrow<interactive::RatsNest_AirLine*>(selected_incompletes->get(i)));
        selected_items->add(curr_airline->from_item);
        selected_items->add(curr_airline->to_item);
    }
    this->board_frame->board_panel->board_handling->select_items(selected_items);
    this->board_frame->board_panel->board_handling->zoom_selection();
}
}
