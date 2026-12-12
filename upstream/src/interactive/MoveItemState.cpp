#include "interactive/MoveItemState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "library/BoardLibrary.h"
#include "board/Component.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ClearanceViolation.h"
#include "board/LayerStructure.h"
#include "board/BasicBoard.h"
#include "board/ClearanceViolation.h"
#include "board/ConductionArea.h"
#include "board/Component.h"
#include "board/Components.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/Item.h"
#include "board/Via.h"
#include "library/BoardLibrary.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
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
MoveItemState::MoveItemState(geometry::planar::FloatPoint* p_location, java::util::TreeSet<board::Item*>* p_item_list, java::util::TreeSet<board::Component*>* p_component_list, board::Component* p_first_component, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->observers_activated = false;
    (java::fr_assign(this->component_list, p_component_list));
    (java::fr_assign(this->grid_snap_component, p_first_component));
    (java::fr_assign(this->current_position, p_location->round()));
    (java::fr_assign(this->previous_position, this->current_position));
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::MOVE_ITEMS), p_location);
    }
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->hdlg->get_routing_board());
    (java::fr_assign(this->observers_activated, !this->hdlg->get_routing_board()->observers_active()));
    if (this->observers_activated) {
        this->hdlg->get_routing_board()->start_notify_observers();
    }
    routing_board->generate_snapshot();
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        routing_board->remove_item(java::narrow<board::Item*>(curr_item));
    }
    }
    (java::fr_assign(this->net_items_list, new java::util::LinkedList<interactive::MoveItemState_NetItems*>()));
    (java::fr_assign(this->item_list, new java::util::TreeSet<board::Item*>()));
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        board::Item* copied_item = java::narrow<board::Item*>(curr_item->copy(java::fr_num(0)));
        for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
            this->add_to_net_items_list(java::narrow<board::Item*>(copied_item), java::fr_num(curr_item->get_net_no(java::fr_num(i))));
        }
        this->item_list->add(copied_item);
    }
    }
}

MoveItemState::MoveItemState() {
    this->observers_activated = false;
}

