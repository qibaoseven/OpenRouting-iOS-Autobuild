#include "gui/WindowComponents.h"
#include "gui/fr_package.h"
#include "board/Component.h"
#include "board/Components.h"
#include "board/Component.h"
#include "board/Components.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"

namespace gui {
WindowComponents::WindowComponents(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73", 10)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x42\x6f\x61\x72\x64\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73", 32));
}

void WindowComponents::fill_list() {
    board::Components* components = java::narrow<board::Components*>(this->board_frame->board_panel->board_handling->get_routing_board()->components);
    java::Array<board::Component*> sorted_arr = java::Array<board::Component*>(components->count());
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        (java::fr_assign(sorted_arr[i], components->get((i + 1))));
    }
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        this->add_to_list(sorted_arr[i]);
    }
    this->list->setVisibleRowCount(java::lang::Math::min(components->count(), DEFAULT_TABLE_SIZE));
}

void WindowComponents::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_components = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_components->size(), 0) <= 0)) {
        return;
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::fr_cmp(curr_item->get_component_no(), 0) > 0)) {
            board::Component* curr_component = java::narrow<board::Component*>(routing_board->components->get(curr_item->get_component_no()));
            bool component_matches = java::fr_num(false);
            for (int32_t i = 0; (java::fr_cmp(i, selected_components->size()) < 0); ++i) {
                if (java::fr_eq(curr_component, selected_components->get(i))) {
                    (java::fr_assign(component_matches, true));
                    break;
                }
            }
            if (component_matches) {
                selected_items->add(curr_item);
            }
        }
    }
    }
    this->board_frame->board_panel->board_handling->select_items(selected_items);
    this->board_frame->board_panel->board_handling->zoom_selection();
}
}
