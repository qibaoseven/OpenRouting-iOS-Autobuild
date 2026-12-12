#include "interactive/Route.h"
#include "interactive/fr_package.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Ellipse.h"
#include "library/Padstack.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfo.h"
#include "rules/Net.h"
#include "board/AngleRestriction.h"
#include "board/Trace.h"
#include "board/ConductionArea.h"
#include "board/DrillItem.h"
#include "board/Item.h"
#include "board/PolylineTrace.h"
#include "board/RoutingBoard.h"
#include "board/ItemSelectionFilter.h"
#include "board/TestLevel.h"
#include "board/Unit.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "tests/Validate.h"
#include "board/PolylineTrace.h"
#include "board/DrillItem.h"
#include "board/AngleRestriction.h"
#include "board/ConductionArea.h"
#include "board/Unit.h"
#include "board/Pin.h"
#include "board/Trace.h"
#include "board/RoutingBoard.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfo.h"
#include "datastructures/TimeLimit.h"
#include "library/Padstack.h"
#include "geometry/planar/Ellipse.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatLine.h"
#include "geometry/planar/Limits.h"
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
Route::Route(geometry::planar::Point* p_start_corner, int32_t p_layer, java::Array<int32_t> p_pen_half_width_arr, java::Array<int8_t> p_layer_active_arr, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, rules::ViaRule* p_via_rule, bool p_push_enabled, int32_t p_trace_tidy_width, int32_t p_pull_tight_accuracy, board::Item* p_start_item, java::util::TreeSet<board::Item*>* p_target_set, board::RoutingBoard* p_board, bool p_is_stitch_mode, bool p_with_neckdown, bool p_via_snap_to_smd_center, bool p_hilight_shove_failing_obstacle) {
    this->shove_failing_obstacle = nullptr;
    (java::fr_assign(this->board, p_board));
    (java::fr_assign(this->layer, p_layer));
    if (p_push_enabled) {
        (java::fr_assign(this->max_shove_trace_recursion_depth, 20));
        (java::fr_assign(this->max_shove_via_recursion_depth, 8));
        (java::fr_assign(this->max_spring_over_recursion_depth, 5));
    } else {
        (java::fr_assign(this->max_shove_trace_recursion_depth, 0));
        (java::fr_assign(this->max_shove_via_recursion_depth, 0));
        (java::fr_assign(this->max_spring_over_recursion_depth, 0));
    }
    (java::fr_assign(this->trace_tidy_width, p_trace_tidy_width));
    (java::fr_assign(this->pull_tight_accuracy, p_pull_tight_accuracy));
    (java::fr_assign(this->prev_corner, p_start_corner));
    (java::fr_assign(this->net_no_arr, p_net_no_arr));
    (java::fr_assign(this->pen_half_width_arr, p_pen_half_width_arr));
    (java::fr_assign(this->layer_active, p_layer_active_arr));
    (java::fr_assign(this->clearance_class, p_clearance_class));
    (java::fr_assign(this->via_rule, p_via_rule));
    (java::fr_assign(this->start_item, p_start_item));
    (java::fr_assign(this->target_set, p_target_set));
    (java::fr_assign(this->is_stitch_mode, p_is_stitch_mode));
    (java::fr_assign(this->with_neckdown, p_with_neckdown));
    (java::fr_assign(this->via_snap_to_smd_center, p_via_snap_to_smd_center));
    (java::fr_assign(this->hilight_shove_failing_obstacle, p_hilight_shove_failing_obstacle));
    if (java::fr_eq(p_board->get_test_level(), board::TestLevel::RELEASE_VERSION)) {
        (java::fr_assign(this->pull_tight_time_limit, this->PULL_TIGHT_TIME_LIMIT));
    } else {
        (java::fr_assign(this->pull_tight_time_limit, 0));
    }
    this->calculate_target_points_and_areas();
    (java::fr_assign(this->swap_pin_infos, this->calculate_swap_pin_infos()));
}

Route::Route() {
    this->shove_failing_obstacle = nullptr;
}

