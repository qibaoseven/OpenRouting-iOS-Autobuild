#include "interactive/SelectedItemState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "datastructures/Stoppable.h"
#include "library/Package.h"
#include "rules/Net.h"
#include "autoroute/AutorouteEngine.h"
#include "board/Component.h"
#include "board/Connectable.h"
#include "board/DrillItem.h"
#include "board/Via.h"
#include "board/Pin.h"
#include "board/Item.h"
#include "board/ObstacleArea.h"
#include "board/PolylineTrace.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/OptViaAlgo.h"
#include "board/TestLevel.h"
#include "board/FixedState.h"
#include "board/PolylineTrace.h"
#include "board/BasicBoard.h"
#include "board/OptViaAlgo.h"
#include "board/DrillItem.h"
#include "board/Connectable.h"
#include "board/Component.h"
#include "board/ObstacleArea.h"
#include "board/Pin.h"
#include "board/RoutingBoard.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "board/Via.h"
#include "rules/Net.h"
#include "autoroute/AutorouteEngine.h"
#include "datastructures/Stoppable.h"
#include "library/Package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "gui/WindowObjectInfo.h"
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
SelectedItemState::SelectedItemState(java::util::TreeSet<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->clearance_violations = nullptr;
    (java::fr_assign(this->item_list, p_item_list));
}

SelectedItemState::SelectedItemState() {
    this->clearance_violations = nullptr;
}

interactive::SelectedItemState* SelectedItemState::get_instance(java::util::TreeSet<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    if (p_item_list->isEmpty()) {
        return nullptr;
    }
    interactive::SelectedItemState* new_state = java::narrow<interactive::SelectedItemState*>(new interactive::SelectedItemState(p_item_list, p_parent_state, p_board_handling, p_logfile));
    return java::narrow<interactive::SelectedItemState*>(new_state);
}

java::util::Collection<board::Item*>* SelectedItemState::get_item_list() {
    return java::narrow<java::util::Collection<board::Item*>*>(this->item_list);
}

interactive::InteractiveState* SelectedItemState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(this->toggle_select(java::narrow<geometry::planar::FloatPoint*>(p_location)));
}

interactive::InteractiveState* SelectedItemState::mouse_dragged(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(interactive::SelectItemsInRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile)));
}

interactive::InteractiveState* SelectedItemState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this);
    if (java::fr_eq(p_key_char, 'a')) {
        this->hdlg->autoroute_selected_items();
    } else     if (java::fr_eq(p_key_char, 'b')) {
        this->extent_to_whole_components();
    } else     if (java::fr_eq(p_key_char, 'd')) {
        (java::fr_assign(result, this->cutout_items()));
    } else     if (java::fr_eq(p_key_char, 'e')) {
        (java::fr_assign(result, this->extent_to_whole_connections()));
    } else     if (java::fr_eq(p_key_char, 'f')) {
        this->fix_items();
    } else     if (java::fr_eq(p_key_char, 'i')) {
        (java::fr_assign(result, this->info()));
    } else     if (java::fr_eq(p_key_char, 'm')) {
        (java::fr_assign(result, interactive::MoveItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()), this->item_list, java::narrow<interactive::InteractiveState*>(this->return_state), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 'n')) {
        this->extent_to_whole_nets();
    } else     if (java::fr_eq(p_key_char, 'p')) {
        this->hdlg->optimize_selected_items();
    } else     if (java::fr_eq(p_key_char, 'r')) {
        (java::fr_assign(result, interactive::ZoomRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 's')) {
        (java::fr_assign(result, this->extent_to_whole_connected_sets()));
    } else     if (java::fr_eq(p_key_char, 'u')) {
        this->unfix_items();
    } else     if (java::fr_eq(p_key_char, 'v')) {
        this->toggle_clearance_violations();
    } else     if (java::fr_eq(p_key_char, 'w')) {
        this->hdlg->zoom_selection();
    } else     if (java::fr_eq(p_key_char, java::awt::event::KeyEvent::VK_DELETE)) {
        (java::fr_assign(result, this->delete_items()));
    } else {
        (java::fr_assign(result, interactive::InteractiveState::key_typed(p_key_char)));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

void SelectedItemState::fix_items() {
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::fr_cmp(curr_ob->get_fixed_state()->ordinal(), board::FixedState::USER_FIXED->ordinal()) < 0)) {
                curr_ob->set_fixed_state(java::narrow<board::FixedState*>(board::FixedState::USER_FIXED));
            }
        }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::FIX_SELECTED_ITEMS));
    }
}

