#include "board/PullTightAlgo.h"
#include "autoroute/BumpArena.h"
#include "board/DrillItem.h"
#include "board/Pin.h"
#include "board/Via.h"
#include "board/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/TmpObjects.h"

#include <algorithm>
#include <memory>
#include <vector>
#include "geometry/planar/Line.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/Signum.h"
#include "datastructures/Stoppable.h"
#include "datastructures/TimeLimit.h"
#include "autoroute/AutorouteControl.h"
#include "autoroute/AutorouteControl.h"
#include "autoroute/AutorouteControl.h"
#include "datastructures/Signum.h"
#include "datastructures/TimeLimit.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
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
#include "geometry/planar/TmpObjects.h"

#include <memory>

namespace board {
PullTightAlgo::PullTightAlgo(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) {
    (java::fr_assign(this->board, p_board));
    (java::fr_assign(this->only_net_no_arr, p_only_net_no_arr));
    (java::fr_assign(this->stoppable_thread, p_stoppable_thread));
    if ((java::fr_cmp(p_time_limit, 0) > 0)) {
        (java::fr_assign(this->time_limit, new datastructures::TimeLimit(p_time_limit)));
    } else {
        (java::fr_assign(this->time_limit, nullptr));
    }
    (java::fr_assign(this->keep_point, p_keep_point));
    (java::fr_assign(this->keep_point_layer, p_keep_point_layer));
}

board::PullTightAlgo* PullTightAlgo::get_instance(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_min_translate_dist, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) {
    board::PullTightAlgo* result = nullptr;
    board::AngleRestriction* angle_restriction = java::narrow<board::AngleRestriction*>(p_board->rules->get_trace_angle_restriction());
    if (java::fr_eq(angle_restriction, board::AngleRestriction::NINETY_DEGREE)) {
        (java::fr_assign(result, new board::PullTightAlgo90(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer)));
    } else     if (java::fr_eq(angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE)) {
        (java::fr_assign(result, new board::PullTightAlgo45(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer)));
    } else {
        (java::fr_assign(result, new board::PullTightAlgoAnyAngle(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer)));
    }
    (java::fr_assign(result->curr_clip_shape, p_clip_shape));
    (java::fr_assign(result->min_translate_dist, java::lang::Math::max(p_min_translate_dist, 100)));
    return java::narrow<board::PullTightAlgo*>(result);
}

void PullTightAlgo::opt_changed_area(java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr) {
    if (java::fr_eq(board->changed_area, nullptr)) {
        return;
    }
    bool something_changed = java::fr_num(true);
    while (something_changed) {
            (java::fr_assign(something_changed, false));
            for (int32_t i = 0; (java::fr_cmp(i, board->get_layer_count()) < 0); ++i) {
                geometry::planar::IntOctagon* changed_region = java::narrow<geometry::planar::IntOctagon*>(this->board->changed_area->get_area(java::fr_num(i)));
                if (changed_region->is_empty()) {
                    continue;
                }
                this->board->changed_area->set_empty(java::fr_num(i));
                board->join_graphics_update_box(java::narrow<geometry::planar::IntBox*>(changed_region->bounding_box()));
                double changed_area_offset = java::fr_num((1.5 * (this->board->rules->clearance_matrix->max_value(java::fr_num(i)) + (2 * this->board->rules->get_max_trace_half_width()))));
                (java::fr_assign(changed_region, changed_region->enlarge(java::fr_num(changed_area_offset))));
                java::util::Collection<board::SearchTreeObject*>* items = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(changed_region), java::fr_num(i)));
                java::util::Iterator<board::SearchTreeObject*>* it = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(items->iterator());
                while (it->hasNext()) {
                        if (this->is_stop_requested()) {
                            return;
                        }
                        board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
                        if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                            board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_ob));
                            if (curr_trace->pull_tight(java::narrow<board::PullTightAlgo*>(this))) {
                                (java::fr_assign(something_changed, true));
                                if (this->split_traces_at_keep_point()) {
                                    break;
                                }
                            } else                             if (this->smoothen_end_corners_at_trace_1(java::narrow<board::PolylineTrace*>(curr_trace))) {
                                (java::fr_assign(something_changed, true));
                                break;
                            }
                        } else                         if (((java::narrow<board::Via*>(curr_ob) != nullptr) && (!java::fr_eq(p_trace_cost_arr, nullptr)))) {
                            if (board::OptViaAlgo::opt_via_location(java::narrow<board::RoutingBoard*>(this->board), java::narrow<board::Via*>(java::narrow<board::Via*>(curr_ob)), p_trace_cost_arr, java::fr_num(this->min_translate_dist), java::fr_num(10))) {
                                (java::fr_assign(something_changed, true));
                            }
                        }
                    }
            }
        }
}