bool Route::next_corner(geometry::planar::FloatPoint* p_corner) {
    if (!this->layer_active[this->layer]) {
        return java::fr_num(false);
    }
    geometry::planar::IntPoint* curr_corner = java::narrow<geometry::planar::IntPoint*>(p_corner->round());
    if (!((board->contains(this->prev_corner) && board->contains(curr_corner)) && this->board->layer_structure->arr[this->layer]->is_signal)) {
        return java::fr_num(false);
    }
    if (curr_corner->equals(this->prev_corner)) {
        return java::fr_num(false);
    }
    if ((java::narrow<board::DrillItem*>(this->nearest_target_item) != nullptr)) {
        board::DrillItem* target = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(this->nearest_target_item));
        if (this->prev_corner->equals(target->get_center())) {
            return java::fr_num(true);
        }
    }
    (java::fr_assign(this->shove_failing_obstacle, nullptr));
    board::AngleRestriction* angle_restriction = java::narrow<board::AngleRestriction*>(this->board->rules->get_trace_angle_restriction());
    if (((!java::fr_eq(angle_restriction, board::AngleRestriction::NONE)) && !(java::narrow<geometry::planar::IntPoint*>(this->prev_corner) != nullptr))) {
        return java::fr_num(false);
    }
    if (java::fr_eq(angle_restriction, board::AngleRestriction::NINETY_DEGREE)) {
        (java::fr_assign(curr_corner, curr_corner->orthogonal_projection(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->prev_corner)))));
    } else     if (java::fr_eq(angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE)) {
        (java::fr_assign(curr_corner, curr_corner->fortyfive_degree_projection(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->prev_corner)))));
    }
    board::Item* end_routing_item = java::narrow<board::Item*>(board->pick_nearest_routing_item(java::narrow<geometry::planar::Point*>(this->prev_corner), java::fr_num(this->layer), java::narrow<board::Item*>(nullptr)));
    (java::fr_assign(this->nearest_target_item, board->pick_nearest_routing_item(java::narrow<geometry::planar::Point*>(curr_corner), java::fr_num(this->layer), java::narrow<board::Item*>(end_routing_item))));
    datastructures::TimeLimit* check_forced_trace_time_limit = nullptr;
    if ((this->is_stitch_mode || (!java::fr_eq(this->board->get_test_level(), board::TestLevel::RELEASE_VERSION)))) {
        (java::fr_assign(check_forced_trace_time_limit, nullptr));
    } else {
        (java::fr_assign(check_forced_trace_time_limit, new datastructures::TimeLimit(this->CHECK_FORCED_TRACE_TIME_LIMIT)));
    }
    geometry::planar::Point* ok_point = java::narrow<geometry::planar::Point*>(board->insert_forced_trace_segment(java::narrow<geometry::planar::Point*>(this->prev_corner), java::narrow<geometry::planar::Point*>(curr_corner), java::fr_num(this->pen_half_width_arr[this->layer]), java::fr_num(this->layer), this->net_no_arr, java::fr_num(this->clearance_class), java::fr_num(this->max_shove_trace_recursion_depth), java::fr_num(this->max_shove_via_recursion_depth), java::fr_num(this->max_spring_over_recursion_depth), java::fr_num(this->trace_tidy_width), java::fr_num(this->pull_tight_accuracy), java::fr_num(!this->is_stitch_mode), java::narrow<datastructures::TimeLimit*>(check_forced_trace_time_limit)));
    if ((java::fr_eq(ok_point, this->prev_corner) && this->with_neckdown)) {
        (java::fr_assign(ok_point, this->try_neckdown_at_start(java::narrow<geometry::planar::IntPoint*>(curr_corner))));
    }
    if ((java::fr_eq(ok_point, this->prev_corner) && this->with_neckdown)) {
        (java::fr_assign(ok_point, this->try_neckdown_at_end(java::narrow<geometry::planar::Point*>(this->prev_corner), java::narrow<geometry::planar::Point*>(curr_corner))));
    }
    if (java::fr_eq(ok_point, nullptr)) {
        board->undo(nullptr);
        return java::fr_num(this->is_stitch_mode);
    }
    if (java::fr_eq(ok_point, this->prev_corner)) {
        this->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_shove_failing_obstacle()));
        return java::fr_num(false);
    }
    (java::fr_assign(this->prev_corner, ok_point));
    bool route_completed = java::fr_num(false);
    if (java::fr_eq(ok_point, curr_corner)) {
        (java::fr_assign(route_completed, this->connect_to_target(java::narrow<geometry::planar::IntPoint*>(curr_corner))));
    }
    geometry::planar::IntOctagon* tidy_clip_shape = nullptr;
    if (java::fr_eq(this->trace_tidy_width, java::lang::Integer::MAX_VALUE)) {
        (java::fr_assign(tidy_clip_shape, nullptr));
    } else     if (java::fr_eq(this->trace_tidy_width, 0)) {
        (java::fr_assign(tidy_clip_shape, geometry::planar::IntOctagon::EMPTY));
    } else {
        (java::fr_assign(tidy_clip_shape, ok_point->surrounding_octagon()->enlarge(java::fr_num(this->trace_tidy_width))));
    }
    java::Array<int32_t> opt_net_no_arr;
    if ((java::fr_cmp(this->max_shove_trace_recursion_depth, 0) <= 0)) {
        (java::fr_assign(opt_net_no_arr, this->net_no_arr));
    } else {
        (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
    }
    if (route_completed) {
        this->board->reduce_nets_of_route_items();
        for (auto fr_fe_curr_net_no : java::iterate(this->net_no_arr)) {
            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
            this->board->combine_traces(curr_net_no);
        }
        }
    } else {
        this->calc_nearest_target_point(java::narrow<geometry::planar::FloatPoint*>(this->prev_corner->to_float()));
    }
    board->opt_changed_area(opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(tidy_clip_shape), java::fr_num(this->pull_tight_accuracy), nullptr, java::narrow<datastructures::Stoppable*>(nullptr), java::fr_num(this->pull_tight_time_limit), java::narrow<geometry::planar::Point*>(ok_point), java::fr_num(this->layer));
    return java::fr_num(route_completed);
}

