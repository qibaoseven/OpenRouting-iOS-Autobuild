#include "interactive/RouteState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "board/Trace.h"
#include "board/Via.h"
#include "board/PolylineTrace.h"
#include "board/ConductionArea.h"
#include "board/DrillItem.h"
#include "board/Item.h"
#include "board/RoutingBoard.h"
#include "board/ItemSelectionFilter.h"
#include "board/PolylineTrace.h"
#include "board/DrillItem.h"
#include "board/ConductionArea.h"
#include "board/Pin.h"
#include "board/Layer.h"
#include "board/Trace.h"
#include "board/RoutingBoard.h"
#include "board/LayerStructure.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ItemSelectionFilter.h"
#include "rules/Net.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
RouteState::RouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->route = nullptr;
    this->routing_target_set = nullptr;
    this->observers_activated = false;

}

RouteState::RouteState() {
    this->route = nullptr;
    this->routing_target_set = nullptr;
    this->observers_activated = false;
}

interactive::RouteState* RouteState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    if (!(java::narrow<interactive::MenuState*>(p_parent_state) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65\x2e\x67\x65\x74\x5f\x69\x6e\x73\x74\x61\x6e\x63\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x61\x72\x65\x6e\x74\x20\x73\x74\x61\x74\x65", 48));
    }
    p_board_handling->display_layer_messsage();
    geometry::planar::IntPoint* location = java::narrow<geometry::planar::IntPoint*>(p_location->round());
    board::Item* picked_item = java::narrow<board::Item*>(RouteState::start_ok(java::narrow<geometry::planar::IntPoint*>(location), java::narrow<interactive::BoardHandling*>(p_board_handling)));
    if (java::fr_eq(picked_item, nullptr)) {
        return nullptr;
    }
    int32_t net_count = java::fr_num(picked_item->net_count());
    if ((java::fr_cmp(net_count, 0) <= 0)) {
        return nullptr;
    }
    java::Array<int32_t> route_net_no_arr;
    if (((java::narrow<board::Pin*>(picked_item) != nullptr) && (java::fr_cmp(net_count, 1) > 0))) {
        (java::fr_assign(route_net_no_arr, RouteState::get_route_net_numbers_at_tie_pin(java::narrow<board::Pin*>(java::narrow<board::Pin*>(picked_item)), java::fr_num(p_board_handling->settings->layer))));
    } else {
        (java::fr_assign(route_net_no_arr, java::Array<int32_t>(net_count)));
        for (int32_t i = 0; (java::fr_cmp(i, net_count) < 0); ++i) {
            (java::fr_assign(route_net_no_arr[i], picked_item->get_net_no(java::fr_num(i))));
        }
    }
    if ((java::fr_cmp(route_net_no_arr.length, 0) <= 0)) {
        return nullptr;
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(p_board_handling->get_routing_board());
    java::Array<int32_t> trace_half_widths = java::Array<int32_t>(routing_board->get_layer_count());
    java::Array<int8_t> layer_active_arr = java::Array<bool>(trace_half_widths.length);
    for (int32_t i = 0; (java::fr_cmp(i, trace_half_widths.length) < 0); ++i) {
        (java::fr_assign(trace_half_widths[i], p_board_handling->get_trace_halfwidth(java::fr_num(route_net_no_arr[0]), java::fr_num(i))));
        (java::fr_assign(layer_active_arr[i], false));
        for (int32_t j = 0; (java::fr_cmp(j, route_net_no_arr.length) < 0); ++j) {
            if (p_board_handling->is_active_routing_layer(java::fr_num(route_net_no_arr[j]), java::fr_num(i))) {
                (java::fr_assign(layer_active_arr[i], true));
            }
        }
    }
    int32_t trace_clearance_class = java::fr_num(p_board_handling->get_trace_clearance_class(java::fr_num(route_net_no_arr[0])));
    bool start_ok = java::fr_num(true);
    if ((java::narrow<board::Trace*>(picked_item) != nullptr)) {
        board::Trace* picked_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(picked_item));
        geometry::planar::Point* picked_corner = java::narrow<geometry::planar::Point*>(picked_trace->nearest_end_point(java::narrow<geometry::planar::Point*>(location)));
        if (((java::narrow<geometry::planar::IntPoint*>(picked_corner) != nullptr) && (java::fr_cmp(p_location->distance(java::narrow<geometry::planar::FloatPoint*>(picked_corner->to_float())), (5 * picked_trace->get_half_width())) < 0))) {
            (java::fr_assign(location, java::narrow<geometry::planar::IntPoint*>(picked_corner)));
        } else {
            if ((java::narrow<board::PolylineTrace*>(picked_trace) != nullptr)) {
                geometry::planar::FloatPoint* nearest_point = java::narrow<geometry::planar::FloatPoint*>(java::narrow<board::PolylineTrace*>(picked_trace)->polyline()->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_location)));
                (java::fr_assign(location, nearest_point->round()));
            }
            if (!routing_board->connect_to_trace(java::narrow<geometry::planar::IntPoint*>(location), java::narrow<board::Trace*>(picked_trace), java::fr_num(picked_trace->get_half_width()), java::fr_num(picked_trace->clearance_class_no()))) {
                (java::fr_assign(start_ok, false));
            }
        }
        if ((start_ok && !p_board_handling->settings->manual_rule_selection)) {
            java::Array<int32_t> new_trace_half_widths = java::Array<int32_t>(trace_half_widths.length);
            java::arraycopy(trace_half_widths, 0, new_trace_half_widths, 0, trace_half_widths.length);
            (java::fr_assign(new_trace_half_widths[picked_trace->get_layer()], picked_trace->get_half_width()));
            (java::fr_assign(trace_half_widths, new_trace_half_widths));
            (java::fr_assign(trace_clearance_class, picked_trace->clearance_class_no()));
        }
    } else     if ((java::narrow<board::DrillItem*>(picked_item) != nullptr)) {
        board::DrillItem* drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(picked_item));
        geometry::planar::Point* center = java::narrow<geometry::planar::Point*>(drill_item->get_center());
        if ((java::narrow<geometry::planar::IntPoint*>(center) != nullptr)) {
            (java::fr_assign(location, java::narrow<geometry::planar::IntPoint*>(center)));
        }
    }
    if (!start_ok) {
        return nullptr;
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(routing_board->rules->nets->get(route_net_no_arr[0]));
    if (java::fr_eq(curr_net, nullptr)) {
        return nullptr;
    }
    bool is_stitch_route = java::fr_num(((p_board_handling->settings->is_stitch_route || curr_net->get_class()->is_shove_fixed()) || !curr_net->get_class()->get_pull_tight()));
    routing_board->generate_snapshot();
    interactive::RouteState* new_instance = nullptr;
    if (is_stitch_route) {
        (java::fr_assign(new_instance, new interactive::StitchRouteState(p_parent_state, p_board_handling, p_logfile)));
    } else {
        (java::fr_assign(new_instance, new interactive::DynamicRouteState(p_parent_state, p_board_handling, p_logfile)));
    }
    (java::fr_assign(new_instance->routing_target_set, picked_item->get_unconnected_set(java::fr_num(-1))));
    (java::fr_assign(new_instance->route, new interactive::Route(location, p_board_handling->settings->layer, trace_half_widths, layer_active_arr, route_net_no_arr, trace_clearance_class, p_board_handling->get_via_rule(java::fr_num(route_net_no_arr[0])), p_board_handling->settings->push_enabled, p_board_handling->settings->trace_pull_tight_region_width, p_board_handling->settings->trace_pull_tight_accuracy, picked_item, new_instance->routing_target_set, routing_board, is_stitch_route, p_board_handling->settings->automatic_neckdown, p_board_handling->settings->via_snap_to_smd_center, p_board_handling->settings->hilight_routing_obstacle)));
    (java::fr_assign(new_instance->observers_activated, !routing_board->observers_active()));
    if (new_instance->observers_activated) {
        routing_board->start_notify_observers();
    }
    p_board_handling->repaint();
    if ((!java::fr_eq(new_instance, nullptr))) {
        if ((!java::fr_eq(new_instance->logfile, nullptr))) {
            new_instance->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CREATING_TRACE), p_location);
            p_board_handling->hide_ratsnest();
        }
        new_instance->display_default_message();
    }
    return java::narrow<interactive::RouteState*>(new_instance);
}