interactive::MoveItemState* MoveItemState::get_instance(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x49\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x53\x74\x61\x74\x65", 38), p_board_handling->get_locale());
    if (p_item_list->isEmpty()) {
        p_board_handling->screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x6d\x6f\x76\x65\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x66\x61\x69\x6c\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6e\x6f\x5f\x69\x74\x65\x6d\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 46)));
        return nullptr;
    }
    java::util::TreeSet<board::Item*>* item_list = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::TreeSet<board::Component*>* component_list = java::narrow<java::util::TreeSet<board::Component*>*>(new java::util::TreeSet<board::Component*>());
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_board_handling->get_routing_board());
    board::Component* grid_snap_component = nullptr;
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::fr_cmp(curr_item->get_component_no(), 0) > 0)) {
            board::Component* curr_component = java::narrow<board::Component*>(routing_board->components->get(curr_item->get_component_no()));
            if (java::fr_eq(curr_component, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4d\x6f\x76\x65\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x53\x74\x61\x74\x65\x2e\x67\x65\x74\x5f\x69\x6e\x73\x74\x61\x6e\x63\x65\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x75\x6d\x62\x65\x72", 61));
                return nullptr;
            }
            if ((java::fr_eq(grid_snap_component, nullptr) && ((java::fr_cmp(p_board_handling->settings->horizontal_component_grid, 0) > 0) || (java::fr_cmp(p_board_handling->settings->horizontal_component_grid, 0) > 0)))) {
                (java::fr_assign(grid_snap_component, curr_component));
            }
            if (!component_list->contains(curr_component)) {
                java::util::Collection<board::Item*>* component_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_component_items(java::fr_num(curr_component->no)));
                for (auto* fr_fe_curr_component_item : java::iterate(component_items)) {
                    board::Item* curr_component_item = java::narrow<board::Item*>(fr_fe_curr_component_item);
{
                    component_list->add(curr_component);
                    item_list->add(curr_component_item);
                }
                }
            }
        } else {
            item_list->add(curr_item);
        }
    }
    }
    java::util::TreeSet<board::Item*>* fixed_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::TreeSet<board::Item*>* obstacle_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::TreeSet<board::Item*>* add_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    bool move_ok = java::fr_num(true);
    for (auto* fr_fe_curr_item : java::iterate(item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (curr_item->is_user_fixed()) {
            p_board_handling->screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x73\x6f\x6d\x65\x5f\x69\x74\x65\x6d\x73\x5f\x63\x61\x6e\x6e\x6f\x74\x5f\x62\x65\x5f\x6d\x6f\x76\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x74\x68\x65\x79\x5f\x61\x72\x65\x5f\x66\x69\x78\x65\x64", 49)));
            (java::fr_assign(move_ok, false));
            obstacle_items->add(curr_item);
            fixed_items->add(curr_item);
        } else         if (curr_item->is_connected()) {
            bool item_movable = java::fr_num(true);
            java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_connected_set(java::fr_num(-1), java::fr_num(true)));
{
                for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
                    board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                    if ((java::narrow<board::ConductionArea*>(curr_contact) != nullptr)) {
                        continue;
                    }
                    if (curr_contact->is_user_fixed()) {
                        (java::fr_assign(item_movable, false));
                        fixed_items->add(curr_contact);
                    } else                     if ((!java::fr_eq(curr_contact->get_component_no(), 0))) {
                        board::Component* curr_component = java::narrow<board::Component*>(routing_board->components->get(curr_contact->get_component_no()));
                        if (!component_list->contains(curr_component)) {
                            (java::fr_assign(item_movable, false));
                        }
                    }
                    if (item_movable) {
                        add_items->add(curr_contact);
                    } else {
                        obstacle_items->add(curr_contact);
                    }
                }
                }
            }
            if (!item_movable) {
                (java::fr_assign(move_ok, false));
            }
        }
    }
    }
    if (!move_ok) {
        if ((java::narrow<interactive::SelectedItemState*>(p_parent_state) != nullptr)) {
            if ((java::fr_cmp(fixed_items->size(), 0) > 0)) {
                java::narrow<interactive::SelectedItemState*>(p_parent_state)->get_item_list()->addAll(fixed_items);
                p_board_handling->screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x70\x6c\x65\x61\x73\x65\x5f\x75\x6e\x66\x69\x78\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x69\x74\x65\x6d\x73\x5f\x62\x65\x66\x6f\x72\x65\x5f\x6d\x6f\x76\x69\x6e\x67", 41)));
            } else {
                java::narrow<interactive::SelectedItemState*>(p_parent_state)->get_item_list()->addAll(obstacle_items);
                p_board_handling->screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x70\x6c\x65\x61\x73\x65\x5f\x75\x6e\x72\x6f\x75\x74\x65\x5f\x6f\x72\x5f\x65\x78\x74\x65\x6e\x64\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x62\x65\x66\x6f\x72\x65\x5f\x6d\x6f\x76\x69\x6e\x67", 48)));
            }
        }
        return nullptr;
    }
    item_list->addAll(add_items);
    return java::narrow<interactive::MoveItemState*>(new interactive::MoveItemState(p_location, item_list, component_list, grid_snap_component, p_parent_state->return_state, p_board_handling, p_logfile));
}

void MoveItemState::add_to_net_items_list(board::Item* p_item, int32_t p_net_no) {
    for (auto* fr_fe_curr_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_items);
{
        if (java::fr_eq(curr_items->net_no, p_net_no)) {
            curr_items->items->add(p_item);
            return;
        }
    }
    }
    java::util::Collection<board::Item*>* new_item_list = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->get_routing_board()->get_connectable_items(p_net_no));
    new_item_list->add(p_item);
    interactive::MoveItemState_NetItems* new_net_items = java::narrow<interactive::MoveItemState_NetItems*>(new interactive::MoveItemState_NetItems(p_net_no, new_item_list));
    this->net_items_list->add(new_net_items);
}