void SelectedItemState::unfix_items() {
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            curr_ob->unfix();
        }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::UNFIX_SELECTED_ITEMS));
    }
}

interactive::InteractiveState* SelectedItemState::assign_items_to_new_net() {
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board());
    board->generate_snapshot();
    bool items_already_connected = java::fr_num(false);
    rules::Net* new_net = java::narrow<rules::Net*>(board->rules->nets->new_net(java::fr_deref(this->hdlg->get_locale())));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::ObstacleArea*>(curr_item) != nullptr)) {
                board->make_conductive(java::narrow<board::ObstacleArea*>(curr_item), new_net->net_number);
            } else             if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                if (curr_item->is_connected()) {
                    (java::fr_assign(items_already_connected, true));
                } else {
                    curr_item->assign_net_no(java::fr_num(new_net->net_number));
                }
            }
        }
    if (items_already_connected) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x73\x6f\x6d\x65\x5f\x69\x74\x65\x6d\x73\x5f\x61\x72\x65\x5f\x6e\x6f\x74\x5f\x63\x68\x61\x6e\x67\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x74\x68\x65\x79\x5f\x61\x72\x65\x5f\x61\x6c\x72\x65\x61\x64\x79\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64", 61)));
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x65\x77\x5f\x6e\x65\x74\x5f\x63\x72\x65\x61\x74\x65\x64\x5f\x66\x72\x6f\x6d\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x69\x74\x65\x6d\x73", 35)));
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ASSIGN_SELECTED_TO_NEW_NET));
    }
    this->hdlg->update_ratsnest();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::assign_items_to_new_group() {
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board());
    board->generate_snapshot();
    double gravity_x = java::fr_num(0);
    double gravity_y = java::fr_num(0);
    int32_t pin_count = java::fr_num(0);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Via*>(curr_ob) != nullptr)) {
                geometry::planar::FloatPoint* curr_center = java::narrow<geometry::planar::FloatPoint*>(java::narrow<board::DrillItem*>(curr_ob)->get_center()->to_float());
                (gravity_x += curr_center->x);
                (gravity_y += curr_center->y);
                ++pin_count;
            } else {
                it->remove();
            }
        }
    if (java::fr_eq(pin_count, 0)) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    (gravity_x /= pin_count);
    (gravity_y /= pin_count);
    geometry::planar::Point* gravity_point = java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::round(gravity_x)), static_cast<int32_t>(java::lang::Math::round(gravity_y))));
    java::Array<library::Package_Pin*> pin_arr = java::Array<library::Package_Pin*>(item_list->size());
    (java::fr_assign(it, item_list->iterator()));
    for (int32_t i = 0; (java::fr_cmp(i, pin_arr.length) < 0); ++i) {
        board::Via* curr_via = java::narrow<board::Via*>(java::narrow<board::Via*>(java::narrow<board::Item*>(it->next())));
        geometry::planar::Vector* rel_coor = java::narrow<geometry::planar::Vector*>(curr_via->get_center()->difference_by(gravity_point));
        QString pin_name = java::lang::Integer::toString((i + 1));
        (java::fr_assign(pin_arr[i], new library::Package_Pin(pin_name, curr_via->get_padstack()->no, rel_coor, 0)));
    }
    library::Package* new_package = java::narrow<library::Package*>(board->library->packages->add(pin_arr));
    board::Component* new_component = java::narrow<board::Component*>(board->components->add(java::narrow<geometry::planar::Point*>(gravity_point), java::fr_num(0), java::fr_num(true), java::narrow<library::Package*>(new_package)));
    (java::fr_assign(it, item_list->iterator()));
    for (int32_t i = 0; (java::fr_cmp(i, pin_arr.length) < 0); ++i) {
        board::Via* curr_via = java::narrow<board::Via*>(java::narrow<board::Via*>(java::narrow<board::Item*>(it->next())));
        board->remove_item(curr_via);
        java::Array<int32_t> net_no_arr = java::Array<int32_t>(curr_via->net_count());
        for (int32_t j = 0; (java::fr_cmp(j, net_no_arr.length) < 0); ++j) {
            (java::fr_assign(net_no_arr[j], curr_via->get_net_no(j)));
        }
        board->insert_pin(new_component->no, i, net_no_arr, curr_via->clearance_class_no(), curr_via->get_fixed_state());
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ASSIGN_SELECTED_TO_NEW_GROUP));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::delete_items() {
    this->hdlg->get_routing_board()->generate_snapshot();
    java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    changed_nets->add(curr_item->get_net_no(java::fr_num(i)));
                }
            }
        }
    bool with_delete_fixed = java::fr_num((!java::fr_eq(this->hdlg->get_routing_board()->get_test_level(), board::TestLevel::RELEASE_VERSION)));
    bool all_items_removed;
    if (this->hdlg->settings->push_enabled) {
        (java::fr_assign(all_items_removed, this->hdlg->get_routing_board()->remove_items_and_pull_tight(this->item_list, java::fr_num(this->hdlg->settings->trace_pull_tight_region_width), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), java::fr_num(with_delete_fixed))));
    } else {
        (java::fr_assign(all_items_removed, this->hdlg->get_routing_board()->remove_items(this->item_list, with_delete_fixed)));
    }
    if (!all_items_removed) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x73\x6f\x6d\x65\x5f\x69\x74\x65\x6d\x73\x5f\x61\x72\x65\x5f\x66\x69\x78\x65\x64\x5f\x61\x6e\x64\x5f\x63\x6f\x75\x6c\x64\x5f\x74\x68\x65\x72\x65\x66\x6f\x72\x65\x5f\x6e\x6f\x74\x5f\x62\x65\x5f\x72\x65\x6d\x6f\x76\x65\x64", 55)));
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::DELETE_SELECTED));
    }
    for (auto* fr_fe_curr_net_no : java::iterate(changed_nets)) {
        java::lang::Integer* curr_net_no = java::narrow<java::lang::Integer*>(fr_fe_curr_net_no);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_no->intValue()));
    }
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::cutout_items() {
    return java::narrow<interactive::InteractiveState*>(interactive::CutoutRouteState::get_instance(this->item_list, java::narrow<interactive::InteractiveState*>(this->return_state), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile)));
}