board::Item* RouteState::start_ok(geometry::planar::IntPoint* p_location, interactive::BoardHandling* p_hdlg) {
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(p_hdlg->get_routing_board());
    board::Item* picked_item = java::narrow<board::Item*>(routing_board->pick_nearest_routing_item(java::narrow<geometry::planar::Point*>(p_location), java::fr_num(p_hdlg->settings->layer), java::narrow<board::Item*>(nullptr)));
    int32_t layer_count = java::fr_num(routing_board->get_layer_count());
    if ((java::fr_eq(picked_item, nullptr) && p_hdlg->settings->select_on_all_visible_layers)) {
        (java::fr_assign(picked_item, RouteState::pick_routing_item(java::narrow<geometry::planar::IntPoint*>(p_location), java::fr_num(0), java::narrow<interactive::BoardHandling*>(p_hdlg))));
        if (java::fr_eq(picked_item, nullptr)) {
            (java::fr_assign(picked_item, RouteState::pick_routing_item(java::narrow<geometry::planar::IntPoint*>(p_location), java::fr_num((layer_count - 1)), java::narrow<interactive::BoardHandling*>(p_hdlg))));
        }
        if (java::fr_eq(picked_item, nullptr)) {
            for (int32_t i = 1; (java::fr_cmp(i, (layer_count - 1)) < 0); ++i) {
                if (routing_board->layer_structure->arr[i]->is_signal) {
                    (java::fr_assign(picked_item, RouteState::pick_routing_item(java::narrow<geometry::planar::IntPoint*>(p_location), java::fr_num(i), java::narrow<interactive::BoardHandling*>(p_hdlg))));
                    if ((!java::fr_eq(picked_item, nullptr))) {
                        break;
                    }
                }
            }
        }
        if (java::fr_eq(picked_item, nullptr)) {
            for (int32_t i = 1; (java::fr_cmp(i, (layer_count - 1)) < 0); ++i) {
                if (!routing_board->layer_structure->arr[i]->is_signal) {
                    (java::fr_assign(picked_item, RouteState::pick_routing_item(java::narrow<geometry::planar::IntPoint*>(p_location), java::fr_num(i), java::narrow<interactive::BoardHandling*>(p_hdlg))));
                    if ((!java::fr_eq(picked_item, nullptr))) {
                        break;
                    }
                }
            }
        }
    }
    return java::narrow<board::Item*>(picked_item);
}