geometry::planar::Polyline* PullTightAlgo::pull_tight(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::TreeSet<board::Pin*>* p_contact_pins) {
    (java::fr_assign(this->curr_layer, p_layer));
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    (java::fr_assign(this->curr_half_width, (p_half_width + search_tree->clearance_compensation_value(java::fr_num(p_cl_type), java::fr_num(p_layer)))));
    (java::fr_assign(this->curr_net_no_arr, p_net_no_arr));
    (java::fr_assign(this->curr_cl_type, p_cl_type));
    (java::fr_assign(this->contact_pins, p_contact_pins));
    return java::narrow<geometry::planar::Polyline*>(this->pull_tight(java::narrow<geometry::planar::Polyline*>(p_polyline)));
}

bool PullTightAlgo::is_stop_requested() {
    if (((!java::fr_eq(this->stoppable_thread, nullptr)) && this->stoppable_thread->is_stop_requested())) {
        return java::fr_num(true);
    }
    if (java::fr_eq(this->time_limit, nullptr)) {
        return java::fr_num(false);
    }
    bool time_limit_exceeded = java::fr_num(this->time_limit->limit_exceeded());
    if ((time_limit_exceeded && (java::fr_cmp(this->board->get_test_level()->ordinal(), board::TestLevel::CRITICAL_DEBUGGING_OUTPUT->ordinal()) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x75\x6c\x6c\x54\x69\x67\x68\x74\x41\x6c\x67\x6f\x2e\x69\x73\x5f\x73\x74\x6f\x70\x5f\x72\x65\x71\x75\x65\x73\x74\x65\x64\x3a\x20\x74\x69\x6d\x65\x20\x6c\x69\x6d\x69\x74\x20\x65\x78\x63\x65\x65\x64\x65\x64", 52));
    }
    return java::fr_num(time_limit_exceeded);
}

geometry::planar::Polyline* PullTightAlgo::reposition_lines(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 5) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    for (int32_t i = 2; (java::fr_cmp(i, (p_polyline->arr.length - 2)) < 0); ++i) {
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(p_polyline->arr, java::fr_num(i)));
        if ((!java::fr_eq(new_line, nullptr))) {
            java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(p_polyline->arr.length);
            java::arraycopy(p_polyline->arr, 0, line_arr, 0, line_arr.length);
            (java::fr_assign(line_arr[i], new_line));
            geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
            return java::narrow<geometry::planar::Polyline*>(this->skip_segments_of_length_0(java::narrow<geometry::planar::Polyline*>(result)));
        }
    }
    return java::narrow<geometry::planar::Polyline*>(p_polyline);
}

