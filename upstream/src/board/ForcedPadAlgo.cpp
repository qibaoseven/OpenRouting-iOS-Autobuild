#include "board/ForcedPadAlgo.h"
#include <memory>
#include "board/fr_package.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
ForcedPadAlgo::ForcedPadAlgo(board::RoutingBoard* p_board) {
    (java::fr_assign(this->board, p_board));
}

board::ForcedPadAlgo_CheckDrillResult* ForcedPadAlgo::check_forced_pad(geometry::planar::TileShape* p_pad_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_copper_sharing_allowed, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, bool p_check_only_front, datastructures::TimeLimit* p_time_limit) {
    if (!p_pad_shape->is_contained_in(board->get_bounding_box())) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_outline()));
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(p_pad_shape, p_layer, p_net_no_arr, p_cl_type, p_from_side, this->board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_pad_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    if ((!java::fr_eq(p_ignore_items, nullptr))) {
        obstacles->removeAll(p_ignore_items);
    }
    bool obstacles_shovable = java::fr_num(shape_entries->store_items(obstacles, java::fr_num(true), java::fr_num(p_copper_sharing_allowed)));
    if (!obstacles_shovable) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    for (auto* fr_fe_curr_shove_via : java::iterate(shape_entries->shove_via_list)) {
        board::Via* curr_shove_via = java::narrow<board::Via*>(fr_fe_curr_shove_via);
{
        if ((java::fr_cmp(p_max_via_recursion_depth, 0) <= 0)) {
            this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(curr_shove_via));
            return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
        }
        java::Array<geometry::planar::IntPoint*> new_via_center = board::MoveDrillItemAlgo::try_shove_via_points(java::narrow<geometry::planar::TileShape*>(p_pad_shape), java::fr_num(p_layer), java::narrow<board::Via*>(curr_shove_via), java::fr_num(p_cl_type), java::fr_num(false), java::narrow<board::RoutingBoard*>(this->board));
        if ((java::fr_cmp(new_via_center.length, 0) <= 0)) {
            this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(curr_shove_via));
            return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
        }
        geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(new_via_center[0]->difference_by(curr_shove_via->get_center()));
        struct DropDelta {
            geometry::planar::Vector* vector;
            ~DropDelta() { if (vector != geometry::planar::Vector::ZERO) delete vector; }
        } drop_delta{delta};
        std::unique_ptr<java::util::Collection<board::Item*>> ignore_items(new java::util::LinkedList<board::Item*>());
        if (!board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(curr_shove_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(p_max_recursion_depth), java::fr_num((p_max_via_recursion_depth - 1)), ignore_items.get(), java::narrow<board::RoutingBoard*>(this->board), java::narrow<datastructures::TimeLimit*>(p_time_limit))) {
            return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
        }
    }
    }
    board::ForcedPadAlgo_CheckDrillResult* result = java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::DRILLABLE);
    if (p_copper_sharing_allowed) {
        for (auto* fr_fe_curr_obstacle : java::iterate(obstacles)) {
            board::Item* curr_obstacle = java::narrow<board::Item*>(fr_fe_curr_obstacle);
{
            if ((java::narrow<board::Pin*>(curr_obstacle) != nullptr)) {
                (java::fr_assign(result, board::ForcedPadAlgo_CheckDrillResult::DRILLABLE_WITH_ATTACH_SMD));
                break;
            }
        }
        }
    }
    int32_t trace_piece_count = java::fr_num(shape_entries->substitute_trace_count());
    if (java::fr_eq(trace_piece_count, 0)) {
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(result);
    }
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    if ((java::fr_cmp(shape_entries->stack_depth(), 1) > 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    board::ShoveTraceAlgo* shove_trace_algo = java::narrow<board::ShoveTraceAlgo*>(new board::ShoveTraceAlgo(this->board));
    std::unique_ptr<board::ShoveTraceAlgo> shove_trace_algo_owner(shove_trace_algo);
    bool is_orthogonal_mode = java::fr_num((java::narrow<geometry::planar::IntBox*>(p_pad_shape) != nullptr));
    for (; ; ) {
        board::PolylineTrace* curr_substitute_trace = java::narrow<board::PolylineTrace*>(shape_entries->next_substitute_trace_piece());
        if (java::fr_eq(curr_substitute_trace, nullptr)) {
            break;
        }
        std::unique_ptr<board::PolylineTrace, void (*)(board::PolylineTrace*)> substitute_owner(curr_substitute_trace, &board::ShapeTraceEntries::discard_substitute_trace_piece);
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->tile_shape_count()) < 0); ++i) {
            geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(curr_substitute_trace->polyline()->arr[(i + 1)]);
            geometry::planar::Direction* curr_dir = java::narrow<geometry::planar::Direction*>(curr_line->direction());
            bool is_in_front;
            if (p_check_only_front) {
                (java::fr_assign(is_in_front, this->in_front_of_pad(java::narrow<geometry::planar::Line*>(curr_line), java::narrow<geometry::planar::TileShape*>(p_pad_shape), java::fr_num(p_from_side->no), java::fr_num(curr_substitute_trace->get_half_width()), java::fr_num(true))));
            } else {
                (java::fr_assign(is_in_front, true));
            }
            if (is_in_front) {
                board::CalcShapeAndFromSide* curr = java::narrow<board::CalcShapeAndFromSide*>(new board::CalcShapeAndFromSide(curr_substitute_trace, i, is_orthogonal_mode, true));
                std::unique_ptr<board::CalcShapeAndFromSide> curr_owner(curr);
                if (!shove_trace_algo->check(java::narrow<geometry::planar::TileShape*>(curr->shape), java::narrow<board::CalcFromSide*>(curr->from_side), java::narrow<geometry::planar::Direction*>(curr_dir), java::fr_num(p_layer), curr_substitute_trace->net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num((p_max_recursion_depth - 1)), java::fr_num(p_max_via_recursion_depth), java::fr_num(0), java::narrow<datastructures::TimeLimit*>(p_time_limit))) {
                    return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
                }
            }
        }
    }
    return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(result);
}