board::Item* RouteState::pick_routing_item(geometry::planar::IntPoint* p_location, int32_t p_layer_no, interactive::BoardHandling* p_hdlg) {
    if ((java::fr_eq(p_layer_no, p_hdlg->settings->layer) || (java::fr_cmp(p_hdlg->graphics_context->get_layer_visibility(java::fr_num(p_layer_no)), 0) <= 0))) {
        return nullptr;
    }
    board::Item* picked_item = java::narrow<board::Item*>(p_hdlg->get_routing_board()->pick_nearest_routing_item(java::narrow<geometry::planar::Point*>(p_location), java::fr_num(p_layer_no), java::narrow<board::Item*>(nullptr)));
    if ((!java::fr_eq(picked_item, nullptr))) {
        p_hdlg->set_layer(java::fr_num(picked_item->first_layer()));
    }
    return java::narrow<board::Item*>(picked_item);
}

interactive::InteractiveState* RouteState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}

interactive::InteractiveState* RouteState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* curr_return_state = java::narrow<interactive::InteractiveState*>(this);
    if (java::lang::Character::isDigit(p_key_char)) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
        int32_t d = java::fr_num(java::lang::Character::digit(p_key_char, 10));
        (java::fr_assign(d, java::lang::Math::min(d, layer_structure->signal_layer_count())));
        (java::fr_assign(d, java::lang::Math::max((d - 1), 0)));
        board::Layer* new_layer = java::narrow<board::Layer*>(layer_structure->get_signal_layer(java::fr_num(d)));
        (java::fr_assign(d, layer_structure->get_no(new_layer)));
        if ((java::fr_cmp(d, 0) >= 0)) {
            this->change_layer_action(java::fr_num(d));
        }
    } else     if (java::fr_eq(p_key_char, '+')) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
        int32_t current_layer_no = java::fr_num(this->hdlg->settings->layer);
        for (; ; ) {
            ++current_layer_no;
            if (((java::fr_cmp(current_layer_no, layer_structure->arr.length) >= 0) || layer_structure->arr[current_layer_no]->is_signal)) {
                break;
            }
        }
        if ((java::fr_cmp(current_layer_no, layer_structure->arr.length) < 0)) {
            this->change_layer_action(java::fr_num(current_layer_no));
        }
    } else     if (java::fr_eq(p_key_char, '-')) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
        int32_t current_layer_no = java::fr_num(this->hdlg->settings->layer);
        for (; ; ) {
            --current_layer_no;
            if (((java::fr_cmp(current_layer_no, 0) < 0) || layer_structure->arr[current_layer_no]->is_signal)) {
                break;
            }
        }
        if ((java::fr_cmp(current_layer_no, 0) >= 0)) {
            this->change_layer_action(java::fr_num(current_layer_no));
        }
    } else {
        (java::fr_assign(curr_return_state, interactive::InteractiveState::key_typed(p_key_char)));
    }
    return java::narrow<interactive::InteractiveState*>(curr_return_state);
}