interactive::InteractiveState* SelectedItemState::autoroute(datastructures::Stoppable* p_stoppable_thread) {
    bool saved_board_read_only = java::fr_num(this->hdlg->is_board_read_only());
    this->hdlg->set_board_read_only(java::fr_num(true));
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        QString start_message = ((this->resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65", 9)) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x73\x74\x6f\x70\x5f\x6d\x65\x73\x73\x61\x67\x65", 12)));
        this->hdlg->screen_messages->set_status_message(start_message);
    }
    java::lang::Integer* not_found_count = java::lang::Integer::valueOf(java::fr_num(0));
    java::lang::Integer* found_count = java::lang::Integer::valueOf(java::fr_num(0));
    bool interrupted = java::fr_num(false);
    java::util::Collection<board::Item*>* autoroute_item_list = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
            for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                if (!curr_item->get_unconnected_set(java::fr_num(curr_item->get_net_no(java::fr_num(i))))->isEmpty()) {
                    autoroute_item_list->add(curr_item);
                }
            }
        }
    }
    }
    int32_t items_to_go_count = java::fr_num(autoroute_item_list->size());
    this->hdlg->screen_messages->set_interactive_autoroute_info(java::fr_num(found_count), java::fr_num(not_found_count), java::fr_num(items_to_go_count));
    (java::fr_assign(this->item_list, new java::util::TreeSet<board::Item*>()));
    bool ratsnest_hidden_before = java::fr_num(this->hdlg->get_ratsnest()->is_hidden());
    if (!ratsnest_hidden_before) {
        this->hdlg->get_ratsnest()->hide();
    }
    for (auto* fr_fe_curr_item : java::iterate(autoroute_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (((!java::fr_eq(p_stoppable_thread, nullptr)) && p_stoppable_thread->is_stop_requested())) {
            (java::fr_assign(interrupted, true));
            break;
        }
        if ((!java::fr_eq(curr_item->net_count(), 1))) {
            continue;
        }
        bool contains_plane = java::fr_num(false);
        rules::Net* route_net = java::narrow<rules::Net*>(this->hdlg->get_routing_board()->rules->nets->get(curr_item->get_net_no(java::fr_num(0))));
        if ((!java::fr_eq(route_net, nullptr))) {
            (java::fr_assign(contains_plane, route_net->contains_plane()));
        }
        int32_t via_costs;
        if (contains_plane) {
            (java::fr_assign(via_costs, this->hdlg->settings->autoroute_settings->get_plane_via_costs()));
        } else {
            (java::fr_assign(via_costs, this->hdlg->settings->autoroute_settings->get_via_costs()));
        }
        this->hdlg->get_routing_board()->start_marking_changed_area();
        autoroute::AutorouteEngine_AutorouteResult* autoroute_result = java::narrow<autoroute::AutorouteEngine_AutorouteResult*>(this->hdlg->get_routing_board()->autoroute(java::narrow<board::Item*>(curr_item), java::narrow<interactive::Settings*>(hdlg->settings), java::fr_num(via_costs), java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::narrow<datastructures::TimeLimit*>(nullptr)));
        if (java::fr_eq(autoroute_result, autoroute::AutorouteEngine_AutorouteResult::ROUTED)) {
            ++found_count;
            this->hdlg->repaint();
        } else         if ((!java::fr_eq(autoroute_result, autoroute::AutorouteEngine_AutorouteResult::ALREADY_CONNECTED))) {
            ++not_found_count;
        }
        --items_to_go_count;
        this->hdlg->screen_messages->set_interactive_autoroute_info(java::fr_num(found_count), java::fr_num(not_found_count), java::fr_num(items_to_go_count));
    }
    }
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        this->hdlg->screen_messages->clear();
        QString curr_message;
        if (interrupted) {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x69\x6e\x74\x65\x72\x72\x75\x70\x74\x65\x64", 11))));
        } else {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 9))));
        }
        QString end_message = ((((((((((this->resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65", 9)) + QString::fromUtf8("\x20", 1)) + curr_message) + QString::fromUtf8("\x3a\x20", 2)) + found_count->toString()) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x5f\x66\x6f\x75\x6e\x64", 17))) + QString::fromUtf8("\x2c\x20", 2)) + not_found_count->toString()) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x5f\x6e\x6f\x74\x5f\x66\x6f\x75\x6e\x64", 21)));
        this->hdlg->screen_messages->set_status_message(end_message);
    }
    this->hdlg->set_board_read_only(java::fr_num(saved_board_read_only));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::AUTOROUTE_SELECTED));
    }
    this->hdlg->update_ratsnest();
    if (!ratsnest_hidden_before) {
        this->hdlg->get_ratsnest()->show();
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::fanout(datastructures::Stoppable* p_stoppable_thread) {
    bool saved_board_read_only = java::fr_num(this->hdlg->is_board_read_only());
    this->hdlg->set_board_read_only(java::fr_num(true));
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        QString start_message = ((this->resources.getString(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74", 6)) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x73\x74\x6f\x70\x5f\x6d\x65\x73\x73\x61\x67\x65", 12)));
        this->hdlg->screen_messages->set_status_message(start_message);
    }
    java::lang::Integer* not_found_count = java::lang::Integer::valueOf(java::fr_num(0));
    java::lang::Integer* found_count = java::lang::Integer::valueOf(java::fr_num(0));
    int32_t trace_pull_tight_accuracy = java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy);
    bool interrupted = java::fr_num(false);
    java::util::Collection<board::Pin*>* fanout_list = java::narrow<java::util::Collection<board::Pin*>*>(new java::util::LinkedList<board::Pin*>());
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            fanout_list->add(java::narrow<board::Pin*>(curr_item));
        }
    }
    }
    int32_t items_to_go_count = java::fr_num(fanout_list->size());
    this->hdlg->screen_messages->set_interactive_autoroute_info(java::fr_num(found_count), java::fr_num(not_found_count), java::fr_num(items_to_go_count));
    (java::fr_assign(this->item_list, new java::util::TreeSet<board::Item*>()));
    bool ratsnest_hidden_before = java::fr_num(this->hdlg->get_ratsnest()->is_hidden());
    if (!ratsnest_hidden_before) {
        this->hdlg->get_ratsnest()->hide();
    }
    for (auto* fr_fe_curr_pin : java::iterate(fanout_list)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        if (((!java::fr_eq(p_stoppable_thread, nullptr)) && p_stoppable_thread->is_stop_requested())) {
            (java::fr_assign(interrupted, true));
            break;
        }
        this->hdlg->get_routing_board()->start_marking_changed_area();
        autoroute::AutorouteEngine_AutorouteResult* autoroute_result = java::narrow<autoroute::AutorouteEngine_AutorouteResult*>(this->hdlg->get_routing_board()->fanout(java::narrow<board::Pin*>(curr_pin), java::narrow<interactive::Settings*>(hdlg->settings), java::fr_num(-1), java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::narrow<datastructures::TimeLimit*>(nullptr)));
        if (java::fr_eq(autoroute_result, autoroute::AutorouteEngine_AutorouteResult::ROUTED)) {
            ++found_count;
            this->hdlg->repaint();
        } else         if ((!java::fr_eq(autoroute_result, autoroute::AutorouteEngine_AutorouteResult::ALREADY_CONNECTED))) {
            ++not_found_count;
        }
        --items_to_go_count;
        this->hdlg->screen_messages->set_interactive_autoroute_info(java::fr_num(found_count), java::fr_num(not_found_count), java::fr_num(items_to_go_count));
    }
    }
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        this->hdlg->screen_messages->clear();
        QString curr_message;
        if (interrupted) {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x69\x6e\x74\x65\x72\x72\x75\x70\x74\x65\x64", 11))));
        } else {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 9))));
        }
        QString end_message = ((((((((((this->resources.getString(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74", 6)) + QString::fromUtf8("\x20", 1)) + curr_message) + QString::fromUtf8("\x3a\x20", 2)) + found_count->toString()) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x5f\x66\x6f\x75\x6e\x64", 17))) + QString::fromUtf8("\x2c\x20", 2)) + not_found_count->toString()) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x5f\x6e\x6f\x74\x5f\x66\x6f\x75\x6e\x64", 21)));
        this->hdlg->screen_messages->set_status_message(end_message);
    }
    this->hdlg->set_board_read_only(java::fr_num(saved_board_read_only));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::FANOUT_SELECTED));
    }
    this->hdlg->update_ratsnest();
    if (!ratsnest_hidden_before) {
        this->hdlg->get_ratsnest()->show();
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::pull_tight(datastructures::Stoppable* p_stoppable_thread) {
    bool saved_board_read_only = java::fr_num(this->hdlg->is_board_read_only());
    this->hdlg->set_board_read_only(java::fr_num(true));
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        QString start_message = ((this->resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74", 10)) + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x73\x74\x6f\x70\x5f\x6d\x65\x73\x73\x61\x67\x65", 12)));
        this->hdlg->screen_messages->set_status_message(start_message);
    }
    this->hdlg->get_routing_board()->start_marking_changed_area();
    bool interrupted = java::fr_num(false);
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (((!java::fr_eq(p_stoppable_thread, nullptr)) && p_stoppable_thread->is_stop_requested())) {
            (java::fr_assign(interrupted, true));
            break;
        }
        if ((!java::fr_eq(curr_item->net_count(), 1))) {
            continue;
        }
        if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
            board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item));
            bool something_changed = java::fr_num(curr_trace->pull_tight(java::fr_num(!this->hdlg->settings->push_enabled), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(p_stoppable_thread)));
            if (!something_changed) {
                curr_trace->smoothen_end_corners_fork(java::fr_num(!this->hdlg->settings->push_enabled), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(p_stoppable_thread));
            }
        } else         if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            board::OptViaAlgo::opt_via_location(java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board()), java::narrow<board::Via*>(java::narrow<board::Via*>(curr_item)), nullptr, java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), java::fr_num(10));
        }
    }
    }
    QString curr_message;
    if ((this->hdlg->settings->push_enabled && !interrupted)) {
        this->hdlg->get_routing_board()->opt_changed_area(java::Array<int32_t>(0), java::narrow<geometry::planar::IntOctagon*>(nullptr), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy), nullptr, java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::fr_num(0));
    }
    if ((!java::fr_eq(p_stoppable_thread, nullptr))) {
        if (interrupted) {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x69\x6e\x74\x65\x72\x72\x75\x70\x74\x65\x64", 11))));
        } else {
            (java::fr_assign(curr_message, this->resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 9))));
        }
        QString end_message = ((this->resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74", 10)) + QString::fromUtf8("\x20", 1)) + curr_message);
        this->hdlg->screen_messages->set_status_message(end_message);
    }
    this->hdlg->set_board_read_only(java::fr_num(saved_board_read_only));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::OPTIMIZE_SELECTED));
    }
    this->hdlg->update_ratsnest();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::assign_clearance_class(int32_t p_cl_class_index) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->hdlg->get_routing_board());
    if (((java::fr_cmp(p_cl_class_index, 0) < 0) || (java::fr_cmp(p_cl_class_index, routing_board->rules->clearance_matrix->get_class_count()) >= 0))) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ASSIGN_CLEARANCE_CLASS));
        this->logfile->add_int(java::fr_num(p_cl_class_index));
    }
    routing_board->generate_snapshot();
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (java::fr_eq(curr_item->clearance_class_no(), p_cl_class_index)) {
            continue;
        }
        curr_item->change_clearance_class(java::fr_num(p_cl_class_index));
    }
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* SelectedItemState::extent_to_whole_nets() {
    java::util::TreeSet<java::lang::Integer*>* curr_net_no_set = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    curr_net_no_set->add(curr_item->get_net_no(java::fr_num(i)));
                }
            }
        }
    java::util::TreeSet<board::Item*>* new_selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Iterator<java::lang::Integer*>* it2 = java::narrow<java::util::Iterator<java::lang::Integer*>*>(curr_net_no_set->iterator());
    while (it2->hasNext()) {
            int32_t curr_net_no = java::fr_num(java::narrow<java::lang::Integer*>(it2->next()));
            new_selected_items->addAll(this->hdlg->get_routing_board()->get_connectable_items(curr_net_no));
        }
    (java::fr_assign(this->item_list, new_selected_items));
    if (new_selected_items->isEmpty()) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::EXTEND_TO_WHOLE_NETS));
    }
    this->filter();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* SelectedItemState::extent_to_whole_components() {
    java::util::TreeSet<java::lang::Integer*>* curr_group_no_set = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::fr_cmp(curr_item->get_component_no(), 0) > 0)) {
                curr_group_no_set->add(curr_item->get_component_no());
            }
        }
    java::util::TreeSet<board::Item*>* new_selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    new_selected_items->addAll(this->item_list);
    java::util::Iterator<java::lang::Integer*>* it2 = java::narrow<java::util::Iterator<java::lang::Integer*>*>(curr_group_no_set->iterator());
    while (it2->hasNext()) {
            int32_t curr_group_no = java::fr_num(java::narrow<java::lang::Integer*>(it2->next()));
            new_selected_items->addAll(this->hdlg->get_routing_board()->get_component_items(curr_group_no));
        }
    if (new_selected_items->isEmpty()) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    (java::fr_assign(this->item_list, new_selected_items));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::EXTEND_TO_WHOLE_COMPONENTS));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* SelectedItemState::extent_to_whole_connected_sets() {
    java::util::TreeSet<board::Item*>* new_selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(this->item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
                new_selected_items->addAll(curr_item->get_connected_set(java::fr_num(-1)));
            }
        }
    if (new_selected_items->isEmpty()) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    (java::fr_assign(this->item_list, new_selected_items));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::EXTEND_TO_WHOLE_CONNECTED_SETS));
    }
    this->filter();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* SelectedItemState::extent_to_whole_connections() {
    java::util::TreeSet<board::Item*>* new_selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(this->item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
                new_selected_items->addAll(curr_item->get_connection_items());
            }
        }
    if (new_selected_items->isEmpty()) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    (java::fr_assign(this->item_list, new_selected_items));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::EXTEND_TO_WHOLE_CONNECTIONS));
    }
    this->filter();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* SelectedItemState::toggle_select(geometry::planar::FloatPoint* p_point) {
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->pick_items(java::narrow<geometry::planar::FloatPoint*>(p_point)));
    bool state_ended = java::fr_num(picked_items->isEmpty());
    if (java::fr_eq(picked_items->size(), 1)) {
        board::Item* picked_item = java::narrow<board::Item*>(java::narrow<board::Item*>(picked_items->iterator()->next()));
        if (this->item_list->contains(picked_item)) {
            this->item_list->remove(picked_item);
            if (this->item_list->isEmpty()) {
                (java::fr_assign(state_ended, true));
            }
        } else {
            this->item_list->add(picked_item);
        }
    }
    this->hdlg->repaint();
    interactive::InteractiveState* result = nullptr;
    if (state_ended) {
        (java::fr_assign(result, this->return_state));
    } else {
        (java::fr_assign(result, this));
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::TOGGLE_SELECT), p_point);
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