bool Route::change_layer(int32_t p_to_layer) {
    if (java::fr_eq(this->layer, p_to_layer)) {
        return java::fr_num(true);
    }
    if (((java::fr_cmp(p_to_layer, 0) < 0) || (java::fr_cmp(p_to_layer, this->layer_active.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x6f\x75\x74\x65\x2e\x63\x68\x61\x6e\x67\x65\x5f\x6c\x61\x79\x65\x72\x3a\x20\x70\x5f\x74\x6f\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 43));
        return java::fr_num(false);
    }
    if (!this->layer_active[p_to_layer]) {
        return java::fr_num(false);
    }
    if (java::fr_eq(this->via_rule, nullptr)) {
        return java::fr_num(false);
    }
    (java::fr_assign(this->shove_failing_obstacle, nullptr));
    if (this->via_snap_to_smd_center) {
        bool snapped_to_smd_center = java::fr_num(this->snap_to_smd_center(java::fr_num(p_to_layer)));
        if (!snapped_to_smd_center) {
            this->snap_to_smd_center(java::fr_num(this->layer));
        }
    }
    bool result = java::fr_num(true);
    int32_t min_layer = java::fr_num(java::lang::Math::min(this->layer, p_to_layer));
    int32_t max_layer = java::fr_num(java::lang::Math::max(this->layer, p_to_layer));
    bool via_found = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, this->via_rule->via_count()) < 0); ++i) {
        rules::ViaInfo* curr_via_info = java::narrow<rules::ViaInfo*>(this->via_rule->get_via(java::fr_num(i)));
        library::Padstack* curr_via_padstack = java::narrow<library::Padstack*>(curr_via_info->get_padstack());
        if (((java::fr_cmp(min_layer, curr_via_padstack->from_layer()) < 0) || (java::fr_cmp(max_layer, curr_via_padstack->to_layer()) > 0))) {
            continue;
        }
        board->generate_snapshot();
        (java::fr_assign(result, board->forced_via(java::narrow<rules::ViaInfo*>(curr_via_info), java::narrow<geometry::planar::Point*>(this->prev_corner), this->net_no_arr, java::fr_num(this->clearance_class), this->pen_half_width_arr, java::fr_num(this->max_shove_trace_recursion_depth), java::fr_num(0), java::fr_num(this->trace_tidy_width), java::fr_num(this->pull_tight_accuracy), java::fr_num(this->pull_tight_time_limit))));
        if (result) {
            (java::fr_assign(via_found, true));
            break;
        }
        this->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_shove_failing_obstacle()));
        board->undo(nullptr);
    }
    if (via_found) {
        (java::fr_assign(this->layer, p_to_layer));
    }
    return java::fr_num(result);
}

bool Route::snap_to_smd_center(int32_t p_layer) {
    board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::PINS));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(board->pick_items(this->prev_corner, p_layer, selection_filter));
    board::Pin* found_smd_pin = nullptr;
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (((java::narrow<board::Pin*>(curr_item) != nullptr) && curr_item->shares_net_no(this->net_no_arr))) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(curr_item));
            if ((java::fr_eq(curr_pin->first_layer(), p_layer) && java::fr_eq(curr_pin->last_layer(), p_layer))) {
                (java::fr_assign(found_smd_pin, curr_pin));
                break;
            }
        }
    }
    }
    if (java::fr_eq(found_smd_pin, nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(found_smd_pin->get_center());
    if (!(java::narrow<geometry::planar::IntPoint*>(pin_center) != nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::IntPoint* to_corner = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(pin_center));
    if (this->connect(java::narrow<geometry::planar::Point*>(this->prev_corner), java::narrow<geometry::planar::IntPoint*>(to_corner))) {
        (java::fr_assign(this->prev_corner, to_corner));
    }
    return java::fr_num(true);
}

bool Route::connect_to_target(geometry::planar::IntPoint* p_from_point) {
    if ((((!java::fr_eq(this->nearest_target_item, nullptr)) && (!java::fr_eq(this->target_set, nullptr))) && !target_set->contains(this->nearest_target_item))) {
        (java::fr_assign(this->nearest_target_item, nullptr));
    }
    if ((java::fr_eq(this->nearest_target_item, nullptr) || !nearest_target_item->shares_net_no(this->net_no_arr))) {
        return java::fr_num(false);
    }
    bool route_completed = java::fr_num(false);
    geometry::planar::Point* connection_point = nullptr;
    if ((java::narrow<board::DrillItem*>(this->nearest_target_item) != nullptr)) {
        board::DrillItem* target = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(this->nearest_target_item));
        (java::fr_assign(connection_point, target->get_center()));
    } else     if ((java::narrow<board::PolylineTrace*>(this->nearest_target_item) != nullptr)) {
        return java::fr_num(board->connect_to_trace(java::narrow<geometry::planar::IntPoint*>(p_from_point), java::narrow<board::Trace*>(java::narrow<board::PolylineTrace*>(this->nearest_target_item)), java::fr_num(this->pen_half_width_arr[this->layer]), java::fr_num(this->clearance_class)));
    } else     if ((java::narrow<board::ConductionArea*>(this->nearest_target_item) != nullptr)) {
        (java::fr_assign(connection_point, p_from_point));
    }
    if (((!java::fr_eq(connection_point, nullptr)) && (java::narrow<geometry::planar::IntPoint*>(connection_point) != nullptr))) {
        (java::fr_assign(route_completed, this->connect(java::narrow<geometry::planar::Point*>(p_from_point), java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(connection_point)))));
    }
    return java::fr_num(route_completed);
}