interactive::InteractiveState* MoveItemState::mouse_moved() {
    interactive::InteractiveState::mouse_moved();
    this->move(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()));
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(this->current_position->to_float()));
    }
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* MoveItemState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    this->move(java::narrow<geometry::planar::FloatPoint*>(p_point));
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* MoveItemState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(this->complete());
}

interactive::InteractiveState* MoveItemState::complete() {
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::fr_cmp(curr_item->clearance_violation_count(), 0) > 0)) {
            this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x69\x6e\x73\x65\x72\x74\x69\x6f\x6e\x5f\x66\x61\x69\x6c\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6f\x66\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x73", 37)));
            return java::narrow<interactive::InteractiveState*>(this);
        }
    }
    }
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->hdlg->get_routing_board());
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        routing_board->insert_item(java::narrow<board::Item*>(curr_item));
    }
    }
    for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
        board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
        routing_board->communication->observers->notify_moved(java::narrow<board::Component*>(curr_component));
    }
    }
    for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no));
    }
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6d\x6f\x76\x65\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 14)));
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* MoveItemState::cancel() {
    this->hdlg->get_routing_board()->undo(nullptr);
    for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no));
    }
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CANCEL_SCOPE));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* MoveItemState::mouse_wheel_moved(int32_t p_rotation) {
    if (this->hdlg->settings->zoom_with_wheel) {
        interactive::InteractiveState::mouse_wheel_moved(p_rotation);
    } else {
        this->rotate(java::fr_num(-p_rotation));
    }
    return java::narrow<interactive::InteractiveState*>(this);
}

void MoveItemState::move(geometry::planar::FloatPoint* p_new_position) {
    (java::fr_assign(this->current_position, p_new_position->round()));
    if (!current_position->equals(this->previous_position)) {
        geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(current_position->difference_by(this->previous_position));
        if ((!java::fr_eq(this->grid_snap_component, nullptr))) {
            (java::fr_assign(translate_vector, this->adjust_to_placement_grid(java::narrow<geometry::planar::Vector*>(translate_vector))));
        }
        board::Components* components = java::narrow<board::Components*>(this->hdlg->get_routing_board()->components);
        for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
            board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
            components->move(java::fr_num(curr_component->no), java::narrow<geometry::planar::Vector*>(translate_vector));
        }
        }
        (java::fr_assign(this->clearance_violations, new java::util::LinkedList<board::ClearanceViolation*>()));
        for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
            board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
            curr_item->translate_by(java::narrow<geometry::planar::Vector*>(translate_vector));
            this->clearance_violations->addAll(curr_item->clearance_violations());
        }
        }
        (java::fr_assign(this->previous_position, this->current_position));
        for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
            interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
            this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no), curr_net_items->items);
        }
        }
        this->hdlg->repaint();
    }
}

geometry::planar::Vector* MoveItemState::adjust_to_placement_grid(geometry::planar::Vector* p_vector) {
    geometry::planar::Point* new_component_location = java::narrow<geometry::planar::Point*>(this->grid_snap_component->get_location()->translate_by(p_vector));
    geometry::planar::IntPoint* rounded_component_location = java::narrow<geometry::planar::IntPoint*>(new_component_location->to_float()->round_to_grid(java::fr_num(this->hdlg->settings->horizontal_component_grid), java::fr_num(this->hdlg->settings->vertical_component_grid)));
    geometry::planar::Vector* adjustment = java::narrow<geometry::planar::Vector*>(rounded_component_location->difference_by(new_component_location));
    geometry::planar::Vector* result = java::narrow<geometry::planar::Vector*>(p_vector->add(adjustment));
    (java::fr_assign(this->current_position, this->previous_position->translate_by(result)->to_float()->round()));
    return java::narrow<geometry::planar::Vector*>(p_vector->add(adjustment));
}

