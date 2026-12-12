#include "gui/WindowPackages.h"
#include "gui/fr_package.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "board/Component.h"
#include "board/Components.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "library/Package.h"
#include "library/Packages.h"

namespace gui {
WindowPackages::WindowPackages(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x70\x61\x63\x6b\x61\x67\x65\x73", 8)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x4c\x69\x62\x72\x61\x72\x79\x50\x61\x63\x6b\x61\x67\x65\x73", 32));
}

void WindowPackages::fill_list() {
    library::Packages* packages = java::narrow<library::Packages*>(this->board_frame->board_panel->board_handling->get_routing_board()->library->packages);
    java::Array<library::Package*> sorted_arr = java::Array<library::Package*>(packages->count());
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        (java::fr_assign(sorted_arr[i], packages->get(java::fr_num((i + 1)))));
    }
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        this->add_to_list(sorted_arr[i]);
    }
    this->list->setVisibleRowCount(java::lang::Math::min(packages->count(), DEFAULT_TABLE_SIZE));
}

void WindowPackages::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_packages = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_packages->size(), 0) <= 0)) {
        return;
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<board::Item*>* board_instances = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::fr_cmp(curr_item->get_component_no(), 0) > 0)) {
            board::Component* curr_component = java::narrow<board::Component*>(routing_board->components->get(curr_item->get_component_no()));
            library::Package* curr_package = java::narrow<library::Package*>(curr_component->get_package());
            bool package_matches = java::fr_num(false);
            for (int32_t i = 0; (java::fr_cmp(i, selected_packages->size()) < 0); ++i) {
                if (java::fr_eq(curr_package, selected_packages->get(i))) {
                    (java::fr_assign(package_matches, true));
                    break;
                }
            }
            if (package_matches) {
                board_instances->add(curr_item);
            }
        }
    }
    }
    this->board_frame->board_panel->board_handling->select_items(board_instances);
    this->board_frame->board_panel->board_handling->zoom_selection();
}
}
