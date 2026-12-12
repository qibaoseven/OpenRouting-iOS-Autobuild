#include "gui/WindowUnconnectedRoute.h"
#include "gui/fr_package.h"
#include "board/Item.h"
#include "board/BasicBoard.h"
#include "board/Trace.h"
#include "board/Item.h"
#include "board/Via.h"
#include "rules/Net.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowUnconnectedRoute::WindowUnconnectedRoute(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    this->max_unconnected_route_info_id_no = 0;
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x43\x6c\x65\x61\x6e\x75\x70\x57\x69\x6e\x64\x6f\x77\x73", 28), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x75\x6e\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64\x5f\x72\x6f\x75\x74\x65", 17)));
    this->list_empty_message->setText(resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x75\x6e\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64\x5f\x72\x6f\x75\x74\x65\x5f\x66\x6f\x75\x6e\x64", 26)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x55\x6e\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64\x52\x6f\x75\x74\x65", 33));
}

WindowUnconnectedRoute::WindowUnconnectedRoute() {
    this->max_unconnected_route_info_id_no = 0;
}

void WindowUnconnectedRoute::fill_list() {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<board::Item*>* handled_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::TreeSet<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>* unconnected_route_info_set = java::narrow<java::util::TreeSet<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>*>(new java::util::TreeSet<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (!((java::narrow<board::Trace*>(curr_item) != nullptr) || (java::narrow<board::Via*>(curr_item) != nullptr))) {
            continue;
        }
        if (handled_items->contains(curr_item)) {
            continue;
        }
        java::util::Collection<board::Item*>* curr_connected_set = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_connected_set(java::fr_num(-1)));
        bool terminal_item_found = java::fr_num(false);
        for (auto* fr_fe_curr_connnected_item : java::iterate(curr_connected_set)) {
            board::Item* curr_connnected_item = java::narrow<board::Item*>(fr_fe_curr_connnected_item);
{
            handled_items->add(curr_connnected_item);
            if (!((java::narrow<board::Trace*>(curr_connnected_item) != nullptr) || (java::narrow<board::Via*>(curr_connnected_item) != nullptr))) {
                (java::fr_assign(terminal_item_found, true));
            }
        }
        }
        if (!terminal_item_found) {
            if (java::fr_eq(curr_item->net_count(), 1)) {
                rules::Net* curr_net = java::narrow<rules::Net*>(routing_board->rules->nets->get(curr_item->get_net_no(java::fr_num(0))));
                if ((!java::fr_eq(curr_net, nullptr))) {
                    gui::WindowUnconnectedRoute_UnconnectedRouteInfo* curr_unconnected_route_info = java::narrow<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>(new gui::WindowUnconnectedRoute_UnconnectedRouteInfo(this, curr_net, curr_connected_set));
                    unconnected_route_info_set->add(curr_unconnected_route_info);
                }
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x55\x6e\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64\x52\x6f\x75\x74\x65\x2e\x66\x69\x6c\x6c\x5f\x6c\x69\x73\x74\x3a\x20\x6e\x65\x74\x5f\x63\x6f\x75\x6e\x74\x20\x31\x20\x65\x78\x70\x65\x63\x74\x65\x64", 54));
            }
        }
    }
    }
    for (auto* fr_fe_curr_info : java::iterate(unconnected_route_info_set)) {
        gui::WindowUnconnectedRoute_UnconnectedRouteInfo* curr_info = java::narrow<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>(fr_fe_curr_info);
{
        this->add_to_list(curr_info);
    }
    }
    this->list->setVisibleRowCount(java::lang::Math::min(unconnected_route_info_set->size(), DEFAULT_TABLE_SIZE));
}

void WindowUnconnectedRoute::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_list_values = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_list_values->size(), 0) <= 0)) {
        return;
    }
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_list_values->size()) < 0); ++i) {
        selected_items->addAll(java::narrow<gui::WindowUnconnectedRoute_UnconnectedRouteInfo*>(selected_list_values->get(i))->item_list);
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
    board_handling->select_items(selected_items);
    board_handling->zoom_selection();
}

WindowUnconnectedRoute_UnconnectedRouteInfo::WindowUnconnectedRoute_UnconnectedRouteInfo(gui::WindowUnconnectedRoute* p_this$0, rules::Net* p_net, java::util::Collection<board::Item*>* p_item_list) : this$0(p_this$0) {
    (java::fr_assign(this->net, p_net));
    (java::fr_assign(this->item_list, p_item_list));
    ++this$0->max_unconnected_route_info_id_no;
    (java::fr_assign(this->id_no, this$0->max_unconnected_route_info_id_no));
    int32_t curr_trace_count = java::fr_num(0);
    int32_t curr_via_count = java::fr_num(0);
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            ++curr_trace_count;
        } else         if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            ++curr_via_count;
        }
    }
    }
    (java::fr_assign(this->trace_count, curr_trace_count));
    (java::fr_assign(this->via_count, curr_via_count));
}

QString WindowUnconnectedRoute_UnconnectedRouteInfo::toString() {
    QString result = ((((((((((this$0->resources.getString(QString::fromUtf8("\x6e\x65\x74", 3)) + QString::fromUtf8("\x20", 1)) + this->net->name) + QString::fromUtf8("\x3a\x20", 2)) + this$0->resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x63\x6f\x75\x6e\x74", 11))) + QString::fromUtf8("\x20", 1)) + this->trace_count->toString()) + QString::fromUtf8("\x2c\x20", 2)) + this$0->resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x63\x6f\x75\x6e\x74", 9))) + QString::fromUtf8("\x20", 1)) + this->via_count->toString());
    return result;
}

int32_t WindowUnconnectedRoute_UnconnectedRouteInfo::compareTo(gui::WindowUnconnectedRoute_UnconnectedRouteInfo* p_other) {
    int32_t result = java::fr_num(this->net->name.compare(p_other->net->name));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, (this->id_no - p_other->id_no)));
    }
    return java::fr_num(result);
}
}
