#include "interactive/BoardHandling.h"
#include "interactive/fr_package.h"
#include "jcompat/java_awt.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/PolylineShape.h"
#include "rules/BoardRules.h"
#include "board/LayerStructure.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "board/PolylineTrace.h"
#include "board/FixedState.h"
#include "board/ItemSelectionFilter.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/CoordinateTransform.h"
#include "board/Unit.h"
#include "board/TestLevel.h"
#include "designformats/specctra/DsnFile.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/BoardObserverAdaptor.h"
#include "board/ItemIdNoGenerator.h"
#include "board/FixedState.h"
#include "board/PolylineTrace.h"
#include "board/Communication.h"
#include "board/AngleRestriction.h"
#include "board/CoordinateTransform.h"
#include "board/Unit.h"
#include "board/Pin.h"
#include "board/BoardObservers.h"
#include "board/Layer.h"
#include "board/RoutingBoard.h"
#include "board/LayerStructure.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/BoardRules.h"
#include "designformats/specctra/SessionToEagle.h"
#include "designformats/specctra/DsnFile.h"
#include "designformats/specctra/SessionFile.h"
#include "datastructures/IdNoGenerator.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineShape.h"
#include "gui/ComboBoxLayer.h"
#include "gui/BoardPanel.h"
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
BoardHandling::BoardHandling(gui::BoardPanel* p_panel, java::util::Locale p_locale) {
    this->graphics_context = nullptr;
    this->coordinate_transform = nullptr;
    this->settings = nullptr;
    this->interactive_state = nullptr;
    this->interactive_action_thread = nullptr;
    this->ratsnest = nullptr;
    this->clearance_violations = nullptr;
    this->board = nullptr;
    this->board_is_read_only = false;
    this->current_mouse_position = nullptr;
    this->paint_immediately = false;
    (java::fr_assign(this->locale, p_locale));
    (java::fr_assign(this->panel, p_panel));
    (java::fr_assign(this->screen_messages, p_panel->screen_messages));
    (java::fr_assign(this->logfile, new interactive::Logfile()));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::SelectMenuState::get_instance(java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x42\x6f\x61\x72\x64\x48\x61\x6e\x64\x6c\x69\x6e\x67", 35), p_locale)));
}

BoardHandling::BoardHandling() {
    this->graphics_context = nullptr;
    this->coordinate_transform = nullptr;
    this->settings = nullptr;
    this->interactive_state = nullptr;
    this->interactive_action_thread = nullptr;
    this->ratsnest = nullptr;
    this->clearance_violations = nullptr;
    this->board = nullptr;
    this->board_is_read_only = false;
    this->current_mouse_position = nullptr;
    this->paint_immediately = false;
}

void BoardHandling::set_board_read_only(bool p_value) {
    (java::fr_assign(this->board_is_read_only, p_value));
    this->settings->set_read_only(java::lang::Boolean::valueOf(java::fr_num(p_value)));
}

bool BoardHandling::is_board_read_only() {
    return java::fr_num(this->board_is_read_only);
}

java::util::Locale BoardHandling::get_locale() {
    return this->locale;
}

int32_t BoardHandling::get_layer_count() {
    if (java::fr_eq(this->board, nullptr)) {
        return java::fr_num(0);
    }
    return java::fr_num(board->get_layer_count());
}

board::RoutingBoard* BoardHandling::get_routing_board() {
    return java::narrow<board::RoutingBoard*>(this->board);
}

geometry::planar::FloatPoint* BoardHandling::get_current_mouse_position() {
    return java::narrow<geometry::planar::FloatPoint*>(this->current_mouse_position);
}

void BoardHandling::set_current_mouse_position(geometry::planar::FloatPoint* p_point) {
    (java::fr_assign(this->current_mouse_position, p_point));
}

void BoardHandling::set_ignore_conduction(bool p_value) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    board->change_conduction_is_obstacle(java::fr_num(!p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_IGNORE_CONDUCTION), p_value);
}

void BoardHandling::set_pin_edge_to_turn_dist(double p_value) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    double edge_to_turn_dist = java::fr_num(this->coordinate_transform->user_to_board(p_value));
    if ((!java::fr_eq(edge_to_turn_dist, this->board->rules->get_pin_edge_to_turn_dist()))) {
        java::util::Collection<board::Pin*>* pin_list = java::narrow<java::util::Collection<board::Pin*>*>(board->get_pins());
        for (auto* fr_fe_curr_pin : java::iterate(pin_list)) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
            if (curr_pin->has_trace_exit_restrictions()) {
                java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(curr_pin->get_normal_contacts());
                for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
                    board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                    if (((java::narrow<board::PolylineTrace*>(curr_contact) != nullptr) && java::fr_eq(curr_contact->get_fixed_state(), board::FixedState::SHOVE_FIXED))) {
                        if (java::fr_eq(java::narrow<board::PolylineTrace*>(curr_contact)->corner_count(), 2)) {
                            curr_contact->set_fixed_state(java::narrow<board::FixedState*>(board::FixedState::UNFIXED));
                        }
                    }
                }
                }
            }
        }
        }
    }
    this->board->rules->set_pin_edge_to_turn_dist(java::fr_num(edge_to_turn_dist));
}

void BoardHandling::set_layer_visibility(int32_t p_layer, double p_value) {
    if (((java::fr_cmp(p_layer, 0) >= 0) && (java::fr_cmp(p_layer, graphics_context->layer_count()) < 0))) {
        graphics_context->set_layer_visibility(java::fr_num(p_layer), java::fr_num(p_value));
        if ((java::fr_eq(p_value, 0) && java::fr_eq(settings->layer, p_layer))) {
            double best_visibility = java::fr_num(0);
            int32_t best_visible_layer = java::fr_num(0);
            for (int32_t i = 0; (java::fr_cmp(i, graphics_context->layer_count()) < 0); ++i) {
                if ((java::fr_cmp(graphics_context->get_layer_visibility(java::fr_num(i)), best_visibility) > 0)) {
                    (java::fr_assign(best_visibility, graphics_context->get_layer_visibility(java::fr_num(i))));
                    (java::fr_assign(best_visible_layer, i));
                }
            }
            (java::fr_assign(settings->layer, best_visible_layer));
        }
    }
}