geometry::planar::Line* PullTightAlgo::reposition_line(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_no) {
    autoroute::ScratchScope scratch_scope(false);
    if ((java::fr_cmp((p_line_arr.length - p_no), 3) < 0)) {
        return nullptr;
    }
    if ((!java::fr_eq(this->curr_clip_shape, nullptr))) {
        for (int32_t i = -1; (java::fr_cmp(i, 1) < 0); ++i) {
            std::unique_ptr<geometry::planar::Point> curr_corner(p_line_arr[(p_no + i)]->intersection(java::narrow<geometry::planar::Line*>(p_line_arr[((p_no + i) + 1)])));
            if (curr_clip_shape->is_outside(curr_corner.get())) {
                return nullptr;
            }
        }
    }
    geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(p_line_arr[p_no]);
    geometry::planar::Point* prev_corner = java::narrow<geometry::planar::Point*>(p_line_arr[(p_no - 2)]->intersection(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no - 1)])));
    geometry::planar::Point* next_corner = java::narrow<geometry::planar::Point*>(p_line_arr[(p_no + 1)]->intersection(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 2)])));
    geometry::planar::Line* new_line = nullptr;
    // Line::get_instance(nearest_point, ...) keeps its corner as the start point of the result.
    struct DropCorners {
        geometry::planar::Point* prev;
        geometry::planar::Point* next;
        geometry::planar::Line*& result;
        ~DropCorners()
        {
            for (geometry::planar::Point* p : { prev, next }) {
                if (result == nullptr || result->a != p)
                    delete p;
            }
        }
    } drop_corners{prev_corner, next_corner, new_line};
    double prev_dist = java::fr_num(translate_line->signed_distance(std::unique_ptr<geometry::planar::FloatPoint>(prev_corner->to_float()).get()));
    double next_dist = java::fr_num(translate_line->signed_distance(std::unique_ptr<geometry::planar::FloatPoint>(next_corner->to_float()).get()));
    if ((!java::fr_eq(datastructures::Signum::of(java::fr_num(prev_dist)), datastructures::Signum::of(java::fr_num(next_dist))))) {
        return nullptr;
    }
    geometry::planar::Point* nearest_point = nullptr;
    double max_translate_dist;
    if ((java::fr_cmp(java::lang::Math::abs(prev_dist), java::lang::Math::abs(next_dist)) < 0)) {
        (java::fr_assign(nearest_point, prev_corner));
        (java::fr_assign(max_translate_dist, prev_dist));
    } else {
        (java::fr_assign(nearest_point, next_corner));
        (java::fr_assign(max_translate_dist, next_dist));
    }
    double translate_dist = java::fr_num(max_translate_dist);
    double delta_dist = java::fr_num(max_translate_dist);
    geometry::planar::Side* side_of_nearest_point = java::narrow<geometry::planar::Side*>(translate_line->side_of(nearest_point));
    int32_t sign = java::fr_num(datastructures::Signum::as_int(java::fr_num(max_translate_dist)));
    java::Array<geometry::planar::Line*> check_lines = java::Array<geometry::planar::Line*>(3);
    (java::fr_assign(check_lines[0], p_line_arr[(p_no - 1)]));
    (java::fr_assign(check_lines[1], nullptr));
    (java::fr_assign(check_lines[2], p_line_arr[(p_no + 1)]));
    bool first_time = java::fr_num(true);
    bool check_shared_a = false;
    bool new_line_shared_a = false;
    auto drop_probe = [](geometry::planar::Line* line, bool shared_a) {
        if (line == nullptr)
            return;
        if (!shared_a)
            delete line->a;
        delete line->b;
        delete line->dir;
        delete line;
    };
    while ((first_time || (java::fr_cmp(java::lang::Math::abs(delta_dist), this->min_translate_dist) > 0))) {
            bool check_ok = java::fr_num(false);
            geometry::planar::Line* prev_check = check_lines[1];
            bool prev_shared = check_shared_a;
            if ((first_time && (java::narrow<geometry::planar::IntPoint*>(nearest_point) != nullptr))) {
                (java::fr_assign(check_lines[1], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(nearest_point), java::narrow<geometry::planar::Direction*>(translate_line->direction()))));
                check_shared_a = true;
            } else {
                (java::fr_assign(check_lines[1], translate_line->translate(java::fr_num(-translate_dist))));
                check_shared_a = false;
            }
            if (prev_check != new_line)
                drop_probe(prev_check, prev_shared);
            if (check_lines[1]->equals(translate_line)) {
                if (check_lines[1] != new_line)
                    drop_probe(check_lines[1], check_shared_a);
                return nullptr;
            }
            geometry::planar::Side* new_line_side_of_nearest_point = java::narrow<geometry::planar::Side*>(check_lines[1]->side_of(nearest_point));
            if (((!java::fr_eq(new_line_side_of_nearest_point, side_of_nearest_point)) && (!java::fr_eq(new_line_side_of_nearest_point, geometry::planar::Side::COLLINEAR)))) {
                double shorten_value = java::fr_num((sign * 0.5));
                (max_translate_dist -= shorten_value);
                (translate_dist -= shorten_value);
                (delta_dist -= shorten_value);
                continue;
            }
            geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(check_lines));
            if (java::fr_eq(tmp->arr.length, 3)) {
                geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(this->curr_half_width), java::fr_num(0)));
                (java::fr_assign(check_ok, board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(this->curr_layer), this->curr_net_no_arr, java::fr_num(this->curr_cl_type), this->contact_pins)));
                geometry::planar::free_offset_shape(shape_to_check);
            }
            // The polyline keeps check_lines or replaces them by opposite() copies sharing a and b.
            for (int32_t k = 0; k < tmp->arr.length; ++k) {
                geometry::planar::Line* curr = tmp->arr[k];
                if (curr != check_lines[0] && curr != check_lines[1] && curr != check_lines[2]) {
                    delete curr->dir;
                    delete curr;
                }
            }
            geometry::planar::free_polyline_shell(tmp);
            (delta_dist /= 2);
            if (check_ok) {
                if (new_line != nullptr && new_line != check_lines[1])
                    drop_probe(new_line, new_line_shared_a);
                (java::fr_assign(new_line, check_lines[1]));
                new_line_shared_a = check_shared_a;
                if (first_time) {
                    break;
                }
                (translate_dist += delta_dist);
            } else {
                (translate_dist -= delta_dist);
            }
            (java::fr_assign(first_time, false));
        }
    if (check_lines[1] != new_line)
        drop_probe(check_lines[1], check_shared_a);
    if (((!java::fr_eq(new_line, nullptr)) && (!java::fr_eq(board->changed_area, nullptr)))) {
        auto join_intersection = [&](geometry::planar::Line* p_1, geometry::planar::Line* p_2) {
            std::unique_ptr<geometry::planar::FloatPoint> corner(p_1->intersection_approx(p_2));
            this->board->changed_area->join(corner.get(), this->curr_layer);
        };
        join_intersection(check_lines[0], new_line);
        join_intersection(check_lines[2], new_line);
        join_intersection(p_line_arr[(p_no - 1)], p_line_arr[p_no]);
        join_intersection(p_line_arr[p_no], p_line_arr[(p_no + 1)]);
    }
    if (new_line != nullptr && autoroute::BumpArena::scratch_contains(new_line)) {
        autoroute::BumpArena::suspend_scratch();
        new_line = new geometry::planar::Line(new_line->a, new_line->b);
        autoroute::BumpArena::resume_scratch();
    }
    return java::narrow<geometry::planar::Line*>(new_line);
}