bool Route::connect(geometry::planar::Point* p_from_point, geometry::planar::IntPoint* p_to_point) {
    java::Array<geometry::planar::Point*> corners = this->angled_connection(java::narrow<geometry::planar::Point*>(p_from_point), java::narrow<geometry::planar::Point*>(p_to_point));
    bool connection_succeeded = java::fr_num(true);
    for (int32_t i = 1; (java::fr_cmp(i, corners.length) < 0); ++i) {
        geometry::planar::Point* from_corner = java::narrow<geometry::planar::Point*>(corners[(i - 1)]);
        geometry::planar::Point* to_corner = java::narrow<geometry::planar::Point*>(corners[i]);
        datastructures::TimeLimit* time_limit = java::narrow<datastructures::TimeLimit*>(new datastructures::TimeLimit(this->CHECK_FORCED_TRACE_TIME_LIMIT));
        while (!from_corner->equals(to_corner)) {
                geometry::planar::Point* curr_ok_point = java::narrow<geometry::planar::Point*>(board->insert_forced_trace_segment(java::narrow<geometry::planar::Point*>(from_corner), java::narrow<geometry::planar::Point*>(to_corner), java::fr_num(this->pen_half_width_arr[this->layer]), java::fr_num(this->layer), this->net_no_arr, java::fr_num(this->clearance_class), java::fr_num(this->max_shove_trace_recursion_depth), java::fr_num(this->max_shove_via_recursion_depth), java::fr_num(this->max_spring_over_recursion_depth), java::fr_num(this->trace_tidy_width), java::fr_num(this->pull_tight_accuracy), java::fr_num(!this->is_stitch_mode), java::narrow<datastructures::TimeLimit*>(time_limit)));
                if (java::fr_eq(curr_ok_point, nullptr)) {
                    board->undo(nullptr);
                    return java::fr_num(true);
                }
                if ((curr_ok_point->equals(from_corner) && this->with_neckdown)) {
                    (java::fr_assign(curr_ok_point, this->try_neckdown_at_end(java::narrow<geometry::planar::Point*>(from_corner), java::narrow<geometry::planar::Point*>(to_corner))));
                }
                if (curr_ok_point->equals(from_corner)) {
                    (java::fr_assign(this->prev_corner, from_corner));
                    (java::fr_assign(connection_succeeded, false));
                    break;
                }
                (java::fr_assign(from_corner, curr_ok_point));
            }
    }
    return java::fr_num(connection_succeeded);
}

int32_t Route::nearest_target_layer() {
    if (java::fr_eq(this->nearest_target_item, nullptr)) {
        return java::fr_num(this->layer);
    }
    int32_t result;
    int32_t first_layer = java::fr_num(nearest_target_item->first_layer());
    int32_t last_layer = java::fr_num(nearest_target_item->last_layer());
    if ((java::fr_cmp(this->layer, first_layer) < 0)) {
        (java::fr_assign(result, first_layer));
    } else     if ((java::fr_cmp(this->layer, last_layer) > 0)) {
        (java::fr_assign(result, last_layer));
    } else {
        (java::fr_assign(result, this->layer));
    }
    return java::fr_num(result);
}

java::util::TreeSet<interactive::Route_SwapPinInfo*>* Route::calculate_swap_pin_infos() {
    java::util::TreeSet<interactive::Route_SwapPinInfo*>* result = java::narrow<java::util::TreeSet<interactive::Route_SwapPinInfo*>*>(new java::util::TreeSet<interactive::Route_SwapPinInfo*>());
    if (java::fr_eq(this->target_set, nullptr)) {
        return java::narrow<java::util::TreeSet<interactive::Route_SwapPinInfo*>*>(result);
    }
    for (auto* fr_fe_curr_item : java::iterate(this->target_set)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            java::util::Collection<board::Pin*>* curr_swapppable_pins = java::narrow<java::util::Collection<board::Pin*>*>(java::narrow<board::Pin*>(curr_item)->get_swappable_pins());
            for (auto* fr_fe_curr_swappable_pin : java::iterate(curr_swapppable_pins)) {
                board::Pin* curr_swappable_pin = java::narrow<board::Pin*>(fr_fe_curr_swappable_pin);
{
                result->add(new interactive::Route_SwapPinInfo(this, curr_swappable_pin));
            }
            }
        }
    }
    }
    board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::PINS));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(board->pick_items(this->prev_corner, this->layer, selection_filter));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            java::util::Collection<board::Pin*>* curr_swapppable_pins = java::narrow<java::util::Collection<board::Pin*>*>(java::narrow<board::Pin*>(curr_item)->get_swappable_pins());
            for (auto* fr_fe_curr_swappable_pin : java::iterate(curr_swapppable_pins)) {
                board::Pin* curr_swappable_pin = java::narrow<board::Pin*>(fr_fe_curr_swappable_pin);
{
                result->add(new interactive::Route_SwapPinInfo(this, curr_swappable_pin));
            }
            }
        }
    }
    }
    return java::narrow<java::util::TreeSet<interactive::Route_SwapPinInfo*>*>(result);
}