int32_t BoardHandling::get_trace_halfwidth(int32_t p_net_no, int32_t p_layer) {
    int32_t result;
    if (settings->manual_rule_selection) {
        (java::fr_assign(result, settings->manual_trace_half_width_arr[p_layer]));
    } else {
        (java::fr_assign(result, this->board->rules->get_trace_half_width(java::fr_num(p_net_no), java::fr_num(p_layer))));
    }
    return java::fr_num(result);
}

bool BoardHandling::is_active_routing_layer(int32_t p_net_no, int32_t p_layer) {
    if (settings->manual_rule_selection) {
        return java::fr_num(true);
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(this->board->rules->nets->get(p_net_no));
    if (java::fr_eq(curr_net, nullptr)) {
        return java::fr_num(true);
    }
    rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(curr_net->get_class());
    if (java::fr_eq(curr_net_class, nullptr)) {
        return java::fr_num(true);
    }
    return java::fr_num(curr_net_class->is_active_routing_layer(java::fr_num(p_layer)));
}

int32_t BoardHandling::get_trace_clearance_class(int32_t p_net_no) {
    int32_t result;
    if (settings->manual_rule_selection) {
        (java::fr_assign(result, settings->manual_trace_clearance_class));
    } else {
        (java::fr_assign(result, this->board->rules->nets->get(p_net_no)->get_class()->get_trace_clearance_class()));
    }
    return java::fr_num(result);
}

rules::ViaRule* BoardHandling::get_via_rule(int32_t p_net_no) {
    rules::ViaRule* result = nullptr;
    if (settings->manual_rule_selection) {
        (java::fr_assign(result, this->board->rules->via_rules->get(this->settings->manual_via_rule_index)));
    }
    if (java::fr_eq(result, nullptr)) {
        (java::fr_assign(result, this->board->rules->nets->get(p_net_no)->get_class()->get_via_rule()));
    }
    return java::narrow<rules::ViaRule*>(result);
}

void BoardHandling::set_default_trace_halfwidth(int32_t p_layer, int32_t p_value) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    if (((java::fr_cmp(p_layer, 0) >= 0) && (java::fr_cmp(p_layer, board->get_layer_count()) <= 0))) {
        this->board->rules->set_default_trace_half_width(java::fr_num(p_layer), java::fr_num(p_value));
        logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_TRACE_HALF_WIDTH), p_layer);
        logfile->add_int(java::fr_num(p_value));
    }
}

void BoardHandling::set_clearance_compensation(bool p_value) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    this->board->search_tree_manager->set_clearance_compensation_used(java::fr_num(p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_CLEARANCE_COMPENSATION), p_value);
}

void BoardHandling::set_current_snap_angle(board::AngleRestriction* p_snap_angle) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    this->board->rules->set_trace_angle_restriction(java::narrow<board::AngleRestriction*>(p_snap_angle));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_SNAP_ANGLE), p_snap_angle->get_no());
}

void BoardHandling::set_current_layer(int32_t p_layer) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    int32_t layer = java::fr_num(java::lang::Math::max(p_layer, 0));
    (java::fr_assign(layer, java::lang::Math::min(layer, (board->get_layer_count() - 1))));
    this->set_layer(java::fr_num(layer));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_LAYER), p_layer);
}

void BoardHandling::set_layer(int32_t p_layer_no) {
    board::Layer* curr_layer = java::narrow<board::Layer*>(this->board->layer_structure->arr[p_layer_no]);
    screen_messages->set_layer(curr_layer->name);
    (java::fr_assign(settings->layer, p_layer_no));
    int32_t signal_layer_no = java::fr_num(this->board->layer_structure->get_signal_layer_no(java::narrow<board::Layer*>(curr_layer)));
    if (!this->board_is_read_only) {
        this->panel->set_selected_signal_layer(java::fr_num(signal_layer_no));
    }
    if (java::fr_eq(graphics_context->get_layer_visibility(java::fr_num(p_layer_no)), 0)) {
        graphics_context->set_layer_visibility(java::fr_num(p_layer_no), java::fr_num(1));
        this->panel->board_frame->refresh_windows();
    }
    graphics_context->set_fully_visible_layer(java::fr_num(p_layer_no));
    this->repaint();
}

void BoardHandling::display_layer_messsage() {
    screen_messages->clear_add_field();
    board::Layer* curr_layer = java::narrow<board::Layer*>(this->board->layer_structure->arr[this->settings->layer]);
    screen_messages->set_layer(curr_layer->name);
}

void BoardHandling::initialize_manual_trace_half_widths() {
    for (int32_t i = 0; (java::fr_cmp(i, this->settings->manual_trace_half_width_arr.length) < 0); ++i) {
        (java::fr_assign(settings->manual_trace_half_width_arr[i], this->board->rules->get_default_net_class()->get_trace_half_width(java::fr_num(i))));
    }
}