bool ForcedPadAlgo::forced_pad(geometry::planar::TileShape* p_pad_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_copper_sharing_allowed, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth) {
    if (p_pad_shape->is_empty()) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x6f\x76\x65\x54\x72\x61\x63\x65\x41\x75\x78\x2e\x66\x6f\x72\x63\x65\x64\x5f\x70\x61\x64\x3a\x20\x70\x5f\x70\x61\x64\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 46));
        return java::fr_num(true);
    }
    if (!p_pad_shape->is_contained_in(board->get_bounding_box())) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_outline()));
        return java::fr_num(false);
    }
    if (!board::MoveDrillItemAlgo::shove_vias(java::narrow<geometry::planar::TileShape*>(p_pad_shape), java::narrow<board::CalcFromSide*>(p_from_side), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type), p_ignore_items, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(false), java::narrow<board::RoutingBoard*>(this->board))) {
        return java::fr_num(false);
    }
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(p_pad_shape, p_layer, p_net_no_arr, p_cl_type, p_from_side, this->board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_pad_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    if ((!java::fr_eq(p_ignore_items, nullptr))) {
        obstacles->removeAll(p_ignore_items);
    }
    bool obstacles_shovable = java::fr_num((shape_entries->store_items(obstacles, java::fr_num(true), java::fr_num(p_copper_sharing_allowed)) && shape_entries->shove_via_list->isEmpty()));
    if (!obstacles_shovable) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::fr_num(false);
    }
    int32_t trace_piece_count = java::fr_num(shape_entries->substitute_trace_count());
    if (java::fr_eq(trace_piece_count, 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::fr_num(false);
    }
    bool tails_exist_before = java::fr_num(board->contains_trace_tails(obstacles, p_net_no_arr));
    shape_entries->cutout_traces(obstacles);
    bool is_orthogonal_mode = java::fr_num((java::narrow<geometry::planar::IntBox*>(p_pad_shape) != nullptr));
    board::ShoveTraceAlgo* shove_trace_algo = java::narrow<board::ShoveTraceAlgo*>(new board::ShoveTraceAlgo(this->board));
    std::unique_ptr<board::ShoveTraceAlgo> shove_trace_algo_owner(shove_trace_algo);
    for (; ; ) {
        board::PolylineTrace* curr_substitute_trace = java::narrow<board::PolylineTrace*>(shape_entries->next_substitute_trace_piece());
        if (java::fr_eq(curr_substitute_trace, nullptr)) {
            break;
        }
        std::unique_ptr<board::PolylineTrace, void (*)(board::PolylineTrace*)> substitute_owner(curr_substitute_trace, &board::ShapeTraceEntries::discard_substitute_trace_piece);
        if (curr_substitute_trace->first_corner()->equals(curr_substitute_trace->last_corner())) {
            continue;
        }
        java::Array<int32_t> curr_net_no_arr = curr_substitute_trace->net_no_arr;
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->tile_shape_count()) < 0); ++i) {
            board::CalcShapeAndFromSide* curr = java::narrow<board::CalcShapeAndFromSide*>(new board::CalcShapeAndFromSide(curr_substitute_trace, i, is_orthogonal_mode, false));
            std::unique_ptr<board::CalcShapeAndFromSide> curr_owner(curr);
            if (!shove_trace_algo->insert(java::narrow<geometry::planar::TileShape*>(curr->shape), java::narrow<board::CalcFromSide*>(curr->from_side), java::fr_num(p_layer), curr_net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), p_ignore_items, java::fr_num((p_max_recursion_depth - 1)), java::fr_num(p_max_via_recursion_depth), java::fr_num(0))) {
                return java::fr_num(false);
            }
        }
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->corner_count()) < 0); ++i) {
            board->join_changed_area(java::narrow<geometry::planar::FloatPoint*>(curr_substitute_trace->polyline()->corner_approx(java::fr_num(i))), java::fr_num(p_layer));
        }
        java::Array<geometry::planar::Point*> end_corners = nullptr;
        if (!tails_exist_before) {
            (java::fr_assign(end_corners, java::Array<geometry::planar::Point*>(2)));
            (java::fr_assign(end_corners[0], curr_substitute_trace->first_corner()));
            (java::fr_assign(end_corners[1], curr_substitute_trace->last_corner()));
        }
        board->insert_item(java::narrow<board::Item*>(curr_substitute_trace));
        substitute_owner.release();
        geometry::planar::IntOctagon* opt_area = nullptr;
        if ((!java::fr_eq(board->changed_area, nullptr))) {
            (java::fr_assign(opt_area, this->board->changed_area->get_area(java::fr_num(p_layer))));
        } else {
            (java::fr_assign(opt_area, nullptr));
        }
        curr_substitute_trace->normalize(java::narrow<geometry::planar::IntOctagon*>(opt_area));
        if (!tails_exist_before) {
            for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
                board::Trace* tail = java::narrow<board::Trace*>(board->get_trace_tail(java::narrow<geometry::planar::Point*>(end_corners[i]), java::fr_num(p_layer), curr_net_no_arr));
                if ((!java::fr_eq(tail, nullptr))) {
                    board->remove_items(tail->get_connection_items(java::narrow<board::Item_StopConnectionOption*>(board::Item_StopConnectionOption::VIA)), java::fr_num(false));
                    for (auto fr_fe_curr_net_no : java::iterate(curr_net_no_arr)) {
                        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
                        board->combine_traces(java::fr_num(curr_net_no));
                    }
                    }
                }
            }
        }
    }
    return java::fr_num(true);
}

