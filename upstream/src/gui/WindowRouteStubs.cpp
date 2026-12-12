#include "gui/WindowRouteStubs.h"
#include "gui/fr_package.h"
#include "datastructures/Signum.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "board/Item.h"
#include "board/BasicBoard.h"
#include "board/Trace.h"
#include "board/Item.h"
#include "board/Via.h"
#include "rules/Net.h"
#include "datastructures/Signum.h"
#include "geometry/planar/FloatPoint.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowRouteStubs::WindowRouteStubs(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x43\x6c\x65\x61\x6e\x75\x70\x57\x69\x6e\x64\x6f\x77\x73", 28), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x65\x5f\x73\x74\x75\x62\x73", 11)));
    this->list_empty_message->setText(resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x72\x6f\x75\x74\x65\x5f\x73\x74\x75\x62\x73\x5f\x66\x6f\x75\x6e\x64", 20)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x52\x6f\x75\x74\x65\x53\x74\x75\x62\x73", 27));
}

void WindowRouteStubs::fill_list() {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<gui::WindowRouteStubs_RouteStubInfo*>* route_stub_info_set = java::narrow<java::util::TreeSet<gui::WindowRouteStubs_RouteStubInfo*>*>(new java::util::TreeSet<gui::WindowRouteStubs_RouteStubInfo*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (!((java::narrow<board::Trace*>(curr_item) != nullptr) || (java::narrow<board::Via*>(curr_item) != nullptr))) {
            continue;
        }
        if ((!java::fr_eq(curr_item->net_count(), 1))) {
            continue;
        }
        geometry::planar::FloatPoint* stub_location = nullptr;
        int32_t stub_layer;
        if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_all_contacts());
            if (contact_list->isEmpty()) {
                (java::fr_assign(stub_layer, curr_item->first_layer()));
            } else {
                java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contact_list->iterator());
                board::Item* curr_contact_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                int32_t first_contact_first_layer = java::fr_num(curr_contact_item->first_layer());
                int32_t first_contact_last_layer = java::fr_num(curr_contact_item->last_layer());
                bool all_contacts_on_one_layer = java::fr_num(true);
                while (it->hasNext()) {
                        (java::fr_assign(curr_contact_item, java::narrow<board::Item*>(it->next())));
                        if (((!java::fr_eq(curr_contact_item->first_layer(), first_contact_first_layer)) || (!java::fr_eq(curr_contact_item->last_layer(), first_contact_last_layer)))) {
                            (java::fr_assign(all_contacts_on_one_layer, false));
                            break;
                        }
                    }
                if (!all_contacts_on_one_layer) {
                    continue;
                }
                if (((java::fr_cmp(curr_item->first_layer(), first_contact_first_layer) >= 0) && (java::fr_cmp(curr_item->last_layer(), first_contact_first_layer) <= 0))) {
                    (java::fr_assign(stub_layer, first_contact_first_layer));
                } else {
                    (java::fr_assign(stub_layer, first_contact_last_layer));
                }
            }
            (java::fr_assign(stub_location, java::narrow<board::Via*>(curr_item)->get_center()->to_float()));
        } else {
            board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
            if (curr_trace->get_start_contacts()->isEmpty()) {
                (java::fr_assign(stub_location, curr_trace->first_corner()->to_float()));
            } else             if (curr_trace->get_end_contacts()->isEmpty()) {
                (java::fr_assign(stub_location, curr_trace->last_corner()->to_float()));
            } else {
                continue;
            }
            (java::fr_assign(stub_layer, curr_trace->get_layer()));
        }
        gui::WindowRouteStubs_RouteStubInfo* curr_route_stub_info = java::narrow<gui::WindowRouteStubs_RouteStubInfo*>(new gui::WindowRouteStubs_RouteStubInfo(this, curr_item, stub_location, stub_layer));
        route_stub_info_set->add(curr_route_stub_info);
    }
    }
    for (auto* fr_fe_curr_info : java::iterate(route_stub_info_set)) {
        gui::WindowRouteStubs_RouteStubInfo* curr_info = java::narrow<gui::WindowRouteStubs_RouteStubInfo*>(fr_fe_curr_info);
{
        this->add_to_list(curr_info);
    }
    }
    this->list->setVisibleRowCount(java::lang::Math::min(route_stub_info_set->size(), DEFAULT_TABLE_SIZE));
}

void WindowRouteStubs::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_list_values = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_list_values->size(), 0) <= 0)) {
        return;
    }
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_list_values->size()) < 0); ++i) {
        selected_items->add(java::narrow<gui::WindowRouteStubs_RouteStubInfo*>(selected_list_values->get(i))->stub_item);
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
    board_handling->select_items(selected_items);
    board_handling->zoom_selection();
}

WindowRouteStubs_RouteStubInfo::WindowRouteStubs_RouteStubInfo(gui::WindowRouteStubs* p_this$0, board::Item* p_stub, geometry::planar::FloatPoint* p_location, int32_t p_layer_no) : this$0(p_this$0) {
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    (java::fr_assign(this->stub_item, p_stub));
    (java::fr_assign(this->location, board_handling->coordinate_transform->board_to_user(p_location)));
    (java::fr_assign(this->layer_no, p_layer_no));
    int32_t net_no = java::fr_num(p_stub->get_net_no(java::fr_num(0)));
    (java::fr_assign(this->net, board_handling->get_routing_board()->rules->nets->get(net_no)));
}

QString WindowRouteStubs_RouteStubInfo::toString() {
    QString item_string;
    if ((java::narrow<board::Trace*>(this->stub_item) != nullptr)) {
        (java::fr_assign(item_string, this$0->resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65", 5))));
    } else {
        (java::fr_assign(item_string, this$0->resources.getString(QString::fromUtf8("\x76\x69\x61", 3))));
    }
    QString layer_name = this$0->board_frame->board_panel->board_handling->get_routing_board()->layer_structure->arr[this->layer_no]->name;
    QString result = ((((((((((((item_string + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x73\x74\x75\x62\x5f\x6e\x65\x74", 8))) + QString::fromUtf8("\x20", 1)) + this->net->name) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)) + this->location->to_string(java::fr_deref(this$0->board_frame->get_locale()))) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)) + layer_name);
    return result;
}

int32_t WindowRouteStubs_RouteStubInfo::compareTo(gui::WindowRouteStubs_RouteStubInfo* p_other) {
    int32_t result = java::fr_num(this->net->name.compare(p_other->net->name));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, datastructures::Signum::as_int(java::fr_num((this->location->x - p_other->location->x)))));
    }
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, datastructures::Signum::as_int(java::fr_num((this->location->y - p_other->location->y)))));
    }
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, (this->layer_no - p_other->layer_no)));
    }
    return java::fr_num(result);
}
}