void BoardHandling::set_manual_trace_half_width(int32_t p_layer_no, int32_t p_value) {
    if (java::fr_eq(p_layer_no, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
        for (int32_t i = 0; (java::fr_cmp(i, this->settings->manual_trace_half_width_arr.length) < 0); ++i) {
            this->settings->set_manual_trace_half_width(java::fr_num(i), java::fr_num(p_value));
        }
    } else     if (java::fr_eq(p_layer_no, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
        for (int32_t i = 1; (java::fr_cmp(i, (this->settings->manual_trace_half_width_arr.length - 1)) < 0); ++i) {
            this->settings->set_manual_trace_half_width(java::fr_num(i), java::fr_num(p_value));
        }
    } else {
        this->settings->set_manual_trace_half_width(java::fr_num(p_layer_no), java::fr_num(p_value));
    }
}

void BoardHandling::set_selectable(board::ItemSelectionFilter_SelectableChoices* p_item_type, bool p_value) {
    settings->set_selectable(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(p_item_type), java::fr_num(p_value));
    if ((!p_value && (java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        this->set_interactive_state(java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->filter()));
    }
}

void BoardHandling::toggle_ratsnest() {
    if (this->gui_blocked_by_routing())
        return;
    if ((java::fr_eq(this->ratsnest, nullptr) || ratsnest->is_hidden())) {
        this->create_ratsnest();
    } else {
        (java::fr_assign(this->ratsnest, nullptr));
    }
    this->repaint();
}

void BoardHandling::toggle_clearance_violations() {
    if (this->gui_blocked_by_routing())
        return;
    if (java::fr_eq(this->clearance_violations, nullptr)) {
        (java::fr_assign(this->clearance_violations, new interactive::ClearanceViolations(this->board->get_items())));
        java::lang::Integer* violation_count = java::lang::Integer::valueOf(java::fr_num(java::lang::Integer::valueOf(((this->clearance_violations->list->size() + 1) / 2))));
        QString curr_message = ((violation_count->toString() + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73\x5f\x66\x6f\x75\x6e\x64", 26)));
        screen_messages->set_status_message(curr_message);
    } else {
        (java::fr_assign(this->clearance_violations, nullptr));
        screen_messages->set_status_message(QString());
    }
    this->repaint();
}

void BoardHandling::create_ratsnest() {
    delete this->ratsnest;
    (java::fr_assign(this->ratsnest, new interactive::RatsNest(this->board, this->locale)));
    java::lang::Integer* incomplete_count = java::lang::Integer::valueOf(java::fr_num(ratsnest->incomplete_count()));
    java::lang::Integer* length_violation_count = java::lang::Integer::valueOf(java::fr_num(ratsnest->length_violation_count()));
    QString curr_message;
    if (java::fr_eq(length_violation_count, 0)) {
        (java::fr_assign(curr_message, ((incomplete_count->toString() + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x5f\x74\x6f\x5f\x72\x6f\x75\x74\x65", 31)))));
    } else {
        (java::fr_assign(curr_message, ((((((incomplete_count->toString() + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73", 11))) + QString::fromUtf8("\x20", 1)) + length_violation_count->toString()) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6c\x65\x6e\x67\x74\x68\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 17)))));
    }
    screen_messages->set_status_message(curr_message);
}

void BoardHandling::update_ratsnest(int32_t p_net_no) {
    if (((!java::fr_eq(this->ratsnest, nullptr)) && (java::fr_cmp(p_net_no, 0) > 0))) {
        ratsnest->recalculate(java::fr_num(p_net_no), java::narrow<board::BasicBoard*>(this->board));
        ratsnest->show();
    }
}

void BoardHandling::update_ratsnest(int32_t p_net_no, java::util::Collection<board::Item*>* p_item_list) {
    if (((!java::fr_eq(this->ratsnest, nullptr)) && (java::fr_cmp(p_net_no, 0) > 0))) {
        ratsnest->recalculate(java::fr_num(p_net_no), p_item_list, java::narrow<board::BasicBoard*>(this->board));
        ratsnest->show();
    }
}

void BoardHandling::update_ratsnest() {
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        delete this->ratsnest;
        (java::fr_assign(this->ratsnest, new interactive::RatsNest(this->board, this->locale)));
    }
}

void BoardHandling::hide_ratsnest() {
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        ratsnest->hide();
    }
}

void BoardHandling::show_ratsnest() {
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        ratsnest->show();
    }
}

void BoardHandling::remove_ratsnest() {
    delete this->ratsnest;
    (java::fr_assign(this->ratsnest, nullptr));
}

interactive::RatsNest* BoardHandling::get_ratsnest() {
    if (java::fr_eq(this->ratsnest, nullptr)) {
        (java::fr_assign(this->ratsnest, new interactive::RatsNest(this->board, this->locale)));
    }
    return java::narrow<interactive::RatsNest*>(this->ratsnest);
}

void BoardHandling::recalculate_length_violations() {
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        if (this->ratsnest->recalculate_length_violations()) {
            if (!this->ratsnest->is_hidden()) {
                this->repaint();
            }
        }
    }
}

void BoardHandling::set_incompletes_filter(int32_t p_net_no, bool p_value) {
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        ratsnest->set_filter(java::fr_num(p_net_no), java::fr_num(p_value));
    }
}

void BoardHandling::create_board(geometry::planar::IntBox* p_bounding_box, board::LayerStructure* p_layer_structure, java::Array<geometry::planar::PolylineShape*> p_outline_shapes, QString p_outline_clearance_class_name, rules::BoardRules* p_rules, board::Communication* p_board_communication, board::TestLevel* p_test_level) {
    if ((!java::fr_eq(this->board, nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x20\x42\x6f\x61\x72\x64\x48\x61\x6e\x64\x6c\x69\x6e\x67\x2e\x63\x72\x65\x61\x74\x65\x5f\x62\x6f\x61\x72\x64\x3a\x20\x62\x6f\x61\x72\x64\x20\x61\x6c\x72\x65\x61\x64\x79\x20\x63\x72\x65\x61\x74\x65\x64", 50));
    }
    int32_t outline_cl_class_no = java::fr_num(0);
    if ((!java::fr_eq(p_rules, nullptr))) {
        if (((!java::fr_eq(p_outline_clearance_class_name, nullptr)) && (!java::fr_eq(p_rules->clearance_matrix, nullptr)))) {
            (java::fr_assign(outline_cl_class_no, p_rules->clearance_matrix->get_no(p_outline_clearance_class_name)));
            (java::fr_assign(outline_cl_class_no, java::lang::Math::max(outline_cl_class_no, 0)));
        } else {
            (java::fr_assign(outline_cl_class_no, p_rules->get_default_net_class()->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA))));
        }
    }
    (java::fr_assign(this->board, new board::RoutingBoard(p_bounding_box, p_layer_structure, p_outline_shapes, outline_cl_class_no, p_rules, p_board_communication, p_test_level)));
    double unit_factor = java::fr_num(p_board_communication->coordinate_transform->board_to_dsn(1));
    (java::fr_assign(this->coordinate_transform, new board::CoordinateTransform(1, p_board_communication->unit, unit_factor, p_board_communication->unit)));
    (java::fr_assign(this->settings, new interactive::Settings(this->board, this->logfile)));
    java::awt::Dimension panel_size = panel->getPreferredSize();
    (java::fr_assign(this->graphics_context, new boardgraphics::GraphicsContext(p_bounding_box, panel_size, p_layer_structure, this->locale)));
}

void BoardHandling::change_user_unit_factor(double p_new_factor) {
    if (this->gui_blocked_by_routing())
        return;
    board::CoordinateTransform* old_transform = java::narrow<board::CoordinateTransform*>(this->coordinate_transform);
    (java::fr_assign(this->coordinate_transform, new board::CoordinateTransform(p_new_factor, old_transform->user_unit, old_transform->board_unit_factor, old_transform->board_unit)));
}

void BoardHandling::change_user_unit(board::Unit* p_unit) {
    if (this->gui_blocked_by_routing())
        return;
    board::CoordinateTransform* old_transform = java::narrow<board::CoordinateTransform*>(this->coordinate_transform);
    (java::fr_assign(this->coordinate_transform, new board::CoordinateTransform(old_transform->user_unit_factor, p_unit, old_transform->board_unit_factor, old_transform->board_unit)));
}

void BoardHandling::start_logfile(java::io::File* p_filename) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    logfile->start_write(java::narrow<java::io::File*>(p_filename));
}

void BoardHandling::begin_exclusive_board() {
    this->paint_mutex.lock();
    this->paint_owner.store(std::this_thread::get_id(), std::memory_order_release);
}

void BoardHandling::end_exclusive_board() {
    this->paint_owner.store(std::thread::id{}, std::memory_order_release);
    this->paint_mutex.unlock();
}

bool BoardHandling::exclusive_board_here() const {
    return this->paint_owner.load(std::memory_order_acquire) == std::this_thread::get_id();
}

bool BoardHandling::gui_blocked_by_routing() const {
    return this->routing_active.load(std::memory_order_acquire) && !this->exclusive_board_here();
}

bool BoardHandling::try_begin_paint() {
    return this->paint_mutex.try_lock();
}

void BoardHandling::end_paint() {
    this->paint_mutex.unlock();
}

void BoardHandling::publish_routing_snapshot()
{
    if (this->panel == nullptr)
        return;
    const int w = this->panel->shown_w.load(std::memory_order_acquire);
    const int h = this->panel->shown_h.load(std::memory_order_acquire);
    if (w < 1 || h < 1)
        return;
    QImage img(w, h, QImage::Format_ARGB32_Premultiplied);
    img.fill(QColor::fromRgba(this->panel->shown_bg.load(std::memory_order_acquire)));
    QPainter qp(&img);
    java::awt::Graphics2D g2;
    g2.p = &qp;
    {
        std::lock_guard<std::recursive_mutex> view(this->view_mutex);
        this->draw(&g2);
    }
    std::lock_guard<std::mutex> lock(this->snapshot_mutex);
    this->routing_snapshot = std::move(img);
}

void BoardHandling::repaint() {
    if (this->routing_active.load(std::memory_order_acquire) && this->exclusive_board_here()) {
        this->publish_routing_snapshot();
        if (this->panel != nullptr)
            this->panel->repaint();
        return;
    }
    if (this->paint_immediately) {
        java::awt::Rectangle* MAX_RECTAMGLE = java::narrow<java::awt::Rectangle*>(new java::awt::Rectangle(0, 0, java::lang::Integer::MAX_VALUE, java::lang::Integer::MAX_VALUE));
        panel->paintImmediately(MAX_RECTAMGLE);
    } else {
        panel->repaint();
    }
}

void BoardHandling::repaint(java::awt::Rectangle* p_rect) {
    if (this->paint_immediately) {
        panel->paintImmediately(p_rect);
    } else {
        panel->repaint(p_rect);
    }
}

gui::BoardPanel* BoardHandling::get_panel() {
    return java::narrow<gui::BoardPanel*>(this->panel);
}

java::swing::JPopupMenu* BoardHandling::get_current_popup_menu() {
    java::swing::JPopupMenu* result = nullptr;
    if ((!java::fr_eq(this->interactive_state, nullptr))) {
        (java::fr_assign(result, interactive_state->get_popup_menu()));
    } else {
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<java::swing::JPopupMenu*>(result);
}

void BoardHandling::draw(java::awt::Graphics* p_graphics) {
    if (java::fr_eq(this->board, nullptr)) {
        return;
    }
    board->draw(p_graphics, this->graphics_context);
    if ((!java::fr_eq(this->ratsnest, nullptr))) {
        ratsnest->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(this->graphics_context));
    }
    if ((!java::fr_eq(this->clearance_violations, nullptr))) {
        clearance_violations->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(this->graphics_context));
    }
    if ((!java::fr_eq(this->interactive_state, nullptr))) {
        interactive_state->draw(java::narrow<java::awt::Graphics*>(p_graphics));
    }
    if ((!java::fr_eq(this->interactive_action_thread, nullptr))) {
        interactive_action_thread->draw(java::narrow<java::awt::Graphics*>(p_graphics));
    }
}

void BoardHandling::generate_snapshot() {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    board->generate_snapshot();
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::GENERATE_SNAPSHOT));
}

void BoardHandling::undo() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    if (board->undo(changed_nets)) {
        for (auto* fr_fe_changed_net : java::iterate(changed_nets)) {
            java::lang::Integer* changed_net = java::narrow<java::lang::Integer*>(fr_fe_changed_net);
{
            this->update_ratsnest(java::fr_num(changed_net));
        }
        }
        if ((java::fr_cmp(changed_nets->size(), 0) > 0)) {
            this->settings->autoroute_settings->set_pass_no(java::fr_num(1));
        }
        screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x75\x6e\x64\x6f", 4)));
    } else {
        screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x6d\x6f\x72\x65\x5f\x75\x6e\x64\x6f\x5f\x70\x6f\x73\x73\x69\x62\x6c\x65", 21)));
    }
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::UNDO));
    this->repaint();
}

void BoardHandling::redo() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    if (board->redo(changed_nets)) {
        for (auto* fr_fe_changed_net : java::iterate(changed_nets)) {
            java::lang::Integer* changed_net = java::narrow<java::lang::Integer*>(fr_fe_changed_net);
{
            this->update_ratsnest(java::fr_num(changed_net));
        }
        }
        screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x72\x65\x64\x6f", 4)));
    } else {
        screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x6d\x6f\x72\x65\x5f\x72\x65\x64\x6f\x5f\x70\x6f\x73\x73\x69\x62\x6c\x65", 21)));
    }
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::REDO));
    this->repaint();
}

void BoardHandling::left_button_clicked(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only) {
        if ((!java::fr_eq(this->interactive_action_thread, nullptr))) {
            this->interactive_action_thread->request_stop();
        }
        return;
    }
    if (this->gui_blocked_by_routing())
        return;
    if (((!java::fr_eq(this->interactive_state, nullptr)) && (!java::fr_eq(this->graphics_context, nullptr)))) {
        geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
        interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->left_button_clicked(java::narrow<geometry::planar::FloatPoint*>(location)));
        if (((!java::fr_eq(return_state, this->interactive_state)) && (!java::fr_eq(return_state, nullptr)))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
            this->repaint();
        }
    }
}

