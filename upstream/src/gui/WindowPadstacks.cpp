#include "gui/WindowPadstacks.h"
#include "gui/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "library/Padstack.h"
#include "library/Padstacks.h"
#include "board/DrillItem.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/UndoableObjects.h"
#include "library/Padstacks.h"
#include "library/Padstack.h"

namespace gui {
WindowPadstacks::WindowPadstacks(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x73", 9)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x4c\x69\x62\x72\x61\x72\x79\x50\x61\x64\x73\x74\x61\x63\x6b\x73", 33));
}

void WindowPadstacks::fill_list() {
    library::Padstacks* padstacks = java::narrow<library::Padstacks*>(this->board_frame->board_panel->board_handling->get_routing_board()->library->padstacks);
    java::Array<library::Padstack*> sorted_arr = java::Array<library::Padstack*>(padstacks->count());
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        (java::fr_assign(sorted_arr[i], padstacks->get((i + 1))));
    }
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        this->add_to_list(sorted_arr[i]);
    }
    this->list->setVisibleRowCount(java::lang::Math::min(padstacks->count(), DEFAULT_TABLE_SIZE));
}

void WindowPadstacks::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_padstacks = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_padstacks->size(), 0) <= 0)) {
        return;
    }
    java::util::Collection<library::Padstack*>* padstack_list = java::narrow<java::util::Collection<library::Padstack*>*>(new java::util::LinkedList<library::Padstack*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_padstacks->size()) < 0); ++i) {
        padstack_list->add(java::narrow<library::Padstack*>(selected_padstacks->get(i)));
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<board::Item*>* board_instances = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(routing_board->item_list->start_read_object());
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_object = java::narrow<datastructures::UndoableObjects_Storable*>(routing_board->item_list->read_object(it));
        if (java::fr_eq(curr_object, nullptr)) {
            break;
        }
        if ((java::narrow<board::DrillItem*>(curr_object) != nullptr)) {
            library::Padstack* curr_padstack = java::narrow<library::Padstack*>(java::narrow<board::DrillItem*>(curr_object)->get_padstack());
            for (auto* fr_fe_curr_selected_padstack : java::iterate(padstack_list)) {
                library::Padstack* curr_selected_padstack = java::narrow<library::Padstack*>(fr_fe_curr_selected_padstack);
{
                if (java::fr_eq(curr_padstack, curr_selected_padstack)) {
                    board_instances->add(java::narrow<board::Item*>(curr_object));
                    break;
                }
            }
            }
        }
    }
    this->board_frame->board_panel->board_handling->select_items(board_instances);
    this->board_frame->board_panel->board_handling->zoom_selection();
}
}