void Route::draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    if ((this->hilight_shove_failing_obstacle && (!java::fr_eq(this->shove_failing_obstacle, nullptr)))) {
        this->shove_failing_obstacle->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context), java::fr_deref(p_graphics_context->get_violations_color()), java::fr_num(1));
    }
    if ((java::fr_eq(this->target_set, nullptr) || (java::fr_cmp(net_no_arr.length, 1) < 0))) {
        return;
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(this->board->rules->nets->get(this->net_no_arr[0]));
    if (java::fr_eq(curr_net, nullptr)) {
        return;
    }
    java::awt::Color highlight_color = p_graphics_context->get_hilight_color();
    double highligt_color_intensity = java::fr_num(p_graphics_context->get_hilight_color_intensity());
    for (auto* fr_fe_curr_info : java::iterate(this->swap_pin_infos)) {
        interactive::Route_SwapPinInfo* curr_info = java::narrow<interactive::Route_SwapPinInfo*>(fr_fe_curr_info);
{
        curr_info->pin->draw(p_graphics, p_graphics_context, highlight_color, (0.3 * highligt_color_intensity));
        if ((!java::fr_eq(curr_info->incomplete, nullptr))) {
            java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
            (java::fr_assign(draw_points[0], curr_info->incomplete->a));
            (java::fr_assign(draw_points[1], curr_info->incomplete->b));
            java::awt::Color draw_color = p_graphics_context->get_incomplete_color();
            p_graphics_context->draw(draw_points, java::fr_num(1), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(highligt_color_intensity));
        }
    }
    }
    for (auto* fr_fe_curr_item : java::iterate(this->target_set)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (!(java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
            curr_item->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context), java::fr_deref(highlight_color), java::fr_num(highligt_color_intensity));
        }
    }
    }
    geometry::planar::FloatPoint* from_corner = java::narrow<geometry::planar::FloatPoint*>(this->prev_corner->to_float());
    if (((!java::fr_eq(this->nearest_target_point, nullptr)) && (!java::fr_eq(this->prev_corner, nullptr)))) {
        bool curr_length_matching_ok = java::fr_num(true);
        double max_trace_length = java::fr_num(curr_net->get_class()->get_maximum_trace_length());
        double min_trace_length = java::fr_num(curr_net->get_class()->get_minimum_trace_length());
        double length_matching_color_intensity = java::fr_num(p_graphics_context->get_length_matching_area_color_intensity());
        if (((java::fr_cmp(max_trace_length, 0) > 0) || ((java::fr_cmp(min_trace_length, 0) > 0) && (java::fr_cmp(length_matching_color_intensity, 0) > 0)))) {
            double trace_length_add = java::fr_num(from_corner->distance(java::narrow<geometry::planar::FloatPoint*>(this->prev_corner->to_float())));
            if ((java::fr_cmp(max_trace_length, 0) <= 0)) {
                (java::fr_assign(max_trace_length, (0.3 * geometry::planar::Limits::CRIT_INT)));
            }
            double curr_max_trace_length = java::fr_num((max_trace_length - (curr_net->get_trace_length() + trace_length_add)));
            double curr_min_trace_length = java::fr_num((min_trace_length - (curr_net->get_trace_length() + trace_length_add)));
            double incomplete_length = java::fr_num(nearest_target_point->distance(java::narrow<geometry::planar::FloatPoint*>(from_corner)));
            if (((java::fr_cmp(incomplete_length, curr_max_trace_length) < 0) && (java::fr_cmp(min_trace_length, max_trace_length) <= 0))) {
                geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(nearest_target_point->round()->difference_by(this->prev_corner));
                double rotation = java::fr_num(delta->angle_approx());
                geometry::planar::FloatPoint* center = java::narrow<geometry::planar::FloatPoint*>(from_corner->middle_point(java::narrow<geometry::planar::FloatPoint*>(this->nearest_target_point)));
                double bigger_radius = java::fr_num((0.5 * curr_max_trace_length));
                double smaller_radius = java::fr_num((0.5 * java::lang::Math::sqrt(((curr_max_trace_length * curr_max_trace_length) - (incomplete_length * incomplete_length)))));
                int32_t ellipse_count;
                if (((java::fr_cmp(min_trace_length, 0) <= 0) || (java::fr_cmp(incomplete_length, curr_min_trace_length) >= 0))) {
                    (java::fr_assign(ellipse_count, 1));
                } else {
                    (java::fr_assign(ellipse_count, 2));
                }
                java::Array<geometry::planar::Ellipse*> ellipse_arr = java::Array<geometry::planar::Ellipse*>(ellipse_count);
                (java::fr_assign(ellipse_arr[0], new geometry::planar::Ellipse(center, rotation, bigger_radius, smaller_radius)));
                geometry::planar::IntBox* bounding_box = java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(prev_corner->to_float()->round(), nearest_target_point->round()));
                (java::fr_assign(bounding_box, bounding_box->offset(java::fr_num((curr_max_trace_length - incomplete_length)))));
                board->join_graphics_update_box(bounding_box);
                if (java::fr_eq(ellipse_count, 2)) {
                    (java::fr_assign(bigger_radius, (0.5 * curr_min_trace_length)));
                    (java::fr_assign(smaller_radius, (0.5 * java::lang::Math::sqrt(((curr_min_trace_length * curr_min_trace_length) - (incomplete_length * incomplete_length))))));
                    (java::fr_assign(ellipse_arr[1], new geometry::planar::Ellipse(center, rotation, bigger_radius, smaller_radius)));
                }
                p_graphics_context->fill_ellipse_arr(ellipse_arr, java::narrow<java::awt::Graphics*>(p_graphics), java::fr_deref(p_graphics_context->get_length_matching_area_color()), java::fr_num(length_matching_color_intensity));
            } else {
                (java::fr_assign(curr_length_matching_ok, false));
            }
        }
        java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
        (java::fr_assign(draw_points[0], from_corner));
        (java::fr_assign(draw_points[1], this->nearest_target_point));
        java::awt::Color draw_color = p_graphics_context->get_incomplete_color();
        double draw_width = java::fr_num(java::lang::Math::min(this->board->communication->get_resolution(java::narrow<board::Unit*>(board::Unit::MIL)), 100));
        if (!curr_length_matching_ok) {
            (java::fr_assign(draw_color, p_graphics_context->get_violations_color()));
            (draw_width *= 3);
        }
        p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(highligt_color_intensity));
        if (((!java::fr_eq(this->nearest_target_item, nullptr)) && !this->nearest_target_item->is_on_layer(java::fr_num(this->layer)))) {
            interactive::NetIncompletes::draw_layer_change_marker(java::narrow<geometry::planar::FloatPoint*>(draw_points[0]), java::fr_num((4 * this->pen_half_width_arr[0])), java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
        }
    }
}