void BoardHandling::mouse_moved(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    if (((!java::fr_eq(this->interactive_state, nullptr)) && (!java::fr_eq(this->graphics_context, nullptr)))) {
        (java::fr_assign(this->current_mouse_position, this->graphics_context->coordinate_transform->screen_to_board(p_point)));
        interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->mouse_moved());
        if ((!java::fr_eq(return_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
            this->repaint();
        }
    }
}

void BoardHandling::mouse_pressed(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->routing_active.load(std::memory_order_acquire))
        return;
    if (((!java::fr_eq(this->interactive_state, nullptr)) && (!java::fr_eq(this->graphics_context, nullptr)))) {
        (java::fr_assign(this->current_mouse_position, this->graphics_context->coordinate_transform->screen_to_board(p_point)));
        this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive_state->mouse_pressed(java::narrow<geometry::planar::FloatPoint*>(this->current_mouse_position))));
    }
}

void BoardHandling::mouse_dragged(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->routing_active.load(std::memory_order_acquire))
        return;
    if (((!java::fr_eq(this->interactive_state, nullptr)) && (!java::fr_eq(this->graphics_context, nullptr)))) {
        (java::fr_assign(this->current_mouse_position, this->graphics_context->coordinate_transform->screen_to_board(p_point)));
        interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->mouse_dragged(java::narrow<geometry::planar::FloatPoint*>(this->current_mouse_position)));
        if ((!java::fr_eq(return_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
            this->repaint();
        }
    }
}