geometry::planar::Polyline* PullTightAlgo::skip_segments_of_length_0(geometry::planar::Polyline* p_polyline) {
    bool polyline_changed = java::fr_num(false);
    geometry::planar::Polyline* curr_polyline = java::narrow<geometry::planar::Polyline*>(p_polyline);
    for (int32_t i = 1; (java::fr_cmp(i, (curr_polyline->arr.length - 1)) < 0); ++i) {
        bool try_skip;
        if ((java::fr_eq(i, 1) || java::fr_eq(i, (curr_polyline->arr.length - 2)))) {
            geometry::planar::Point* prev_corner = java::narrow<geometry::planar::Point*>(curr_polyline->corner(java::fr_num((i - 1))));
            geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(curr_polyline->corner(java::fr_num(i)));
            (java::fr_assign(try_skip, curr_corner->equals(prev_corner)));
        } else {
            geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(curr_polyline->corner_approx(java::fr_num((i - 1))));
            geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(curr_polyline->corner_approx(java::fr_num(i)));
            (java::fr_assign(try_skip, (java::fr_cmp(curr_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(prev_corner)), this->c_min_corner_dist_square) < 0)));
        }
        if (try_skip) {
            java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>((curr_polyline->arr.length - 1));
            java::arraycopy(curr_polyline->arr, 0, curr_lines, 0, i);
            java::arraycopy(curr_polyline->arr, (i + 1), curr_lines, i, (curr_lines.length - i));
            geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
            bool check_ok = java::fr_num(java::fr_eq(tmp->arr.length, curr_lines.length));
            if ((check_ok && !curr_polyline->arr[i]->is_multiple_of_45_degree())) {
                if ((java::fr_cmp(i, 1) > 0)) {
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(this->curr_half_width), java::fr_num((i - 2))));
                    (java::fr_assign(check_ok, board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(this->curr_layer), this->curr_net_no_arr, java::fr_num(this->curr_cl_type), this->contact_pins)));
                    geometry::planar::free_offset_shape(shape_to_check);
                }
                if ((check_ok && (java::fr_cmp(i, (curr_polyline->arr.length - 2)) < 0))) {
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(this->curr_half_width), java::fr_num((i - 1))));
                    (java::fr_assign(check_ok, board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(this->curr_layer), this->curr_net_no_arr, java::fr_num(this->curr_cl_type), this->contact_pins)));
                    geometry::planar::free_offset_shape(shape_to_check);
                }
            }
            if (check_ok) {
                (java::fr_assign(polyline_changed, true));
                if (curr_polyline != p_polyline)
                    geometry::planar::free_unkept_polyline(curr_polyline, tmp, p_polyline);
                (java::fr_assign(curr_polyline, tmp));
                --i;
            } else {
                geometry::planar::free_unkept_polyline(tmp, curr_polyline, p_polyline);
            }
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    return java::narrow<geometry::planar::Polyline*>(curr_polyline);
}