java::Array<geometry::planar::Point*> Route::angled_connection(geometry::planar::Point* p_from_point, geometry::planar::Point* p_to_point) {
    geometry::planar::IntPoint* add_corner = nullptr;
    if (((java::narrow<geometry::planar::IntPoint*>(p_from_point) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(p_to_point) != nullptr))) {
        board::AngleRestriction* angle_restriction = java::narrow<board::AngleRestriction*>(this->board->rules->get_trace_angle_restriction());
        if (java::fr_eq(angle_restriction, board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(add_corner, java::narrow<geometry::planar::IntPoint*>(p_from_point)->ninety_degree_corner(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_to_point)), java::fr_num(true))));
        } else         if (java::fr_eq(angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE)) {
            (java::fr_assign(add_corner, java::narrow<geometry::planar::IntPoint*>(p_from_point)->fortyfive_degree_corner(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_to_point)), java::fr_num(true))));
        }
    }
    int32_t new_corner_count = java::fr_num(2);
    if ((!java::fr_eq(add_corner, nullptr))) {
        ++new_corner_count;
    }
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(new_corner_count);
    (java::fr_assign(result[0], p_from_point));
    if ((!java::fr_eq(add_corner, nullptr))) {
        (java::fr_assign(result[1], add_corner));
    }
    (java::fr_assign(result[(result.length - 1)], p_to_point));
    return result;
}

void Route::calculate_target_points_and_areas() {
    (java::fr_assign(this->target_points, new java::util::LinkedList<interactive::Route_TargetPoint*>()));
    (java::fr_assign(this->target_traces_and_areas, new java::util::LinkedList<board::Item*>()));
    if (java::fr_eq(this->target_set, nullptr)) {
        return;
    }
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(target_set->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::DrillItem*>(curr_ob) != nullptr)) {
                geometry::planar::Point* curr_point = java::narrow<geometry::planar::Point*>(java::narrow<board::DrillItem*>(curr_ob)->get_center());
                target_points->add(new interactive::Route_TargetPoint(curr_point->to_float(), curr_ob));
            } else             if (((java::narrow<board::Trace*>(curr_ob) != nullptr) || (java::narrow<board::ConductionArea*>(curr_ob) != nullptr))) {
                target_traces_and_areas->add(curr_ob);
            }
        }
}

geometry::planar::Point* Route::get_last_corner() {
    return java::narrow<geometry::planar::Point*>(this->prev_corner);
}