void BoardHandling::button_released() {
    if (this->board_is_read_only || this->routing_active.load(std::memory_order_acquire))
        return;
    if ((!java::fr_eq(this->interactive_state, nullptr))) {
        interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->button_released());
        if ((!java::fr_eq(return_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
            this->repaint();
        }
    }
}

void BoardHandling::mouse_wheel_moved(int32_t p_rotation) {
    if ((!java::fr_eq(this->interactive_state, nullptr))) {
        interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->mouse_wheel_moved(java::fr_num(p_rotation)));
        if ((!java::fr_eq(return_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
            this->repaint();
        }
    }
}

void BoardHandling::key_typed_action(int32_t p_key_char) {
    if (this->gui_blocked_by_routing()) {
        if (p_key_char == 'a' && this->panel != nullptr && this->panel->board_frame != nullptr)
            this->panel->board_frame->zoom_all();
        return;
    }
    if ((this->board_is_read_only || java::fr_eq(this->interactive_state, nullptr))) {
        return;
    }
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(interactive_state->key_typed(java::fr_num(p_key_char)));
    if (((!java::fr_eq(return_state, nullptr)) && (!java::fr_eq(return_state, this->interactive_state)))) {
        this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
        this->panel->board_frame->highlight_selected_button();
        this->repaint();
    }
}

void BoardHandling::return_from_state() {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive_state->complete());
{
        if ((!java::fr_eq(new_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
            this->repaint();
        }
    }
}

void BoardHandling::cancel_state() {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive_state->cancel());
{
        if ((!java::fr_eq(new_state, this->interactive_state))) {
            this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
            this->repaint();
        }
    }
}

bool BoardHandling::change_layer_action(int32_t p_new_layer) {
    bool result = java::fr_num(true);
    if (((!java::fr_eq(this->interactive_state, nullptr)) && !this->board_is_read_only && !this->gui_blocked_by_routing())) {
        (java::fr_assign(result, interactive_state->change_layer_action(java::fr_num(p_new_layer))));
    }
    return java::fr_num(result);
}

void BoardHandling::set_select_menu_state() {
    if (this->gui_blocked_by_routing())
        return;
    (java::fr_assign(this->interactive_state, interactive::SelectMenuState::get_instance(java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
    this->panel->board_frame->highlight_selected_button();
    screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x5f\x6d\x65\x6e\x75", 11)));
}

void BoardHandling::set_route_menu_state() {
    if (this->gui_blocked_by_routing())
        return;
    (java::fr_assign(this->interactive_state, interactive::RouteMenuState::get_instance(java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
    this->panel->board_frame->highlight_selected_button();
    screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x65\x5f\x6d\x65\x6e\x75", 10)));
}

void BoardHandling::set_drag_menu_state() {
    if (this->gui_blocked_by_routing())
        return;
    (java::fr_assign(this->interactive_state, interactive::DragMenuState::get_instance(java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
    this->panel->board_frame->highlight_selected_button();
    screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x6d\x65\x6e\x75", 9)));
}

bool BoardHandling::read_design(java::io::ObjectInputStream* p_design, board::TestLevel* p_test_level) {
    try {
    java::lang::Object* board_obj = p_design->readObject();
    if (auto* dsn = dynamic_cast<java::io::Fr2DsnBlob*>(board_obj)) {
        auto* in = new java::io::ByteArrayInputStream(dsn->bytes);
        designformats::specctra::DsnFile_ReadResult* rr = import_design(
            in, new board::BoardObserverAdaptor(), new board::ItemIdNoGenerator(), p_test_level);
        if (!java::fr_eq(rr, designformats::specctra::DsnFile_ReadResult::OK))
            return java::fr_num(false);
        (void)p_design->readObject();
        (void)p_design->readObject();
        (void)p_design->readObject();
        return java::fr_num(true);
    }
    (java::fr_assign(this->board, java::narrow<board::RoutingBoard*>(board_obj)));
    (java::fr_assign(this->settings, java::narrow<interactive::Settings*>(p_design->readObject())));
    settings->set_logfile(java::narrow<interactive::Logfile*>(this->logfile));
    (java::fr_assign(this->coordinate_transform, java::narrow<board::CoordinateTransform*>(p_design->readObject())));
    (java::fr_assign(this->graphics_context, java::narrow<boardgraphics::GraphicsContext*>(p_design->readObject())));
    } catch (java::lang::Exception* e) {
    return java::fr_num(false);
    }
    if (java::fr_eq(this->board, nullptr) || java::fr_eq(this->settings, nullptr))
        return java::fr_num(false);
    board->set_test_level(p_test_level);
    screen_messages->set_layer(this->board->layer_structure->arr[settings->layer]->name);
    return java::fr_num(true);
}

designformats::specctra::DsnFile_ReadResult* BoardHandling::import_design(java::io::InputStream* p_design, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, board::TestLevel* p_test_level) {
    if (java::fr_eq(p_design, nullptr)) {
        return java::narrow<designformats::specctra::DsnFile_ReadResult*>(designformats::specctra::DsnFile_ReadResult::ERROR_);
    }
    designformats::specctra::DsnFile_ReadResult* read_result = nullptr;
    try {
    (java::fr_assign(read_result, designformats::specctra::DsnFile::read(java::narrow<java::io::InputStream*>(p_design), java::narrow<interactive::BoardHandling*>(this), java::narrow<board::BoardObservers*>(p_observers), java::narrow<datastructures::IdNoGenerator*>(p_item_id_no_generator), java::narrow<board::TestLevel*>(p_test_level))));
    } catch (java::lang::Exception* e) {
    (java::fr_assign(read_result, designformats::specctra::DsnFile_ReadResult::ERROR_));
    }
    if (java::fr_eq(read_result, designformats::specctra::DsnFile_ReadResult::OK)) {
        this->board->reduce_nets_of_route_items();
        this->set_layer(java::fr_num(0));
        for (int32_t i = 0; (java::fr_cmp(i, board->get_layer_count()) < 0); ++i) {
            if (!this->settings->autoroute_settings->get_layer_active(java::fr_num(i))) {
                graphics_context->set_layer_visibility(java::fr_num(i), java::fr_num(0));
            }
        }
    }
    try {
    p_design->close();
    } catch (java::io::IOException* e) {
    (java::fr_assign(read_result, designformats::specctra::DsnFile_ReadResult::ERROR_));
    }
    return java::narrow<designformats::specctra::DsnFile_ReadResult*>(read_result);
}

bool BoardHandling::export_to_dsn_file(java::io::OutputStream* p_output_stream, QString p_design_name, bool p_compat_mode) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || java::fr_eq(p_output_stream, nullptr))) {
        return java::fr_num(false);
    }
    return java::fr_num(designformats::specctra::DsnFile::write(this, p_output_stream, p_design_name, p_compat_mode));
}

bool BoardHandling::export_eagle_session_file(java::io::InputStream* p_input_stream, java::io::OutputStream* p_output_stream) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return java::fr_num(false);
    }
    return java::fr_num(designformats::specctra::SessionToEagle::get_instance(p_input_stream, p_output_stream, this->board));
}

bool BoardHandling::export_specctra_session_file(QString p_design_name, java::io::OutputStream* p_output_stream) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return java::fr_num(false);
    }
    return java::fr_num(designformats::specctra::SessionFile::write(this->get_routing_board(), p_output_stream, p_design_name));
}

bool BoardHandling::save_design_file(java::io::ObjectOutputStream* p_object_stream) {
    if (this->gui_blocked_by_routing())
        return java::fr_num(false);
    bool result = java::fr_num(true);
    try {
    p_object_stream->snapshot_hdlg = this;
    p_object_stream->writeObject(this->board);
    p_object_stream->writeObject(this->settings);
    p_object_stream->writeObject(this->coordinate_transform);
    p_object_stream->writeObject(this->graphics_context);
    } catch (java::lang::Exception* e) {
    screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x73\x61\x76\x65\x5f\x65\x72\x72\x6f\x72", 10)));
    (java::fr_assign(result, false));
    }
    return java::fr_num(result);
}

void BoardHandling::read_logfile(java::io::InputStream* p_input_stream) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr))) {
        return;
    }
    (java::fr_assign(this->interactive_action_thread, interactive::InteractiveActionThread::get_read_logfile_instance(java::narrow<interactive::BoardHandling*>(this), java::narrow<java::io::InputStream*>(p_input_stream))));
    this->interactive_action_thread->start();
}