board::CalcFromSide* ForcedPadAlgo::calc_from_side(geometry::planar::TileShape* p_shape, geometry::planar::Point* p_shape_center, int32_t p_layer, int32_t p_offset, int32_t p_cl_class) {
    java::Array<int32_t> empty_arr = java::Array<int32_t>(0);
    geometry::planar::TileShape* offset_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(p_shape->offset(p_offset)));
    for (int32_t i = 0; (java::fr_cmp(i, offset_shape->border_line_count()) < 0); ++i) {
        geometry::planar::TileShape* check_shape = java::narrow<geometry::planar::TileShape*>(this->calc_check_chape_for_from_side(java::narrow<geometry::planar::TileShape*>(p_shape), java::narrow<geometry::planar::Point*>(p_shape_center), java::narrow<geometry::planar::Line*>(offset_shape->border_line(java::fr_num(i)))));
        if (board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(check_shape), java::fr_num(p_layer), empty_arr, java::fr_num(p_cl_class), nullptr)) {
            return java::narrow<board::CalcFromSide*>(new board::CalcFromSide(i, nullptr));
        }
    }
    for (int32_t i = 0; (java::fr_cmp(i, offset_shape->border_line_count()) < 0); ++i) {
        geometry::planar::TileShape* check_shape = java::narrow<geometry::planar::TileShape*>(this->calc_check_chape_for_from_side(java::narrow<geometry::planar::TileShape*>(p_shape), java::narrow<geometry::planar::Point*>(p_shape_center), java::narrow<geometry::planar::Line*>(offset_shape->border_line(java::fr_num(i)))));
        if (board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(check_shape), java::fr_num(p_layer), empty_arr, java::fr_num(0), nullptr)) {
            return java::narrow<board::CalcFromSide*>(new board::CalcFromSide(i, nullptr));
        }
    }
    return java::narrow<board::CalcFromSide*>(board::CalcFromSide::NOT_CALCULATED);
}

geometry::planar::TileShape* ForcedPadAlgo::calc_check_chape_for_from_side(geometry::planar::TileShape* p_shape, geometry::planar::Point* p_shape_center, geometry::planar::Line* p_border_line) {
    geometry::planar::FloatPoint* shape_center = java::narrow<geometry::planar::FloatPoint*>(p_shape_center->to_float());
    geometry::planar::FloatPoint* offset_projection = java::narrow<geometry::planar::FloatPoint*>(shape_center->projection_approx(java::narrow<geometry::planar::Line*>(p_border_line)));
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(3);
    geometry::planar::Direction* curr_dir = java::narrow<geometry::planar::Direction*>(p_border_line->direction());
    (java::fr_assign(line_arr[0], new geometry::planar::Line(p_shape_center, curr_dir)));
    (java::fr_assign(line_arr[1], new geometry::planar::Line(p_shape_center, curr_dir->turn_45_degree(java::fr_num(2)))));
    (java::fr_assign(line_arr[2], new geometry::planar::Line(offset_projection->round(), curr_dir)));
    geometry::planar::Polyline* check_line = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
    return java::narrow<geometry::planar::TileShape*>(check_line->offset_shape(java::fr_num(1), java::fr_num(0)));
}