bool Route::is_layer_active(int32_t p_layer) {
    if (((java::fr_cmp(p_layer, 0) < 0) || (java::fr_cmp(p_layer, layer_active.length) >= 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(this->layer_active[p_layer]);
}

void Route::calc_nearest_target_point(geometry::planar::FloatPoint* p_from_point) {
    double min_dist = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* nearest_point = nullptr;
    board::Item* nearest_item = nullptr;
    for (auto* fr_fe_curr_target_point : java::iterate(this->target_points)) {
        interactive::Route_TargetPoint* curr_target_point = java::narrow<interactive::Route_TargetPoint*>(fr_fe_curr_target_point);
{
        double curr_dist = java::fr_num(p_from_point->distance(java::narrow<geometry::planar::FloatPoint*>(curr_target_point->location)));
        if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
            (java::fr_assign(min_dist, curr_dist));
            (java::fr_assign(nearest_point, curr_target_point->location));
            (java::fr_assign(nearest_item, curr_target_point->item));
        }
    }
    }
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(target_traces_and_areas->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item));
                geometry::planar::Polyline* curr_polyline = java::narrow<geometry::planar::Polyline*>(curr_trace->polyline());
                if ((java::fr_cmp(curr_polyline->bounding_box()->distance(java::narrow<geometry::planar::FloatPoint*>(p_from_point)), min_dist) < 0)) {
                    geometry::planar::FloatPoint* curr_nearest_point = java::narrow<geometry::planar::FloatPoint*>(curr_polyline->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
                    double curr_dist = java::fr_num(p_from_point->distance(java::narrow<geometry::planar::FloatPoint*>(curr_nearest_point)));
                    if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
                        (java::fr_assign(min_dist, curr_dist));
                        (java::fr_assign(nearest_point, curr_nearest_point));
                        (java::fr_assign(nearest_item, curr_trace));
                    }
                }
            } else             if (((java::narrow<board::ConductionArea*>(curr_item) != nullptr) && (java::fr_cmp(curr_item->tile_shape_count(), 0) > 0))) {
                board::ConductionArea* curr_conduction_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
                geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(curr_conduction_area->get_area());
                if ((java::fr_cmp(curr_area->bounding_box()->distance(java::narrow<geometry::planar::FloatPoint*>(p_from_point)), min_dist) < 0)) {
                    geometry::planar::FloatPoint* curr_nearest_point = java::narrow<geometry::planar::FloatPoint*>(curr_area->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
                    double curr_dist = java::fr_num(p_from_point->distance(java::narrow<geometry::planar::FloatPoint*>(curr_nearest_point)));
                    if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
                        (java::fr_assign(min_dist, curr_dist));
                        (java::fr_assign(nearest_point, curr_nearest_point));
                        (java::fr_assign(nearest_item, curr_conduction_area));
                    }
                }
            }
        }
    if (java::fr_eq(nearest_point, nullptr)) {
        return;
    }
    (java::fr_assign(this->nearest_target_point, nearest_point));
    (java::fr_assign(this->nearest_target_item, nearest_item));
    board->join_graphics_update_box(nearest_item->bounding_box());
}

void Route::set_shove_failing_obstacle(board::Item* p_item) {
    (java::fr_assign(this->shove_failing_obstacle, p_item));
    if ((!java::fr_eq(p_item, nullptr))) {
        this->board->join_graphics_update_box(p_item->bounding_box());
    }
}

geometry::planar::Point* Route::try_neckdown_at_start(geometry::planar::IntPoint* p_to_corner) {
    if (!((java::narrow<board::Pin*>(this->start_item) != nullptr))) {
        return java::narrow<geometry::planar::Point*>(this->prev_corner);
    }
    board::Pin* start_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(this->start_item));
    if (!start_pin->is_on_layer(this->layer)) {
        return java::narrow<geometry::planar::Point*>(this->prev_corner);
    }
    geometry::planar::FloatPoint* pin_center = java::narrow<geometry::planar::FloatPoint*>(start_pin->get_center()->to_float());
    double curr_clearance = java::fr_num(this->board->rules->clearance_matrix->value(java::fr_num(this->clearance_class), java::fr_num(start_pin->clearance_class_no()), java::fr_num(this->layer)));
    double pin_neck_down_distance = java::fr_num((2 * ((0.5 * start_pin->get_max_width(java::fr_num(this->layer))) + curr_clearance)));
    if ((java::fr_cmp(pin_center->distance(java::narrow<geometry::planar::FloatPoint*>(this->prev_corner->to_float())), pin_neck_down_distance) >= 0)) {
        return java::narrow<geometry::planar::Point*>(this->prev_corner);
    }
    int32_t neck_down_halfwidth = java::fr_num(start_pin->get_trace_neckdown_halfwidth(java::fr_num(this->layer)));
    if ((java::fr_cmp(neck_down_halfwidth, this->pen_half_width_arr[this->layer]) >= 0)) {
        return java::narrow<geometry::planar::Point*>(this->prev_corner);
    }
    if (!this->prev_corner->equals(start_pin->get_center())) {
        board::Item* picked_item = java::narrow<board::Item*>(this->board->pick_nearest_routing_item(java::narrow<geometry::planar::Point*>(this->prev_corner), java::fr_num(this->layer), java::narrow<board::Item*>(nullptr)));
        if ((java::narrow<board::Trace*>(picked_item) != nullptr)) {
            if ((java::fr_cmp(java::narrow<board::Trace*>(picked_item)->get_half_width(), neck_down_halfwidth) > 0)) {
                return java::narrow<geometry::planar::Point*>(this->prev_corner);
            }
        }
    }
    datastructures::TimeLimit* time_limit = java::narrow<datastructures::TimeLimit*>(new datastructures::TimeLimit(this->CHECK_FORCED_TRACE_TIME_LIMIT));
    geometry::planar::Point* ok_point = java::narrow<geometry::planar::Point*>(board->insert_forced_trace_segment(java::narrow<geometry::planar::Point*>(this->prev_corner), java::narrow<geometry::planar::Point*>(p_to_corner), java::fr_num(neck_down_halfwidth), java::fr_num(this->layer), this->net_no_arr, java::fr_num(this->clearance_class), java::fr_num(this->max_shove_trace_recursion_depth), java::fr_num(this->max_shove_via_recursion_depth), java::fr_num(this->max_spring_over_recursion_depth), java::fr_num(this->trace_tidy_width), java::fr_num(this->pull_tight_accuracy), java::fr_num(!this->is_stitch_mode), java::narrow<datastructures::TimeLimit*>(time_limit)));
    return java::narrow<geometry::planar::Point*>(ok_point);
}