bool PullTightAlgo::smoothen_end_corners_at_trace(board::PolylineTrace* p_trace) {
    (java::fr_assign(this->curr_layer, p_trace->get_layer()));
    (java::fr_assign(this->curr_half_width, p_trace->get_half_width()));
    (java::fr_assign(this->curr_net_no_arr, p_trace->net_no_arr));
    (java::fr_assign(this->curr_cl_type, p_trace->clearance_class_no()));
    return java::fr_num(this->smoothen_end_corners_at_trace_1(java::narrow<board::PolylineTrace*>(p_trace)));
}

bool PullTightAlgo::smoothen_end_corners_at_trace_1(board::PolylineTrace* p_trace) {
    if (p_trace->is_shove_fixed()) {
        return java::fr_num(false);
    }
    java::util::TreeSet<board::Pin*>* saved_contact_pins = java::narrow<java::util::TreeSet<board::Pin*>*>(this->contact_pins);
    (java::fr_assign(this->contact_pins, nullptr));
    bool result = java::fr_num(false);
    bool connection_to_trace_improved = java::fr_num(true);
    board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(p_trace);
    while (connection_to_trace_improved) {
            (java::fr_assign(connection_to_trace_improved, false));
            geometry::planar::Polyline* adjusted_polyline = java::narrow<geometry::planar::Polyline*>(this->smoothen_end_corners_at_trace_2(java::narrow<board::PolylineTrace*>(curr_trace)));
            if ((!java::fr_eq(adjusted_polyline, nullptr))) {
                (java::fr_assign(result, true));
                (java::fr_assign(connection_to_trace_improved, true));
                int32_t trace_layer = java::fr_num(curr_trace->get_layer());
                int32_t curr_cl_class = java::fr_num(curr_trace->clearance_class_no());
                board::FixedState* curr_fixed_state = java::narrow<board::FixedState*>(curr_trace->get_fixed_state());
                board->remove_item(java::narrow<board::Item*>(curr_trace));
                (java::fr_assign(curr_trace, board->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(adjusted_polyline), java::fr_num(trace_layer), java::fr_num(this->curr_half_width), curr_trace->net_no_arr, java::fr_num(curr_cl_class), java::narrow<board::FixedState*>(curr_fixed_state))));
                for (auto fr_fe_curr_net_no : java::iterate(curr_trace->net_no_arr)) {
                    int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
                    board->split_traces(java::narrow<geometry::planar::Point*>(adjusted_polyline->first_corner()), java::fr_num(trace_layer), java::fr_num(curr_net_no));
                    board->split_traces(java::narrow<geometry::planar::Point*>(adjusted_polyline->last_corner()), java::fr_num(trace_layer), java::fr_num(curr_net_no));
                    board->normalize_traces(java::fr_num(curr_net_no));
                    if (this->split_traces_at_keep_point()) {
                        return java::fr_num(true);
                    }
                }
                }
            }
        }
    (java::fr_assign(this->contact_pins, saved_contact_pins));
    return java::fr_num(result);
}

bool PullTightAlgo::split_traces_at_keep_point() {
    if (java::fr_eq(this->keep_point, nullptr)) {
        return java::fr_num(false);
    }
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->board->pick_items(java::narrow<geometry::planar::Point*>(this->keep_point), java::fr_num(this->keep_point_layer), java::narrow<board::ItemSelectionFilter*>(filter)));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        java::Array<board::Trace*> split_pieces = java::narrow<board::Trace*>(curr_item)->split(this->keep_point);
        if ((!java::fr_eq(split_pieces, nullptr))) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