bool ForcedPadAlgo::in_front_of_pad(geometry::planar::Line* p_line, geometry::planar::TileShape* p_pad_shape, int32_t p_from_side, int32_t p_width, bool p_with_sides) {
    if (!p_pad_shape->is_IntOctagon()) {
        return java::fr_num(true);
    }
    geometry::planar::IntOctagon* pad_octagon = java::narrow<geometry::planar::IntOctagon*>(p_pad_shape->bounding_octagon());
    if (!((java::narrow<geometry::planar::IntPoint*>(p_line->a) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(p_line->b) != nullptr))) {
        return java::fr_num(true);
    }
    geometry::planar::IntPoint* line_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_line->a));
    geometry::planar::IntPoint* line_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_line->b));
    double diag_width = java::fr_num((p_width * java::lang::Math::sqrt(2)));
    bool result;
    {
      auto __fr_sw = (p_from_side);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) || (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)) || (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->x)), (pad_octagon->urx + diag_width)) >= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)) || ((java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)))));
    }
            }
        break;
      case 1: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) || (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)) || (java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0)) || ((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)))));
    }
            }
        break;
      case 2: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) || (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)) || (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0)) || ((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)))));
    }
            }
        break;
      case 3: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) || (java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0)) || (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0)) || ((java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)))));
    }
            }
        break;
      case 4: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) || (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0)) || (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0)) || ((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->lx - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0)))));
    }
            }
        break;
      case 5: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) || (java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0)) || (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)) || ((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->llx - diag_width)) <= 0)))));
    }
            }
        break;
      case 6: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0) || (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)) || (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->ly - p_width)) <= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0)) || ((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)))));
    }
            }
        break;
      case 7: {
    (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::min(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) || (java::fr_cmp(java::lang::Math::min((line_a->x + line_a->y), (line_b->x + line_b->y)), (pad_octagon->urx + diag_width)) >= 0)) || (java::fr_cmp(java::lang::Math::min(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0))));
    if ((p_with_sides && !result)) {
        (java::fr_assign(result, (((java::fr_cmp(java::lang::Math::max(line_a->y, line_b->y), (pad_octagon->uy + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::max((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->ulx - diag_width)) <= 0)) || ((java::fr_cmp(java::lang::Math::max(line_a->x, line_b->x), (pad_octagon->rx + p_width)) >= 0) && (java::fr_cmp(java::lang::Math::min((line_a->x - line_a->y), (line_b->x - line_b->y)), (pad_octagon->lrx + diag_width)) >= 0)))));
    }
            }
        break;
      default: {
{
        java::lang::System::out.println(QString::fromUtf8("\x46\x6f\x72\x63\x65\x64\x50\x61\x64\x41\x6c\x67\x6f\x2e\x69\x6e\x5f\x66\x72\x6f\x6e\x74\x5f\x6f\x66\x5f\x70\x61\x64\x3a\x20\x70\x5f\x66\x72\x6f\x6d\x5f\x73\x69\x64\x65\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 55));
        (java::fr_assign(result, true));
    }
            }
        break;
      }
    }
    return java::fr_num(result);
}

ForcedPadAlgo_CheckDrillResult::ForcedPadAlgo_CheckDrillResult(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::ForcedPadAlgo_CheckDrillResult* ForcedPadAlgo_CheckDrillResult::DRILLABLE = new ForcedPadAlgo_CheckDrillResult(QString::fromUtf8("DRILLABLE"), 0);

board::ForcedPadAlgo_CheckDrillResult* ForcedPadAlgo_CheckDrillResult::DRILLABLE_WITH_ATTACH_SMD = new ForcedPadAlgo_CheckDrillResult(QString::fromUtf8("DRILLABLE_WITH_ATTACH_SMD"), 1);

board::ForcedPadAlgo_CheckDrillResult* ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE = new ForcedPadAlgo_CheckDrillResult(QString::fromUtf8("NOT_DRILLABLE"), 2);

java::Array<board::ForcedPadAlgo_CheckDrillResult*> ForcedPadAlgo_CheckDrillResult::values() {
    java::Array<board::ForcedPadAlgo_CheckDrillResult*> a(3);
    a[0] = DRILLABLE;
    a[1] = DRILLABLE_WITH_ATTACH_SMD;
    a[2] = NOT_DRILLABLE;
    return a;
}
}