interactive::InteractiveState* RouteState::add_corner(geometry::planar::FloatPoint* p_location) {
    bool route_completed = java::fr_num(route->next_corner(java::narrow<geometry::planar::FloatPoint*>(p_location)));
    QString layer_string = this->hdlg->get_routing_board()->layer_structure->arr[route->nearest_target_layer()]->name;
    this->hdlg->screen_messages->set_target_layer(layer_string);
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
    }
    if (route_completed) {
        if (this->observers_activated) {
            this->hdlg->get_routing_board()->end_notify_observers();
            (java::fr_assign(this->observers_activated, false));
        }
    }
    interactive::InteractiveState* result = nullptr;
    if (route_completed) {
        (java::fr_assign(result, this->return_state));
        this->hdlg->screen_messages->clear();
        for (auto fr_fe_curr_net_no : java::iterate(this->route->net_no_arr)) {
            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
            this->hdlg->update_ratsnest(java::fr_num(curr_net_no));
        }
        }
    } else {
        (java::fr_assign(result, this));
    }
    this->hdlg->recalculate_length_violations();
    this->hdlg->repaint(java::narrow<java::awt::Rectangle*>(this->hdlg->get_graphics_update_rectangle()));
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* RouteState::cancel() {
    board::Trace* tail = java::narrow<board::Trace*>(this->hdlg->get_routing_board()->get_trace_tail(route->get_last_corner(), this->hdlg->settings->layer, route->net_no_arr));
    if ((!java::fr_eq(tail, nullptr))) {
        java::util::Collection<board::Item*>* remove_items = java::narrow<java::util::Collection<board::Item*>*>(tail->get_connection_items(board::Item_StopConnectionOption::VIA));
        if (this->hdlg->settings->push_enabled) {
            this->hdlg->get_routing_board()->remove_items_and_pull_tight(remove_items, java::fr_num(this->hdlg->settings->trace_pull_tight_region_width), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), java::fr_num(false));
        } else {
            this->hdlg->get_routing_board()->remove_items(remove_items, false);
        }
    }
    if (this->observers_activated) {
        this->hdlg->get_routing_board()->end_notify_observers();
        (java::fr_assign(this->observers_activated, false));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CANCEL_SCOPE));
    }
    this->hdlg->screen_messages->clear();
    for (auto fr_fe_curr_net_no : java::iterate(this->route->net_no_arr)) {
        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_no));
    }
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