void BoardHandling::close_files() {
    if ((!java::fr_eq(this->logfile, nullptr))) {
        logfile->close_output();
    }
}

void BoardHandling::start_route(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive::RouteState::get_instance(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::select_items(java::awt::geom::Point2D* p_point) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !((java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr)))) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::MenuState*>(this->interactive_state)->select_items(java::narrow<geometry::planar::FloatPoint*>(location)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
}

void BoardHandling::select_items_in_region() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !((java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr)))) {
        return;
    }
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::SelectItemsInRegionState::get_instance(java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
}

void BoardHandling::select_items(java::util::TreeSet<board::Item*>* p_items) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    this->display_layer_messsage();
    if ((java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr)) {
        this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::SelectedItemState::get_instance(p_items, java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
    } else     if ((java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr)) {
        java::narrow<interactive::SelectedItemState*>(this->interactive_state)->get_item_list()->addAll(p_items);
        this->repaint();
    }
}

void BoardHandling::swap_pin(java::awt::geom::Point2D* p_location) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !((java::narrow<interactive::MenuState*>(this->interactive_state) != nullptr)))) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_location));
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::MenuState*>(this->interactive_state)->swap_pin(java::narrow<geometry::planar::FloatPoint*>(location)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
}

void BoardHandling::zoom_selection() {
    if (this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr)) {
        return;
    }
    geometry::planar::IntBox* bounding_box = java::narrow<geometry::planar::IntBox*>(this->board->get_bounding_box(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->get_item_list()));
    (java::fr_assign(bounding_box, bounding_box->offset(java::fr_num(this->board->rules->get_max_trace_half_width()))));
    java::awt::geom::Point2D* lower_left = java::narrow<java::awt::geom::Point2D*>(this->graphics_context->coordinate_transform->board_to_screen(bounding_box->ll->to_float()));
    java::awt::geom::Point2D* upper_right = java::narrow<java::awt::geom::Point2D*>(this->graphics_context->coordinate_transform->board_to_screen(bounding_box->ur->to_float()));
    this->panel->zoom_frame(java::narrow<java::awt::geom::Point2D*>(lower_left), java::narrow<java::awt::geom::Point2D*>(upper_right));
}