geometry::planar::Polyline* PullTightAlgo::smoothen_end_corners_at_trace_2(board::PolylineTrace* p_trace) {
    if ((java::fr_eq(p_trace, nullptr) || !p_trace->is_on_the_board())) {
        return nullptr;
    }
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(this->smoothen_start_corner_at_trace(java::narrow<board::PolylineTrace*>(p_trace)));
    if (java::fr_eq(result, nullptr)) {
        (java::fr_assign(result, this->smoothen_end_corner_at_trace(java::narrow<board::PolylineTrace*>(p_trace))));
        if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(board->changed_area, nullptr)))) {
            this->board->changed_area->join(result->corner_approx(java::fr_num((result->corner_count() - 1))), java::fr_num(this->curr_layer));
        }
    } else     if ((!java::fr_eq(board->changed_area, nullptr))) {
        this->board->changed_area->join(result->corner_approx(java::fr_num(0)), java::fr_num(this->curr_layer));
    }
    if ((!java::fr_eq(result, nullptr))) {
        (java::fr_assign(this->contact_pins, p_trace->touching_pins_at_end_corners()));
        (java::fr_assign(result, this->skip_segments_of_length_0(java::narrow<geometry::planar::Polyline*>(result))));
    }
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Polyline* PullTightAlgo::avoid_acid_traps(geometry::planar::Polyline* p_polyline) {
    if (true) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(p_polyline);
    board::ShoveTraceAlgo* shove_trace_algo = java::narrow<board::ShoveTraceAlgo*>(new board::ShoveTraceAlgo(this->board));
    geometry::planar::Polyline* new_polyline = java::narrow<geometry::planar::Polyline*>(shove_trace_algo->spring_over_obstacles(java::narrow<geometry::planar::Polyline*>(p_polyline), java::fr_num(this->curr_half_width), java::fr_num(this->curr_layer), this->curr_net_no_arr, java::fr_num(this->curr_cl_type), this->contact_pins));
    if (((!java::fr_eq(new_polyline, nullptr)) && (!java::fr_eq(new_polyline, p_polyline)))) {
        if (this->board->check_polyline_trace(java::narrow<geometry::planar::Polyline*>(new_polyline), java::fr_num(this->curr_layer), java::fr_num(this->curr_half_width), this->curr_net_no_arr, java::fr_num(this->curr_cl_type))) {
            (java::fr_assign(result, new_polyline));
        }
    }
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Polyline* PullTightAlgo::collapse_orthogonal_jogs(geometry::planar::Polyline* p_polyline) {
    if (p_polyline == nullptr || java::fr_cmp(p_polyline->corner_count(), 4) < 0 || this->board == nullptr)
        return p_polyline;
    struct Pt {
        int32_t x = 0;
        int32_t y = 0;
    };
    std::vector<Pt> pts;
    pts.reserve(static_cast<std::size_t>(p_polyline->corner_count()));
    for (int32_t i = 0; java::fr_cmp(i, p_polyline->corner_count()) < 0; ++i) {
        geometry::planar::IntPoint* ip = java::narrow<geometry::planar::IntPoint*>(p_polyline->corner(i));
        if (ip == nullptr)
            return p_polyline;
        if (!pts.empty() && pts.back().x == ip->x && pts.back().y == ip->y)
            continue;
        pts.push_back(Pt{ip->x, ip->y});
    }
    if (pts.size() < 4)
        return p_polyline;
    Pt keep_a = pts.front();
    Pt keep_b = pts.back();
    auto ortho = [](Pt a, Pt b) { return a.x == b.x || a.y == b.y; };
    auto perp = [](Pt a, Pt b, Pt c) {
        int64_t dx1 = static_cast<int64_t>(b.x) - a.x;
        int64_t dy1 = static_cast<int64_t>(b.y) - a.y;
        int64_t dx2 = static_cast<int64_t>(c.x) - b.x;
        int64_t dy2 = static_cast<int64_t>(c.y) - b.y;
        return dx1 * dx2 + dy1 * dy2 == 0 && (dx1 != 0 || dy1 != 0) && (dx2 != 0 || dy2 != 0);
    };
    auto crosses = [](Pt a, Pt b, Pt c, Pt d) {
        if ((a.x == c.x && a.y == c.y) || (a.x == d.x && a.y == d.y) || (b.x == c.x && b.y == c.y) || (b.x == d.x && b.y == d.y))
            return false;
        auto orient = [](Pt p, Pt q, Pt r) {
            int64_t v = static_cast<int64_t>(q.x - p.x) * (r.y - p.y) - static_cast<int64_t>(q.y - p.y) * (r.x - p.x);
            return (v > 0) - (v < 0);
        };
        return orient(a, b, c) != orient(a, b, d) && orient(c, d, a) != orient(c, d, b);
    };
    auto length_of = [](const std::vector<Pt>& path) {
        int64_t sum = 0;
        for (std::size_t i = 1; i < path.size(); ++i) {
            sum += std::abs(static_cast<int64_t>(path[i].x) - path[i - 1].x);
            sum += std::abs(static_cast<int64_t>(path[i].y) - path[i - 1].y);
        }
        return sum;
    };
    auto dedup = [&](std::vector<Pt>& path) {
        std::vector<Pt> slim;
        for (const Pt& p : path) {
            if (!slim.empty() && slim.back().x == p.x && slim.back().y == p.y)
                continue;
            if (slim.size() >= 2) {
                Pt a = slim[slim.size() - 2];
                Pt b = slim.back();
                if ((a.x == b.x && b.x == p.x) || (a.y == b.y && b.y == p.y)) {
                    slim.back() = p;
                    continue;
                }
            }
            slim.push_back(p);
        }
        path.swap(slim);
    };
    auto segment_clear = [&](Pt a, Pt b) {
        if (a.x == b.x && a.y == b.y)
            return true;
        int32_t half = this->curr_half_width;
        int32_t x0 = std::min(a.x, b.x) - half;
        int32_t y0 = std::min(a.y, b.y) - half;
        int32_t x1 = std::max(a.x, b.x) + half;
        int32_t y1 = std::max(a.y, b.y) + half;
        geometry::planar::IntBox* box = new geometry::planar::IntBox(x0, y0, x1, y1);
        bool ok = this->board->check_trace_shape(box, this->curr_layer, this->curr_net_no_arr, this->curr_cl_type, this->contact_pins);
        geometry::planar::free_offset_shape(box);
        return ok;
    };
    auto in_clip = [&](Pt p) {
        if (this->curr_clip_shape == nullptr)
            return true;
        geometry::planar::IntPoint* ip = new geometry::planar::IntPoint(p.x, p.y);
        bool outside = this->curr_clip_shape->is_outside(ip);
        delete ip;
        return !outside;
    };
    auto overlaps = [](Pt a, Pt b, Pt c, Pt d) {
        if (a.y == b.y && c.y == d.y && a.y == c.y) {
            int32_t a0 = std::min(a.x, b.x);
            int32_t a1 = std::max(a.x, b.x);
            int32_t c0 = std::min(c.x, d.x);
            int32_t c1 = std::max(c.x, d.x);
            return std::min(a1, c1) > std::max(a0, c0);
        }
        if (a.x == b.x && c.x == d.x && a.x == c.x) {
            int32_t a0 = std::min(a.y, b.y);
            int32_t a1 = std::max(a.y, b.y);
            int32_t c0 = std::min(c.y, d.y);
            int32_t c1 = std::max(c.y, d.y);
            return std::min(a1, c1) > std::max(a0, c0);
        }
        return false;
    };
    auto sign_of = [](int32_t d) { return d > 0 ? 1 : (d < 0 ? -1 : 0); };
    std::vector<Pt> anchors;
    if (this->board->item_list != nullptr) {
        std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it(
            this->board->item_list->start_read_object());
        for (;;) {
            board::Item* item = java::narrow<board::Item*>(this->board->item_list->read_object(it.get()));
            if (item == nullptr)
                break;
            if (java::narrow<board::Pin*>(item) == nullptr && java::narrow<board::Via*>(item) == nullptr)
                continue;
            geometry::planar::IntPoint* ip = java::narrow<geometry::planar::IntPoint*>(
                java::narrow<board::DrillItem*>(item)->get_center());
            if (ip != nullptr)
                anchors.push_back(Pt{ip->x, ip->y});
        }
    }
    auto anchored = [&](Pt p) {
        for (const Pt& a : anchors) {
            if (a.x == p.x && a.y == p.y)
                return true;
        }
        return false;
    };
    bool changed = true;
    int guard = 0;
    while (changed && pts.size() >= 4 && guard < 8) {
        ++guard;
        changed = false;
        for (std::size_t i = 0; i + 3 < pts.size();) {
            if (this->is_stop_requested())
                return p_polyline;
            Pt a0 = pts[i];
            Pt b0 = pts[i + 1];
            Pt c0 = pts[i + 2];
            Pt d0 = pts[i + 3];
            if (!ortho(a0, b0) || !ortho(b0, c0) || !ortho(c0, d0) || !perp(a0, b0, c0) || !perp(b0, c0, d0)) {
                ++i;
                continue;
            }
            if (!in_clip(a0) || !in_clip(b0) || !in_clip(c0) || !in_clip(d0)) {
                ++i;
                continue;
            }
            if (anchored(b0) || anchored(c0)) {
                ++i;
                continue;
            }
            int hs = 0;
            int vs = 0;
            auto acc = [&](Pt p, Pt q) {
                int sx = sign_of(q.x - p.x);
                int sy = sign_of(q.y - p.y);
                if (sx != 0) {
                    if (hs != 0 && hs != sx)
                        return false;
                    hs = sx;
                }
                if (sy != 0) {
                    if (vs != 0 && vs != sy)
                        return false;
                    vs = sy;
                }
                return true;
            };
            bool mono = acc(a0, b0) && acc(b0, c0) && acc(c0, d0) && hs != 0 && vs != 0;
            std::size_t far = i + 3;
            if (mono) {
                for (std::size_t k = i + 4; k < pts.size() && k - i <= 48; ++k) {
                    Pt p = pts[k - 1];
                    Pt q = pts[k];
                    if (anchored(p) || !ortho(p, q) || !perp(pts[k - 2], p, q) || !acc(p, q) || !in_clip(q))
                        break;
                    far = k;
                    if (anchored(q))
                        break;
                }
            }
            bool spliced = false;
            for (std::size_t j = far; j >= i + 3; --j) {
                Pt a = pts[i];
                Pt d = pts[j];
                int64_t old_len = 0;
                for (std::size_t k = i + 1; k <= j; ++k)
                    old_len += std::abs(static_cast<int64_t>(pts[k].x) - pts[k - 1].x)
                        + std::abs(static_cast<int64_t>(pts[k].y) - pts[k - 1].y);
                Pt prefer = (a.y == pts[i + 1].y) ? Pt{d.x, a.y} : Pt{a.x, d.y};
                Pt other = (a.y == pts[i + 1].y) ? Pt{a.x, d.y} : Pt{d.x, a.y};
                std::vector<Pt> best;
                int64_t best_len = old_len + 1;
                int best_n = 4;
                for (Pt elbow : {prefer, other}) {
                    if (!in_clip(elbow) || !in_clip(d))
                        continue;
                    std::vector<Pt> path;
                    path.push_back(a);
                    if (elbow.x != a.x || elbow.y != a.y)
                        path.push_back(elbow);
                    if (path.back().x != d.x || path.back().y != d.y)
                        path.push_back(d);
                    bool axes = path.size() >= 2;
                    for (std::size_t k = 1; k < path.size(); ++k)
                        axes = axes && ortho(path[k - 1], path[k]);
                    if (!axes || path.size() >= 4)
                        continue;
                    int64_t len = length_of(path);
                    if (len > old_len)
                        continue;
                    if (!best.empty() && (static_cast<int>(path.size()) > best_n || (static_cast<int>(path.size()) == best_n && len >= best_len)))
                        continue;
                    bool clear = true;
                    for (std::size_t k = 1; k < path.size() && clear; ++k)
                        clear = segment_clear(path[k - 1], path[k]);
                    for (std::size_t k = 1; k < path.size() && clear; ++k) {
                        for (std::size_t m = 1; m < pts.size() && clear; ++m) {
                            if (m >= i + 1 && m <= j)
                                continue;
                            if (crosses(path[k - 1], path[k], pts[m - 1], pts[m])
                                || overlaps(path[k - 1], path[k], pts[m - 1], pts[m]))
                                clear = false;
                        }
                    }
                    if (!clear)
                        continue;
                    best = std::move(path);
                    best_len = len;
                    best_n = static_cast<int>(best.size());
                }
                if (best.empty())
                    continue;
                std::vector<Pt> next;
                next.insert(next.end(), pts.begin(), pts.begin() + static_cast<std::ptrdiff_t>(i));
                next.insert(next.end(), best.begin(), best.end());
                next.insert(next.end(), pts.begin() + static_cast<std::ptrdiff_t>(j + 1), pts.end());
                dedup(next);
                if (next.size() < 2 || next.size() >= pts.size() || next.front().x != keep_a.x || next.front().y != keep_a.y
                    || next.back().x != keep_b.x || next.back().y != keep_b.y)
                    continue;
                pts.swap(next);
                changed = true;
                spliced = true;
                break;
            }
            if (!spliced)
                ++i;
        }
    }
    if (pts.size() == static_cast<std::size_t>(p_polyline->corner_count())) {
        bool same = true;
        for (int32_t i = 0; same && java::fr_cmp(i, p_polyline->corner_count()) < 0; ++i) {
            geometry::planar::IntPoint* ip = java::narrow<geometry::planar::IntPoint*>(p_polyline->corner(i));
            same = ip != nullptr && ip->x == pts[static_cast<std::size_t>(i)].x && ip->y == pts[static_cast<std::size_t>(i)].y;
        }
        if (same)
            return p_polyline;
    }
    java::Array<geometry::planar::Point*> arr(static_cast<int32_t>(pts.size()));
    for (std::size_t i = 0; i < pts.size(); ++i)
        arr[static_cast<int32_t>(i)] = new geometry::planar::IntPoint(pts[i].x, pts[i].y);
    return new geometry::planar::Polyline(arr);
}
}