void SelectedItemState::toggle_clearance_violations() {
    if (java::fr_eq(this->clearance_violations, nullptr)) {
        (java::fr_assign(this->clearance_violations, new interactive::ClearanceViolations(this->item_list)));
        java::lang::Integer* violation_count = java::lang::Integer::valueOf(java::fr_num(java::lang::Integer::valueOf(this->clearance_violations->list->size())));
        QString curr_message = ((violation_count->toString() + QString::fromUtf8("\x20", 1)) + this->resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73\x5f\x66\x6f\x75\x6e\x64", 26)));
        this->hdlg->screen_messages->set_status_message(curr_message);
    } else {
        (java::fr_assign(this->clearance_violations, nullptr));
        this->hdlg->screen_messages->set_status_message(QString());
    }
    this->hdlg->repaint();
}

interactive::InteractiveState* SelectedItemState::filter() {
    (java::fr_assign(this->item_list, this->hdlg->settings->item_selection_filter->filter(this->item_list)));
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this);
    if (item_list->isEmpty()) {
        (java::fr_assign(result, this->return_state));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::SelectedItemState* SelectedItemState::info() {
    gui::WindowObjectInfo::display(this->item_list, this->hdlg->get_panel()->board_frame, hdlg->coordinate_transform, QPoint(100, 100));
    return java::narrow<interactive::SelectedItemState*>(this);
}

QString SelectedItemState::get_help_id() {
    return QString::fromUtf8("\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65", 17);
}

void SelectedItemState::draw(java::awt::Graphics* p_graphics) {
    if (java::fr_eq(this->item_list, nullptr)) {
        return;
    }
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        curr_item->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context), java::fr_deref(this->hdlg->graphics_context->get_hilight_color()), java::fr_num(this->hdlg->graphics_context->get_hilight_color_intensity()));
    }
    }
    if ((!java::fr_eq(this->clearance_violations, nullptr))) {
        clearance_violations->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context));
    }
}

java::swing::JPopupMenu* SelectedItemState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_select);
}

void SelectedItemState::set_toolbar() {
    this->hdlg->get_panel()->board_frame->set_select_toolbar();
}

void SelectedItemState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x69\x6e\x5f\x73\x65\x6c\x65\x63\x74\x5f\x69\x74\x65\x6d\x5f\x6d\x6f\x64\x65", 19)));
}
}