void BoardHandling::toggle_select_action(java::awt::geom::Point2D* p_point) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->toggle_select(java::narrow<geometry::planar::FloatPoint*>(location)));
    if ((!java::fr_eq(return_state, this->interactive_state))) {
        this->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
        this->repaint();
    }
}

void BoardHandling::fix_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::SelectedItemState*>(this->interactive_state)->fix_items();
}

void BoardHandling::unfix_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::SelectedItemState*>(this->interactive_state)->unfix_items();
}

void BoardHandling::display_selected_item_info() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::SelectedItemState*>(this->interactive_state)->info();
}

void BoardHandling::assign_selected_to_new_net() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->assign_items_to_new_net());
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::assign_selected_to_new_group() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->assign_items_to_new_group());
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::delete_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->delete_items());
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::cutout_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->cutout_items());
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::assign_clearance_classs_to_selected_items(int32_t p_cl_class_index) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->assign_clearance_class(java::fr_num(p_cl_class_index)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::move_selected_items(java::awt::geom::Point2D* p_from_location) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::SelectedItemState* curr_state = java::narrow<interactive::SelectedItemState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state));
    java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(curr_state->get_item_list());
    geometry::planar::FloatPoint* from_location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_from_location));
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive::MoveItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(from_location), item_list, java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
    this->repaint();
}

void BoardHandling::copy_selected_items(java::awt::geom::Point2D* p_from_location) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    interactive::SelectedItemState* curr_state = java::narrow<interactive::SelectedItemState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state));
    curr_state->extent_to_whole_components();
    java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(curr_state->get_item_list());
    geometry::planar::FloatPoint* from_location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_from_location));
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive::CopyItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(from_location), item_list, java::narrow<interactive::InteractiveState*>(interactive_state->return_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

void BoardHandling::optimize_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    board->generate_snapshot();
    (java::fr_assign(this->interactive_action_thread, interactive::InteractiveActionThread::get_pull_tight_instance(java::narrow<interactive::BoardHandling*>(this))));
    this->interactive_action_thread->start();
}

void BoardHandling::autoroute_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    board->generate_snapshot();
    (java::fr_assign(this->interactive_action_thread, interactive::InteractiveActionThread::get_autoroute_instance(java::narrow<interactive::BoardHandling*>(this))));
    this->interactive_action_thread->start();
}

void BoardHandling::fanout_selected_items() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    board->generate_snapshot();
    (java::fr_assign(this->interactive_action_thread, interactive::InteractiveActionThread::get_fanout_instance(java::narrow<interactive::BoardHandling*>(this))));
    this->interactive_action_thread->start();
}

void BoardHandling::start_batch_autorouter() {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    this->panel->board_frame->highLightAutoroute();
    board->generate_snapshot();
    (java::fr_assign(this->interactive_action_thread, interactive::InteractiveActionThread::get_batch_autorouter_instance(java::narrow<interactive::BoardHandling*>(this))));
    this->interactive_action_thread->start();
}

void BoardHandling::extend_selection_to_whole_nets() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->extent_to_whole_nets()));
}

void BoardHandling::extend_selection_to_whole_components() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->extent_to_whole_components()));
}

void BoardHandling::extend_selection_to_whole_connected_sets() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->extent_to_whole_connected_sets()));
}

void BoardHandling::extend_selection_to_whole_connections() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(this->interactive_state)->extent_to_whole_connections()));
}