void MoveItemState::turn_90_degree(int32_t p_factor) {
    if (java::fr_eq(p_factor, 0)) {
        return;
    }
    board::Components* components = java::narrow<board::Components*>(this->hdlg->get_routing_board()->components);
    for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
        board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
        components->turn_90_degree(java::fr_num(curr_component->no), java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(this->current_position));
    }
    }
    (java::fr_assign(this->clearance_violations, new java::util::LinkedList<board::ClearanceViolation*>()));
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        curr_item->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(this->current_position));
        this->clearance_violations->addAll(curr_item->clearance_violations());
    }
    }
    for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no), curr_net_items->items);
    }
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::TURN_90_DEGREE), p_factor);
    }
    this->hdlg->repaint();
}

void MoveItemState::rotate(double p_angle_in_degree) {
    if (java::fr_eq(p_angle_in_degree, 0)) {
        return;
    }
    board::Components* components = java::narrow<board::Components*>(this->hdlg->get_routing_board()->components);
    for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
        board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
        components->rotate(java::fr_num(curr_component->no), java::fr_num(p_angle_in_degree), java::narrow<geometry::planar::IntPoint*>(this->current_position));
    }
    }
    (java::fr_assign(this->clearance_violations, new java::util::LinkedList<board::ClearanceViolation*>()));
    geometry::planar::FloatPoint* float_position = java::narrow<geometry::planar::FloatPoint*>(this->current_position->to_float());
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        curr_item->rotate_approx(java::fr_num(p_angle_in_degree), java::narrow<geometry::planar::FloatPoint*>(float_position));
        this->clearance_violations->addAll(curr_item->clearance_violations());
    }
    }
    for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no), curr_net_items->items);
    }
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ROTATE), static_cast<int32_t>(p_angle_in_degree));
    }
    this->hdlg->repaint();
}

void MoveItemState::turn_45_degree(int32_t p_factor) {
    if (java::fr_eq(java::fr_mod(p_factor, 2), 0)) {
        this->turn_90_degree(java::fr_num((p_factor / 2)));
    } else {
        this->rotate(java::fr_num((p_factor * 45)));
    }
}

void MoveItemState::change_placement_side() {
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
    library::BoardLibrary* board_library = java::narrow<library::BoardLibrary*>(this->hdlg->get_routing_board()->library);
    bool placement_side_changable = java::fr_num(true);
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            if (java::fr_eq(board_library->get_mirrored_via_padstack(java::narrow<library::Padstack*>(java::narrow<board::Via*>(curr_item)->get_padstack())), nullptr)) {
                (java::fr_assign(placement_side_changable, false));
                break;
            }
        } else         if (java::fr_eq(curr_item->first_layer(), curr_item->last_layer())) {
            int32_t new_layer_no = java::fr_num(((this->hdlg->get_layer_count() - curr_item->first_layer()) - 1));
            if (!layer_structure->arr[new_layer_no]->is_signal) {
                (java::fr_assign(placement_side_changable, false));
                break;
            }
        }
    }
    }
    if (!placement_side_changable) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x63\x61\x6e\x6e\x6f\x74\x5f\x63\x68\x61\x6e\x67\x65\x5f\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74\x5f\x73\x69\x64\x65", 28)));
        return;
    }
    board::Components* components = java::narrow<board::Components*>(this->hdlg->get_routing_board()->components);
    for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
        board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
        components->change_side(java::fr_num(curr_component->no), java::narrow<geometry::planar::IntPoint*>(this->current_position));
    }
    }
    (java::fr_assign(this->clearance_violations, new java::util::LinkedList<board::ClearanceViolation*>()));
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        curr_item->change_placement_side(java::narrow<geometry::planar::IntPoint*>(this->current_position));
        this->clearance_violations->addAll(curr_item->clearance_violations());
    }
    }
    for (auto* fr_fe_curr_net_items : java::iterate(this->net_items_list)) {
        interactive::MoveItemState_NetItems* curr_net_items = java::narrow<interactive::MoveItemState_NetItems*>(fr_fe_curr_net_items);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_items->net_no), curr_net_items->items);
    }
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CHANGE_PLACEMENT_SIDE));
    }
    this->hdlg->repaint();
}