bool RouteState::change_layer_action(int32_t p_new_layer) {
    bool result = java::fr_num(true);
    if (((java::fr_cmp(p_new_layer, 0) >= 0) && (java::fr_cmp(p_new_layer, this->hdlg->get_routing_board()->get_layer_count()) < 0))) {
        if (((!java::fr_eq(this->route, nullptr)) && !this->route->is_layer_active(java::fr_num(p_new_layer)))) {
            QString layer_name = this->hdlg->get_routing_board()->layer_structure->arr[p_new_layer]->name;
            this->hdlg->screen_messages->set_status_message(((((this->resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x6e\x6f\x74\x5f\x63\x68\x61\x6e\x67\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6c\x61\x79\x65\x72", 31)) + QString::fromUtf8("\x20", 1)) + layer_name) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x69\x73\x5f\x6e\x6f\x74\x5f\x61\x63\x74\x69\x76\x65\x5f\x66\x6f\x72\x5f\x74\x68\x65\x5f\x63\x75\x72\x72\x65\x6e\x74\x5f\x6e\x65\x74", 33))));
        }
        if (java::fr_eq(this->route, nullptr))
            return java::fr_num(false);
        bool change_layer_succeeded = java::fr_num(route->change_layer(java::fr_num(p_new_layer)));
        if (change_layer_succeeded) {
            bool connected_to_plane = java::fr_num(false);
            int32_t old_layer = java::fr_num(this->hdlg->settings->get_layer());
            board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::VIAS));
            java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->get_routing_board()->pick_items(route->get_last_corner(), old_layer, selection_filter));
            board::Via* new_via = nullptr;
            for (auto* fr_fe_curr_via : java::iterate(picked_items)) {
                board::Item* curr_via = java::narrow<board::Item*>(fr_fe_curr_via);
{
                if (curr_via->shares_net_no(route->net_no_arr)) {
                    (java::fr_assign(new_via, java::narrow<board::Via*>(curr_via)));
                    break;
                }
            }
            }
            if ((!java::fr_eq(new_via, nullptr))) {
                int32_t from_layer;
                int32_t to_layer;
                if ((java::fr_cmp(old_layer, p_new_layer) < 0)) {
                    (java::fr_assign(from_layer, (old_layer + 1)));
                    (java::fr_assign(to_layer, p_new_layer));
                } else {
                    (java::fr_assign(from_layer, p_new_layer));
                    (java::fr_assign(to_layer, (old_layer - 1)));
                }
                java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(new_via->get_normal_contacts());
                for (auto* fr_fe_curr_item : java::iterate(contacts)) {
                    board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
                    if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                        board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
                        if (((java::fr_cmp(curr_area->get_layer(), from_layer) >= 0) && (java::fr_cmp(curr_area->get_layer(), to_layer) <= 0))) {
                            (java::fr_assign(connected_to_plane, true));
                            break;
                        }
                    }
                }
                }
            }
            if (connected_to_plane) {
                this->hdlg->set_interactive_state(java::narrow<interactive::InteractiveState*>(this->return_state));
                for (auto fr_fe_curr_net_no : java::iterate(this->route->net_no_arr)) {
                    int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
                    this->hdlg->update_ratsnest(java::fr_num(curr_net_no));
                }
                }
            } else {
                this->hdlg->set_layer(java::fr_num(p_new_layer));
                QString layer_name = this->hdlg->get_routing_board()->layer_structure->arr[p_new_layer]->name;
                this->hdlg->screen_messages->set_status_message(((this->resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x63\x68\x61\x6e\x67\x65\x64\x5f\x74\x6f", 16)) + QString::fromUtf8("\x20", 1)) + layer_name));
                this->hdlg->get_routing_board()->generate_snapshot();
            }
            if ((!java::fr_eq(logfile, nullptr))) {
                this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CHANGE_LAYER), p_new_layer);
            }
        } else {
            int32_t shove_failing_layer = java::fr_num(this->hdlg->get_routing_board()->get_shove_failing_layer());
            if ((java::fr_cmp(shove_failing_layer, 0) >= 0)) {
                QString layer_name = this->hdlg->get_routing_board()->layer_structure->arr[this->hdlg->get_routing_board()->get_shove_failing_layer()]->name;
                this->hdlg->screen_messages->set_status_message(((this->resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x6e\x6f\x74\x5f\x63\x68\x61\x6e\x67\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6f\x66\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 46)) + QString::fromUtf8("\x20", 1)) + layer_name));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65\x2e\x63\x68\x61\x6e\x67\x65\x5f\x6c\x61\x79\x65\x72\x5f\x61\x63\x74\x69\x6f\x6e\x3a\x20\x73\x68\x6f\x76\x65\x5f\x66\x61\x69\x6c\x69\x6e\x67\x5f\x6c\x61\x79\x65\x72\x20\x6e\x6f\x74\x20\x73\x65\x74", 59));
            }
            (java::fr_assign(result, false));
        }
        this->hdlg->repaint();
    }
    return java::fr_num(result);
}