void BoardHandling::toggle_selected_item_violations() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::SelectedItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::SelectedItemState*>(this->interactive_state)->toggle_clearance_violations();
}

void BoardHandling::turn_45_degree(int32_t p_factor) {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::MoveItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::MoveItemState*>(this->interactive_state)->turn_45_degree(java::fr_num(p_factor));
}

void BoardHandling::change_placement_side() {
    if ((this->board_is_read_only || this->gui_blocked_by_routing() || !(java::narrow<interactive::MoveItemState*>(this->interactive_state) != nullptr))) {
        return;
    }
    java::narrow<interactive::MoveItemState*>(this->interactive_state)->change_placement_side();
}

void BoardHandling::zoom_region() {
    if (this->gui_blocked_by_routing())
        return;
    (java::fr_assign(this->interactive_state, interactive::ZoomRegionState::get_instance(java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
}

void BoardHandling::start_circle(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::CircleConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
}

void BoardHandling::start_tile(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::TileConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
}

void BoardHandling::start_polygonshape_item(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(interactive::PolygonShapeConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile))));
}

void BoardHandling::start_adding_hole(java::awt::geom::Point2D* p_point) {
    if (this->board_is_read_only || this->gui_blocked_by_routing()) {
        return;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(this->graphics_context->coordinate_transform->screen_to_board(p_point));
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive::HoleConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(this->interactive_state), java::narrow<interactive::BoardHandling*>(this), java::narrow<interactive::Logfile*>(this->logfile)));
    this->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
}

java::awt::Rectangle* BoardHandling::get_graphics_update_rectangle() {
    java::awt::Rectangle* result = nullptr;
    geometry::planar::IntBox* update_box = java::narrow<geometry::planar::IntBox*>(board->get_graphics_update_box());
    if ((java::fr_eq(update_box, nullptr) || update_box->is_empty())) {
        (java::fr_assign(result, new java::awt::Rectangle(0, 0, 0, 0)));
    } else {
        geometry::planar::IntBox* offset_box = java::narrow<geometry::planar::IntBox*>(update_box->offset(java::fr_num(board->get_max_trace_half_width())));
        (java::fr_assign(result, this->graphics_context->coordinate_transform->board_to_screen(offset_box)));
    }
    return java::narrow<java::awt::Rectangle*>(result);
}

java::util::TreeSet<board::Item*>* BoardHandling::pick_items(geometry::planar::FloatPoint* p_location) {
    return java::narrow<java::util::TreeSet<board::Item*>*>(this->pick_items(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<board::ItemSelectionFilter*>(settings->item_selection_filter)));
}

java::util::TreeSet<board::Item*>* BoardHandling::pick_items(geometry::planar::FloatPoint* p_location, board::ItemSelectionFilter* p_item_filter) {
    geometry::planar::IntPoint* location = java::narrow<geometry::planar::IntPoint*>(p_location->round());
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(board->pick_items(location, settings->layer, p_item_filter));
    if ((java::fr_eq(result->size(), 0) && settings->select_on_all_visible_layers)) {
        for (int32_t i = 0; (java::fr_cmp(i, graphics_context->layer_count()) < 0); ++i) {
            if ((java::fr_eq(i, settings->layer) || (java::fr_cmp(graphics_context->get_layer_visibility(java::fr_num(i)), 0) <= 0))) {
                continue;
            }
            result->addAll(board->pick_items(location, i, p_item_filter));
        }
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

void BoardHandling::move_mouse(geometry::planar::FloatPoint* p_to_location) {
    if (!this->board_is_read_only) {
        panel->move_mouse(java::narrow<java::awt::geom::Point2D*>(this->graphics_context->coordinate_transform->board_to_screen(p_to_location)));
    }
}

interactive::InteractiveState* BoardHandling::get_interactive_state() {
    return java::narrow<interactive::InteractiveState*>(this->interactive_state);
}

void BoardHandling::set_interactive_state(interactive::InteractiveState* p_state) {
    if (((!java::fr_eq(p_state, nullptr)) && (!java::fr_eq(p_state, this->interactive_state)))) {
        (java::fr_assign(this->interactive_state, p_state));
        if (!this->board_is_read_only) {
            gui::BoardPanel* panel = this->panel;
            auto apply = [p_state, panel]() {
                p_state->set_toolbar();
                if (panel != nullptr && panel->board_frame != nullptr)
                    panel->board_frame->set_context_sensitive_help(panel, p_state->get_help_id());
            };
            if (panel != nullptr)
                java::awt::fr_gui_async(panel, apply);
            else
                apply();
        }
    }
}

void BoardHandling::adjust_design_bounds() {
    // get_items walks the live list and bounding_box frees caches the router still uses
    if (this->gui_blocked_by_routing())
        return;
    geometry::planar::IntBox* new_bounding_box = java::narrow<geometry::planar::IntBox*>(this->board->get_bounding_box());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(this->board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        geometry::planar::IntBox* curr_bounding_box = java::narrow<geometry::planar::IntBox*>(curr_item->bounding_box());
        if ((java::fr_cmp(curr_bounding_box->ur->x, java::lang::Integer::MAX_VALUE) < 0)) {
            (java::fr_assign(new_bounding_box, new_bounding_box->union_(curr_bounding_box)));
        }
    }
    }
    this->graphics_context->change_design_bounds(java::narrow<geometry::planar::IntBox*>(new_bounding_box));
}

void BoardHandling::dispose() {
    this->close_files();
    (java::fr_assign(this->graphics_context, nullptr));
    (java::fr_assign(this->coordinate_transform, nullptr));
    (java::fr_assign(this->settings, nullptr));
    (java::fr_assign(this->interactive_state, nullptr));
    (java::fr_assign(this->ratsnest, nullptr));
    (java::fr_assign(this->clearance_violations, nullptr));
    (java::fr_assign(this->board, nullptr));
}
}