geometry::planar::Point* Route::try_neckdown_at_end(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner) {
    if (!((java::narrow<board::Pin*>(this->nearest_target_item) != nullptr))) {
        return java::narrow<geometry::planar::Point*>(p_from_corner);
    }
    board::Pin* target_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(this->nearest_target_item));
    if (!target_pin->is_on_layer(this->layer)) {
        return java::narrow<geometry::planar::Point*>(p_from_corner);
    }
    geometry::planar::FloatPoint* pin_center = java::narrow<geometry::planar::FloatPoint*>(target_pin->get_center()->to_float());
    double curr_clearance = java::fr_num(this->board->rules->clearance_matrix->value(java::fr_num(this->clearance_class), java::fr_num(target_pin->clearance_class_no()), java::fr_num(this->layer)));
    double pin_neck_down_distance = java::fr_num((2 * ((0.5 * target_pin->get_max_width(java::fr_num(this->layer))) + curr_clearance)));
    if ((java::fr_cmp(pin_center->distance(java::narrow<geometry::planar::FloatPoint*>(p_from_corner->to_float())), pin_neck_down_distance) >= 0)) {
        return java::narrow<geometry::planar::Point*>(p_from_corner);
    }
    int32_t neck_down_halfwidth = java::fr_num(target_pin->get_trace_neckdown_halfwidth(java::fr_num(this->layer)));
    if ((java::fr_cmp(neck_down_halfwidth, this->pen_half_width_arr[this->layer]) >= 0)) {
        return java::narrow<geometry::planar::Point*>(p_from_corner);
    }
    datastructures::TimeLimit* time_limit = java::narrow<datastructures::TimeLimit*>(new datastructures::TimeLimit(this->CHECK_FORCED_TRACE_TIME_LIMIT));
    geometry::planar::Point* ok_point = java::narrow<geometry::planar::Point*>(board->insert_forced_trace_segment(java::narrow<geometry::planar::Point*>(p_from_corner), java::narrow<geometry::planar::Point*>(p_to_corner), java::fr_num(neck_down_halfwidth), java::fr_num(this->layer), this->net_no_arr, java::fr_num(this->clearance_class), java::fr_num(this->max_shove_trace_recursion_depth), java::fr_num(this->max_shove_via_recursion_depth), java::fr_num(this->max_spring_over_recursion_depth), java::fr_num(this->trace_tidy_width), java::fr_num(this->pull_tight_accuracy), java::fr_num(!this->is_stitch_mode), java::narrow<datastructures::TimeLimit*>(time_limit)));
    return java::narrow<geometry::planar::Point*>(ok_point);
}

Route_TargetPoint::Route_TargetPoint(geometry::planar::FloatPoint* p_location, board::Item* p_item) {
    (java::fr_assign(this->location, p_location));
    (java::fr_assign(this->item, p_item));
}

Route_SwapPinInfo::Route_SwapPinInfo(interactive::Route* p_this$0, board::Pin* p_pin) : this$0(p_this$0) {
    (java::fr_assign(this->pin, p_pin));
    (java::fr_assign(this->incomplete, nullptr));
    if ((p_pin->is_connected() || (!java::fr_eq(p_pin->net_count(), 1)))) {
        return;
    }
    geometry::planar::FloatPoint* pin_center = java::narrow<geometry::planar::FloatPoint*>(p_pin->get_center()->to_float());
    double min_dist = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* nearest_point = nullptr;
    java::util::Collection<board::Item*>* net_items = java::narrow<java::util::Collection<board::Item*>*>(this$0->board->get_connectable_items(p_pin->get_net_no(0)));
    for (auto* fr_fe_curr_item : java::iterate(net_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::fr_eq(curr_item, this->pin) || !(java::narrow<board::DrillItem*>(curr_item) != nullptr))) {
            continue;
        }
        geometry::planar::FloatPoint* curr_point = java::narrow<geometry::planar::FloatPoint*>(java::narrow<board::DrillItem*>(curr_item)->get_center()->to_float());
        double curr_dist = java::fr_num(pin_center->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_point)));
        if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
            (java::fr_assign(min_dist, curr_dist));
            (java::fr_assign(nearest_point, curr_point));
        }
    }
    }
    if ((!java::fr_eq(nearest_point, nullptr))) {
        (java::fr_assign(this->incomplete, new geometry::planar::FloatLine(pin_center, nearest_point)));
    }
}

int32_t Route_SwapPinInfo::compareTo(interactive::Route_SwapPinInfo* p_other) {
    return java::fr_num(this->pin->compareTo(p_other->pin));
}
}