java::Array<int32_t> RouteState::get_route_net_numbers_at_tie_pin(board::Pin* p_pin, int32_t p_layer) {
    java::util::TreeSet<java::lang::Integer*>* net_number_list = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    for (int32_t i = 0; (java::fr_cmp(i, p_pin->net_count()) < 0); ++i) {
        net_number_list->add(p_pin->get_net_no(i));
    }
    java::util::TreeSet<board::Item*>* contacts = java::narrow<java::util::TreeSet<board::Item*>*>(p_pin->get_normal_contacts());
    for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (((java::fr_cmp(curr_contact->first_layer(), p_layer) <= 0) && (java::fr_cmp(curr_contact->last_layer(), p_layer) >= 0))) {
            for (int32_t i = 0; (java::fr_cmp(i, curr_contact->net_count()) < 0); ++i) {
                net_number_list->remove(curr_contact->get_net_no(java::fr_num(i)));
            }
        }
    }
    }
    java::Array<int32_t> result = java::Array<int32_t>(net_number_list->size());
    int32_t curr_ind = java::fr_num(0);
    for (auto* fr_fe_curr_net_number : java::iterate(net_number_list)) {
        java::lang::Integer* curr_net_number = java::narrow<java::lang::Integer*>(fr_fe_curr_net_number);
{
        (java::fr_assign(result[curr_ind], curr_net_number));
        ++curr_ind;
    }
    }
    return result;
}

void RouteState::draw(java::awt::Graphics* p_graphics) {
    if ((!java::fr_eq(this->route, nullptr))) {
        route->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context));
    }
}

void RouteState::display_default_message() {
    if ((!java::fr_eq(this->route, nullptr))) {
        rules::Net* curr_net = java::narrow<rules::Net*>(this->hdlg->get_routing_board()->rules->nets->get(route->net_no_arr[0]));
        this->hdlg->screen_messages->set_status_message(((this->resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6e\x65\x74", 11)) + QString::fromUtf8("\x20", 1)) + curr_net->name));
    }
}
}