void MoveItemState::reset_rotation() {
    board::Component* component_to_reset = nullptr;
    for (auto* fr_fe_curr_component : java::iterate(this->component_list)) {
        board::Component* curr_component = java::narrow<board::Component*>(fr_fe_curr_component);
{
        if (java::fr_eq(component_to_reset, nullptr)) {
            (java::fr_assign(component_to_reset, curr_component));
        } else         if ((!java::fr_eq(component_to_reset->get_rotation_in_degree(), curr_component->get_rotation_in_degree()))) {
            this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x5f\x74\x6f\x5f\x72\x65\x73\x65\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x77\x69\x74\x68\x5f\x64\x69\x66\x66\x65\x72\x65\x6e\x74\x5f\x72\x6f\x74\x61\x74\x69\x6f\x6e\x73", 51)));
            return;
        }
    }
    }
    if (java::fr_eq(component_to_reset, nullptr)) {
        return;
    }
    double rotation = java::fr_num(component_to_reset->get_rotation_in_degree());
    if ((!this->hdlg->get_routing_board()->components->get_flip_style_rotate_first() || component_to_reset->placed_on_front())) {
        (java::fr_assign(rotation, (360 - rotation)));
    }
    this->rotate(java::fr_num(rotation));
}

interactive::InteractiveState* MoveItemState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* curr_return_state = java::narrow<interactive::InteractiveState*>(this);
    if (java::fr_eq(p_key_char, '+')) {
        this->turn_90_degree(java::fr_num(1));
    } else     if (java::fr_eq(p_key_char, '*')) {
        this->turn_90_degree(java::fr_num(2));
    } else     if (java::fr_eq(p_key_char, '-')) {
        this->turn_90_degree(java::fr_num(3));
    } else     if (java::fr_eq(p_key_char, '/')) {
        this->change_placement_side();
    } else     if (java::fr_eq(p_key_char, 'r')) {
        this->hdlg->settings->set_zoom_with_wheel(java::fr_num(false));
    } else     if (java::fr_eq(p_key_char, 'z')) {
        this->hdlg->settings->set_zoom_with_wheel(java::fr_num(true));
    } else {
        (java::fr_assign(curr_return_state, interactive::InteractiveState::key_typed(p_key_char)));
    }
    return java::narrow<interactive::InteractiveState*>(curr_return_state);
}

java::swing::JPopupMenu* MoveItemState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_move);
}

QString MoveItemState::get_help_id() {
    return QString::fromUtf8("\x4d\x6f\x76\x65\x49\x74\x65\x6d\x53\x74\x61\x74\x65", 13);
}

void MoveItemState::draw(java::awt::Graphics* p_graphics) {
    if (java::fr_eq(this->item_list, nullptr)) {
        return;
    }
    for (auto* fr_fe_curr_item : java::iterate(this->item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        curr_item->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context));
    }
    }
    if ((!java::fr_eq(this->clearance_violations, nullptr))) {
        java::awt::Color draw_color = this->hdlg->graphics_context->get_violations_color();
        for (auto* fr_fe_curr_violation : java::iterate(this->clearance_violations)) {
            board::ClearanceViolation* curr_violation = java::narrow<board::ClearanceViolation*>(fr_fe_curr_violation);
{
            this->hdlg->graphics_context->fill_area(curr_violation->shape, java::narrow<java::awt::Graphics*>(p_graphics), java::fr_deref(draw_color), java::fr_num(1));
        }
        }
    }
}

MoveItemState_NetItems::MoveItemState_NetItems(int32_t p_net_no, java::util::Collection<board::Item*>* p_items) {
    (java::fr_assign(this->net_no, p_net_no));
    (java::fr_assign(this->items, p_items));
}
}
