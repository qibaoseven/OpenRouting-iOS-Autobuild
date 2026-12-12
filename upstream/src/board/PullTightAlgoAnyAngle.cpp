#include "board/PullTightAlgoAnyAngle.h"
#include "board/fr_package.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/Limits.h"
#include "datastructures/Signum.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/Signum.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Limits.h"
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
double PullTightAlgoAnyAngle::SKIP_LENGTH = 10.0;

PullTightAlgoAnyAngle::PullTightAlgoAnyAngle(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) : board::PullTightAlgo(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer) {

}

geometry::planar::Polyline* PullTightAlgoAnyAngle::pull_tight(geometry::planar::Polyline* p_polyline) {
    p_polyline = this->collapse_orthogonal_jogs(p_polyline);
    geometry::planar::Polyline* new_result = java::narrow<geometry::planar::Polyline*>(this->avoid_acid_traps(java::narrow<geometry::planar::Polyline*>(p_polyline)));
    geometry::planar::Polyline* prev_result = nullptr;
    while ((!java::fr_eq(new_result, prev_result))) {
            if (this->is_stop_requested()) {
                break;
            }
            (java::fr_assign(prev_result, new_result));
            geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(this->skip_segments_of_length_0(java::narrow<geometry::planar::Polyline*>(prev_result)));
            geometry::planar::Polyline* tmp0 = java::narrow<geometry::planar::Polyline*>(this->reduce_lines(java::narrow<geometry::planar::Polyline*>(tmp)));
            geometry::planar::Polyline* tmp1 = java::narrow<geometry::planar::Polyline*>(this->skip_lines(java::narrow<geometry::planar::Polyline*>(tmp0)));
            geometry::planar::Polyline* tmp2 = java::narrow<geometry::planar::Polyline*>(this->reduce_corners(java::narrow<geometry::planar::Polyline*>(tmp1)));
            geometry::planar::Polyline* tmp3 = java::narrow<geometry::planar::Polyline*>(this->reposition_lines(java::narrow<geometry::planar::Polyline*>(tmp2)));
            (java::fr_assign(new_result, this->smoothen_corners(java::narrow<geometry::planar::Polyline*>(tmp3))));
        }
    return java::narrow<geometry::planar::Polyline*>(new_result);
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::reduce_corners(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 4) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    int32_t last_index = java::fr_num((p_polyline->arr.length - 4));
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(p_polyline->arr.length);
    (java::fr_assign(new_lines[0], p_polyline->arr[0]));
    (java::fr_assign(new_lines[1], p_polyline->arr[1]));
    int32_t new_line_index = java::fr_num(1);
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>(3);
    for (int32_t i = 0; (java::fr_cmp(i, last_index) <= 0); ++i) {
        bool skip_line = java::fr_num(false);
        geometry::planar::FloatPoint* new_a = java::narrow<geometry::planar::FloatPoint*>(new_lines[(new_line_index - 1)]->intersection_approx(java::narrow<geometry::planar::Line*>(new_lines[new_line_index])));
        geometry::planar::FloatPoint* new_b = java::narrow<geometry::planar::FloatPoint*>(p_polyline->corner_approx(java::fr_num((i + 2))));
        bool in_clip_shape = java::fr_num((java::fr_eq(curr_clip_shape, nullptr) || ((this->curr_clip_shape->contains(new_a) && this->curr_clip_shape->contains(new_b)) && this->curr_clip_shape->contains(p_polyline->corner_approx(java::fr_num(new_line_index))))));
        if (in_clip_shape) {
            geometry::planar::FloatPoint* skip_corner = java::narrow<geometry::planar::FloatPoint*>(new_lines[new_line_index]->intersection_approx(java::narrow<geometry::planar::Line*>(p_polyline->arr[(i + 2)])));
            (java::fr_assign(curr_lines[1], new geometry::planar::Line(new_a->round(), new_b->round())));
            bool ok = java::fr_num(true);
            if (java::fr_eq(new_line_index, 1)) {
                if (!(java::narrow<geometry::planar::IntPoint*>(p_polyline->first_corner()) != nullptr)) {
                    (java::fr_assign(ok, false));
                } else {
                    geometry::planar::Direction* dir = java::narrow<geometry::planar::Direction*>(curr_lines[1]->direction());
                    (java::fr_assign(curr_lines[0], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(p_polyline->first_corner()), java::narrow<geometry::planar::Direction*>(dir->turn_45_degree(java::fr_num(2))))));
                }
            } else {
                (java::fr_assign(curr_lines[0], new_lines[(new_line_index - 1)]));
            }
            if (java::fr_eq(i, last_index)) {
                if (!(java::narrow<geometry::planar::IntPoint*>(p_polyline->last_corner()) != nullptr)) {
                    (java::fr_assign(ok, false));
                } else {
                    geometry::planar::Direction* dir = java::narrow<geometry::planar::Direction*>(curr_lines[1]->direction());
                    (java::fr_assign(curr_lines[2], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(p_polyline->last_corner()), java::narrow<geometry::planar::Direction*>(dir->turn_45_degree(java::fr_num(2))))));
                }
            } else {
                (java::fr_assign(curr_lines[2], p_polyline->arr[(i + 3)]));
            }
            double check_dist = java::fr_num(100);
            if (ok) {
                geometry::planar::FloatPoint* check_is = java::narrow<geometry::planar::FloatPoint*>(curr_lines[0]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[1])));
                double dist = java::fr_num(check_is->distance_square(java::narrow<geometry::planar::FloatPoint*>(new_a)));
                if ((java::fr_cmp(dist, check_dist) > 0)) {
                    (java::fr_assign(ok, false));
                }
            }
            if (ok) {
                geometry::planar::FloatPoint* check_is = java::narrow<geometry::planar::FloatPoint*>(curr_lines[1]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[2])));
                double dist = java::fr_num(check_is->distance_square(java::narrow<geometry::planar::FloatPoint*>(new_b)));
                if ((java::fr_cmp(dist, check_dist) > 0)) {
                    (java::fr_assign(ok, false));
                }
            }
            if (((ok && java::fr_eq(i, 1)) && !(java::narrow<geometry::planar::IntPoint*>(p_polyline->first_corner()) != nullptr))) {
                geometry::planar::Point* new_corner = java::narrow<geometry::planar::Point*>(curr_lines[0]->intersection(java::narrow<geometry::planar::Line*>(curr_lines[1])));
                if ((!java::fr_eq(new_corner->side_of(java::narrow<geometry::planar::Line*>(new_lines[0])), p_polyline->corner(java::fr_num(1))->side_of(java::narrow<geometry::planar::Line*>(new_lines[0]))))) {
                    (java::fr_assign(ok, false));
                }
            }
            if (((ok && java::fr_eq(i, (last_index - 1))) && !(java::narrow<geometry::planar::IntPoint*>(p_polyline->last_corner()) != nullptr))) {
                geometry::planar::Point* new_corner = java::narrow<geometry::planar::Point*>(curr_lines[1]->intersection(java::narrow<geometry::planar::Line*>(curr_lines[2])));
                if ((!java::fr_eq(new_corner->side_of(java::narrow<geometry::planar::Line*>(new_lines[0])), p_polyline->corner(java::fr_num((p_polyline->corner_count() - 2)))->side_of(java::narrow<geometry::planar::Line*>(new_lines[0]))))) {
                    (java::fr_assign(ok, false));
                }
            }
            geometry::planar::Polyline* curr_polyline = nullptr;
            if (ok) {
                (java::fr_assign(curr_polyline, new geometry::planar::Polyline(curr_lines)));
                if ((!java::fr_eq(curr_polyline->arr.length, 3))) {
                    (java::fr_assign(ok, false));
                }
                double length_before = java::fr_num((skip_corner->distance(java::narrow<geometry::planar::FloatPoint*>(new_a)) + skip_corner->distance(java::narrow<geometry::planar::FloatPoint*>(new_b))));
                double length_after = java::fr_num((curr_polyline->length_approx() + 1.5));
                if ((java::fr_cmp(length_after, length_before) >= 0)) {
                    (java::fr_assign(ok, false));
                }
            }
            if (ok) {
                geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(curr_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(0)));
                (java::fr_assign(skip_line, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
            }
        }
        if (skip_line) {
            (java::fr_assign(polyline_changed, true));
            (java::fr_assign(new_lines[new_line_index], curr_lines[1]));
            if (java::fr_eq(new_line_index, 1)) {
                (java::fr_assign(new_lines[0], curr_lines[0]));
            }
            if (java::fr_eq(i, last_index)) {
                ++new_line_index;
                (java::fr_assign(new_lines[new_line_index], curr_lines[2]));
            }
            if ((!java::fr_eq(board->changed_area, nullptr))) {
                this->board->changed_area->join(new_a, java::fr_num(curr_layer));
                this->board->changed_area->join(new_b, java::fr_num(curr_layer));
            }
        } else {
            ++new_line_index;
            (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(i + 2)]));
            if (java::fr_eq(i, last_index)) {
                ++new_line_index;
                (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(i + 3)]));
            }
        }
        if (new_lines[new_line_index]->is_parallel(java::narrow<geometry::planar::Line*>(new_lines[(new_line_index - 1)]))) {
            --new_line_index;
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    java::Array<geometry::planar::Line*> cleaned_new_lines = java::Array<geometry::planar::Line*>((new_line_index + 1));
    java::arraycopy(new_lines, 0, cleaned_new_lines, 0, cleaned_new_lines.length);
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(cleaned_new_lines));
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::smoothen_corners(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 4) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(p_polyline->arr.length);
    java::arraycopy(p_polyline->arr, 0, line_arr, 0, line_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, (line_arr.length - 3)) < 0); ++i) {
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->smoothen_corner(line_arr, java::fr_num(i)));
        if ((!java::fr_eq(new_line, nullptr))) {
            (java::fr_assign(polyline_changed, true));
            java::Array<geometry::planar::Line*> tmp_lines = java::Array<geometry::planar::Line*>((line_arr.length + 1));
            java::arraycopy(line_arr, 0, tmp_lines, 0, (i + 2));
            (java::fr_assign(tmp_lines[(i + 2)], new_line));
            java::arraycopy(line_arr, (i + 2), tmp_lines, (i + 3), (tmp_lines.length - (i + 3)));
            (java::fr_assign(line_arr, tmp_lines));
            ++i;
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::reposition_lines(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 5) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(p_polyline->arr.length);
    java::arraycopy(p_polyline->arr, 0, line_arr, 0, line_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, (line_arr.length - 4)) < 0); ++i) {
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(line_arr, java::fr_num(i)));
        if ((!java::fr_eq(new_line, nullptr))) {
            (java::fr_assign(polyline_changed, true));
            (java::fr_assign(line_arr[(i + 2)], new_line));
            if ((line_arr[(i + 2)]->is_parallel(java::narrow<geometry::planar::Line*>(line_arr[(i + 1)])) || line_arr[(i + 2)]->is_parallel(java::narrow<geometry::planar::Line*>(line_arr[(i + 3)])))) {
                break;
            }
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::reduce_lines(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 6) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Line*> line_arr = p_polyline->arr;
    for (int32_t i = 2; (java::fr_cmp(i, (line_arr.length - 2)) < 0); ++i) {
        geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(line_arr[(i - 2)]->intersection_approx(java::narrow<geometry::planar::Line*>(line_arr[(i - 1)])));
        geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(line_arr[(i + 1)]->intersection_approx(java::narrow<geometry::planar::Line*>(line_arr[(i + 2)])));
        bool in_clip_shape = java::fr_num((java::fr_eq(curr_clip_shape, nullptr) || (this->curr_clip_shape->contains(prev_corner) && this->curr_clip_shape->contains(next_corner))));
        if (!in_clip_shape) {
            continue;
        }
        geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(line_arr[i]);
        double prev_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner)));
        double next_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner)));
        if ((!java::fr_eq(datastructures::Signum::of(java::fr_num(prev_dist)), datastructures::Signum::of(java::fr_num(next_dist))))) {
            continue;
        }
        double translate_dist;
        if ((java::fr_cmp(java::lang::Math::abs(prev_dist), java::lang::Math::abs(next_dist)) < 0)) {
            (java::fr_assign(translate_dist, prev_dist));
        } else {
            (java::fr_assign(translate_dist, next_dist));
        }
        if (java::fr_eq(translate_dist, 0)) {
            continue;
        }
        geometry::planar::Side* line_side = java::narrow<geometry::planar::Side*>(translate_line->side_of(prev_corner));
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(-translate_dist)));
        int32_t sign = java::fr_num(datastructures::Signum::as_int(java::fr_num(translate_dist)));
        geometry::planar::Side* new_line_side_of_prev_corner = java::narrow<geometry::planar::Side*>(new_line->side_of(prev_corner));
        geometry::planar::Side* new_line_side_of_next_corner = java::narrow<geometry::planar::Side*>(new_line->side_of(next_corner));
        while ((java::fr_eq(new_line_side_of_prev_corner, line_side) && java::fr_eq(new_line_side_of_next_corner, line_side))) {
                (translate_dist += (sign * 0.5));
                (java::fr_assign(new_line, translate_line->translate(java::fr_num(-translate_dist))));
                (java::fr_assign(new_line_side_of_prev_corner, new_line->side_of(prev_corner)));
                (java::fr_assign(new_line_side_of_next_corner, new_line->side_of(next_corner)));
            }
        int32_t crossed_corners_before_count = java::fr_num(0);
        int32_t crossed_corners_after_count = java::fr_num(0);
        if ((!java::fr_eq(new_line_side_of_prev_corner, line_side))) {
            ++crossed_corners_before_count;
        }
        if ((!java::fr_eq(new_line_side_of_next_corner, line_side))) {
            ++crossed_corners_after_count;
        }
        if (((java::fr_cmp(crossed_corners_before_count, 1) > 0) || (java::fr_cmp(crossed_corners_after_count, 1) > 0))) {
            continue;
        }
        if ((java::fr_cmp(crossed_corners_before_count, 0) > 0)) {
            if ((java::fr_cmp(i, 3) < 0)) {
                continue;
            }
            geometry::planar::FloatPoint* prev_prev_corner = java::narrow<geometry::planar::FloatPoint*>(line_arr[(i - 3)]->intersection_approx(java::narrow<geometry::planar::Line*>(line_arr[(i - 2)])));
            if ((!java::fr_eq(new_line->side_of(prev_prev_corner), line_side))) {
                continue;
            }
        }
        if ((java::fr_cmp(crossed_corners_after_count, 0) > 0)) {
            if ((java::fr_cmp(i, (line_arr.length - 3)) >= 0)) {
                continue;
            }
            geometry::planar::FloatPoint* next_next_corner = java::narrow<geometry::planar::FloatPoint*>(line_arr[(i + 2)]->intersection_approx(java::narrow<geometry::planar::Line*>(line_arr[(i + 3)])));
            if ((!java::fr_eq(new_line->side_of(next_next_corner), line_side))) {
                continue;
            }
        }
        java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>(((line_arr.length - crossed_corners_before_count) - crossed_corners_after_count));
        int32_t keep_before_ind = java::fr_num((i - crossed_corners_before_count));
        java::arraycopy(line_arr, 0, curr_lines, 0, keep_before_ind);
        (java::fr_assign(curr_lines[keep_before_ind], new_line));
        java::arraycopy(line_arr, ((i + 1) + crossed_corners_after_count), curr_lines, (keep_before_ind + 1), (curr_lines.length - (keep_before_ind + 1)));
        geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
        bool check_ok = java::fr_num(false);
        if (java::fr_eq(tmp->arr.length, curr_lines.length)) {
            geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(curr_half_width), java::fr_num((keep_before_ind - 1))));
            (java::fr_assign(check_ok, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
        }
        if (check_ok) {
            if ((!java::fr_eq(board->changed_area, nullptr))) {
                this->board->changed_area->join(prev_corner, java::fr_num(curr_layer));
                this->board->changed_area->join(next_corner, java::fr_num(curr_layer));
            }
            (java::fr_assign(polyline_changed, true));
            (java::fr_assign(line_arr, curr_lines));
            --i;
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
}

geometry::planar::Line* PullTightAlgoAnyAngle::smoothen_corner(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_start_no) {
    if ((java::fr_cmp((p_line_arr.length - p_start_no), 4) < 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_start_no + 1)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 2)])));
    if (((!java::fr_eq(curr_clip_shape, nullptr)) && !this->curr_clip_shape->contains(curr_corner))) {
        return nullptr;
    }
    double cosinus_angle = java::fr_num(p_line_arr[(p_start_no + 1)]->cos_angle(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 2)])));
    if ((java::fr_cmp(cosinus_angle, c_max_cos_angle) > 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_start_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 1)])));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_start_no + 2)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 3)])));
    geometry::planar::Direction* prev_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[(p_start_no + 1)]->direction());
    geometry::planar::Direction* next_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[(p_start_no + 2)]->direction());
    geometry::planar::Direction* middle_dir = java::narrow<geometry::planar::Direction*>(prev_dir->middle_approx(java::narrow<geometry::planar::Direction*>(next_dir)));
    geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(curr_corner->round()), java::narrow<geometry::planar::Direction*>(middle_dir)));
    double prev_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner)));
    double next_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner)));
    geometry::planar::FloatPoint* nearest_point = nullptr;
    double max_translate_dist;
    if ((java::fr_cmp(java::lang::Math::abs(prev_dist), java::lang::Math::abs(next_dist)) < 0)) {
        (java::fr_assign(nearest_point, prev_corner));
        (java::fr_assign(max_translate_dist, prev_dist));
    } else {
        (java::fr_assign(nearest_point, next_corner));
        (java::fr_assign(max_translate_dist, next_dist));
    }
    if ((java::fr_cmp(java::lang::Math::abs(max_translate_dist), 1) < 0)) {
        return nullptr;
    }
    java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>((p_line_arr.length + 1));
    java::arraycopy(p_line_arr, 0, curr_lines, 0, (p_start_no + 2));
    java::arraycopy(p_line_arr, (p_start_no + 2), curr_lines, (p_start_no + 3), ((curr_lines.length - p_start_no) - 3));
    double translate_dist = java::fr_num(max_translate_dist);
    double delta_dist = java::fr_num(max_translate_dist);
    geometry::planar::Side* side_of_nearest_point = java::narrow<geometry::planar::Side*>(translate_line->side_of(nearest_point));
    int32_t sign = java::fr_num(datastructures::Signum::as_int(java::fr_num(max_translate_dist)));
    geometry::planar::Line* result = nullptr;
    while ((java::fr_cmp(java::lang::Math::abs(delta_dist), this->min_translate_dist) > 0)) {
            bool check_ok = java::fr_num(false);
            geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(-translate_dist)));
            geometry::planar::Side* new_line_side_of_nearest_point = java::narrow<geometry::planar::Side*>(new_line->side_of(nearest_point));
            if ((java::fr_eq(new_line_side_of_nearest_point, side_of_nearest_point) || java::fr_eq(new_line_side_of_nearest_point, geometry::planar::Side::COLLINEAR))) {
                (java::fr_assign(curr_lines[(p_start_no + 2)], new_line));
                geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
                if (java::fr_eq(tmp->arr.length, curr_lines.length)) {
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(curr_half_width), java::fr_num((p_start_no + 1))));
                    (java::fr_assign(check_ok, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
                }
                (delta_dist /= 2);
                if (check_ok) {
                    (java::fr_assign(result, curr_lines[(p_start_no + 2)]));
                    if (java::fr_eq(translate_dist, max_translate_dist)) {
                        break;
                    }
                    (translate_dist += delta_dist);
                } else {
                    (translate_dist -= delta_dist);
                }
            } else {
                double shorten_value = java::fr_num((sign * 0.5));
                (max_translate_dist -= shorten_value);
                (translate_dist -= shorten_value);
                (delta_dist -= shorten_value);
            }
        }
    if (java::fr_eq(result, nullptr)) {
        return nullptr;
    }
    if ((!java::fr_eq(board->changed_area, nullptr))) {
        geometry::planar::FloatPoint* new_prev_corner = java::narrow<geometry::planar::FloatPoint*>(curr_lines[p_start_no]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[(p_start_no + 1)])));
        geometry::planar::FloatPoint* new_next_corner = java::narrow<geometry::planar::FloatPoint*>(curr_lines[(p_start_no + 3)]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[(p_start_no + 4)])));
        this->board->changed_area->join(new_prev_corner, java::fr_num(curr_layer));
        this->board->changed_area->join(new_next_corner, java::fr_num(curr_layer));
    }
    return java::narrow<geometry::planar::Line*>(result);
}

geometry::planar::Line* PullTightAlgoAnyAngle::reposition_line(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_start_no) {
    if ((java::fr_cmp((p_line_arr.length - p_start_no), 5) < 0)) {
        return nullptr;
    }
    if ((!java::fr_eq(curr_clip_shape, nullptr))) {
        for (int32_t i = 1; (java::fr_cmp(i, 3) < 0); ++i) {
            geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_start_no + i)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[((p_start_no + i) + 1)])));
            if (!this->curr_clip_shape->contains(curr_corner)) {
                return nullptr;
            }
        }
    }
    geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 2)]);
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_start_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 1)])));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_start_no + 3)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_start_no + 4)])));
    double prev_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner)));
    int32_t corners_skipped_before = java::fr_num(0);
    int32_t corners_skipped_after = java::fr_num(0);
    double c_epsilon = java::fr_num(0.001);
    while ((java::fr_cmp(java::lang::Math::abs(prev_dist), c_epsilon) < 0)) {
            ++corners_skipped_before;
            int32_t curr_no = java::fr_num((p_start_no - corners_skipped_before));
            if ((java::fr_cmp(curr_no, 0) < 0)) {
                return nullptr;
            }
            (java::fr_assign(prev_corner, p_line_arr[curr_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(curr_no + 1)]))));
            (java::fr_assign(prev_dist, translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner))));
        }
    double next_dist = java::fr_num(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner)));
    while ((java::fr_cmp(java::lang::Math::abs(next_dist), c_epsilon) < 0)) {
            ++corners_skipped_after;
            int32_t curr_no = java::fr_num(((p_start_no + 3) + corners_skipped_after));
            if ((java::fr_cmp(curr_no, (p_line_arr.length - 2)) >= 0)) {
                return nullptr;
            }
            (java::fr_assign(next_corner, p_line_arr[curr_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(curr_no + 1)]))));
            (java::fr_assign(next_dist, translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner))));
        }
    if ((!java::fr_eq(datastructures::Signum::of(java::fr_num(prev_dist)), datastructures::Signum::of(java::fr_num(next_dist))))) {
        return nullptr;
    }
    geometry::planar::FloatPoint* nearest_point = nullptr;
    double max_translate_dist;
    if ((java::fr_cmp(java::lang::Math::abs(prev_dist), java::lang::Math::abs(next_dist)) < 0)) {
        (java::fr_assign(nearest_point, prev_corner));
        (java::fr_assign(max_translate_dist, prev_dist));
    } else {
        (java::fr_assign(nearest_point, next_corner));
        (java::fr_assign(max_translate_dist, next_dist));
    }
    java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>(p_line_arr.length);
    java::arraycopy(p_line_arr, 0, curr_lines, 0, (p_start_no + 2));
    java::arraycopy(p_line_arr, (p_start_no + 3), curr_lines, (p_start_no + 3), ((curr_lines.length - p_start_no) - 3));
    double translate_dist = java::fr_num(max_translate_dist);
    double delta_dist = java::fr_num(max_translate_dist);
    geometry::planar::Side* side_of_nearest_point = java::narrow<geometry::planar::Side*>(translate_line->side_of(nearest_point));
    int32_t sign = java::fr_num(datastructures::Signum::as_int(java::fr_num(max_translate_dist)));
    geometry::planar::Line* result = nullptr;
    bool first_time = java::fr_num(true);
    while ((first_time || (java::fr_cmp(java::lang::Math::abs(delta_dist), this->min_translate_dist) > 0))) {
            bool check_ok = java::fr_num(false);
            geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(-translate_dist)));
            if ((first_time && (java::fr_cmp(java::lang::Math::abs(translate_dist), 1) < 0))) {
                if (new_line->equals(translate_line)) {
                    geometry::planar::IntPoint* rounded_nearest_point = java::narrow<geometry::planar::IntPoint*>(nearest_point->round());
                    if ((java::fr_cmp(nearest_point->distance(java::narrow<geometry::planar::FloatPoint*>(rounded_nearest_point->to_float())), java::lang::Math::abs(translate_dist)) < 0)) {
                        (java::fr_assign(new_line, geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(rounded_nearest_point), java::narrow<geometry::planar::Direction*>(translate_line->direction()))));
                    }
                    (java::fr_assign(first_time, false));
                }
                if (new_line->equals(translate_line)) {
                    return nullptr;
                }
            }
            geometry::planar::Side* new_line_side_of_nearest_point = java::narrow<geometry::planar::Side*>(new_line->side_of(nearest_point));
            if ((java::fr_eq(new_line_side_of_nearest_point, side_of_nearest_point) || java::fr_eq(new_line_side_of_nearest_point, geometry::planar::Side::COLLINEAR))) {
                (java::fr_assign(first_time, false));
                (java::fr_assign(curr_lines[(p_start_no + 2)], new_line));
                geometry::planar::Line* prev_translated_line = java::narrow<geometry::planar::Line*>(new_line);
                for (int32_t i = 0; (java::fr_cmp(i, corners_skipped_before) < 0); ++i) {
                    int32_t prev_line_no = java::fr_num(((p_start_no + 1) - corners_skipped_before));
                    geometry::planar::FloatPoint* curr_prev_corner = java::narrow<geometry::planar::FloatPoint*>(prev_translated_line->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[prev_line_no])));
                    geometry::planar::Line* curr_translate_line = java::narrow<geometry::planar::Line*>(p_line_arr[((p_start_no + 1) - i)]);
                    double curr_translate_dist = java::fr_num(curr_translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(curr_prev_corner)));
                    (java::fr_assign(prev_translated_line, curr_translate_line->translate(java::fr_num(-curr_translate_dist))));
                    (java::fr_assign(curr_lines[((p_start_no + 1) - i)], prev_translated_line));
                }
                (java::fr_assign(prev_translated_line, new_line));
                for (int32_t i = 0; (java::fr_cmp(i, corners_skipped_after) < 0); ++i) {
                    int32_t next_line_no = java::fr_num(((p_start_no + 3) + corners_skipped_after));
                    geometry::planar::FloatPoint* curr_next_corner = java::narrow<geometry::planar::FloatPoint*>(prev_translated_line->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[next_line_no])));
                    geometry::planar::Line* curr_translate_line = java::narrow<geometry::planar::Line*>(p_line_arr[((p_start_no + 3) + i)]);
                    double curr_translate_dist = java::fr_num(curr_translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(curr_next_corner)));
                    (java::fr_assign(prev_translated_line, curr_translate_line->translate(java::fr_num(-curr_translate_dist))));
                    (java::fr_assign(curr_lines[((p_start_no + 3) + i)], prev_translated_line));
                }
                geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
                if (java::fr_eq(tmp->arr.length, curr_lines.length)) {
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(curr_half_width), java::fr_num((p_start_no + 1))));
                    (java::fr_assign(check_ok, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
                }
                (delta_dist /= 2);
                if (check_ok) {
                    (java::fr_assign(result, curr_lines[(p_start_no + 2)]));
                    if (java::fr_eq(translate_dist, max_translate_dist)) {
                        break;
                    }
                    (translate_dist += delta_dist);
                } else {
                    (translate_dist -= delta_dist);
                }
            } else {
                double shorten_value = java::fr_num((sign * 0.5));
                (max_translate_dist -= shorten_value);
                (translate_dist -= shorten_value);
                (delta_dist -= shorten_value);
            }
        }
    if (java::fr_eq(result, nullptr)) {
        return nullptr;
    }
    if ((!java::fr_eq(board->changed_area, nullptr))) {
        geometry::planar::FloatPoint* new_prev_corner = java::narrow<geometry::planar::FloatPoint*>(curr_lines[p_start_no]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[(p_start_no + 1)])));
        geometry::planar::FloatPoint* new_next_corner = java::narrow<geometry::planar::FloatPoint*>(curr_lines[(p_start_no + 3)]->intersection_approx(java::narrow<geometry::planar::Line*>(curr_lines[(p_start_no + 4)])));
        this->board->changed_area->join(new_prev_corner, java::fr_num(curr_layer));
        this->board->changed_area->join(new_next_corner, java::fr_num(curr_layer));
    }
    return java::narrow<geometry::planar::Line*>(result);
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::skip_lines(geometry::planar::Polyline* p_polyline) {
    for (int32_t i = 1; (java::fr_cmp(i, (p_polyline->arr.length - 3)) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, 1) <= 0); ++j) {
            geometry::planar::FloatPoint* corner1 = nullptr;
            geometry::planar::FloatPoint* corner2 = nullptr;
            geometry::planar::Line* curr_line = nullptr;
            if (java::fr_eq(j, 0)) {
                (java::fr_assign(curr_line, p_polyline->arr[(i + 2)]));
                (java::fr_assign(corner1, p_polyline->corner_approx(java::fr_num(i))));
                (java::fr_assign(corner2, p_polyline->corner_approx(java::fr_num((i - 1)))));
            } else {
                (java::fr_assign(curr_line, p_polyline->arr[i]));
                (java::fr_assign(corner1, p_polyline->corner_approx(java::fr_num((i + 1)))));
                (java::fr_assign(corner2, p_polyline->corner_approx(java::fr_num((i + 2)))));
            }
            bool in_clip_shape = java::fr_num((java::fr_eq(curr_clip_shape, nullptr) || (this->curr_clip_shape->contains(corner1) && this->curr_clip_shape->contains(corner2))));
            if (!in_clip_shape) {
                continue;
            }
            geometry::planar::Side* side1 = java::narrow<geometry::planar::Side*>(curr_line->side_of(corner1));
            geometry::planar::Side* side2 = java::narrow<geometry::planar::Side*>(curr_line->side_of(corner2));
            if ((!java::fr_eq(side1, side2))) {
                geometry::planar::Polyline* reduced_polyline = java::narrow<geometry::planar::Polyline*>(p_polyline->skip_lines(java::fr_num((i + 1)), java::fr_num((i + 1))));
                if (java::fr_eq(reduced_polyline->arr.length, (p_polyline->arr.length - 1))) {
                    int32_t shape_no = java::fr_num((i - 1));
                    if (java::fr_eq(j, 0)) {
                        ++shape_no;
                    }
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(reduced_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(shape_no)));
                    if (this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)) {
                        if ((!java::fr_eq(board->changed_area, nullptr))) {
                            this->board->changed_area->join(corner1, java::fr_num(curr_layer));
                            this->board->changed_area->join(corner2, java::fr_num(curr_layer));
                        }
                        return java::narrow<geometry::planar::Polyline*>(reduced_polyline);
                    }
                }
            }
            if ((java::fr_cmp(i, (p_polyline->arr.length - 4)) >= 0)) {
                break;
            }
            geometry::planar::FloatPoint* corner3 = nullptr;
            if (java::fr_eq(j, 1)) {
                (java::fr_assign(corner3, p_polyline->corner_approx(java::fr_num((i + 3)))));
            } else {
                (java::fr_assign(corner3, p_polyline->corner_approx(java::fr_num((i + 1)))));
            }
            if (((!java::fr_eq(curr_clip_shape, nullptr)) && !this->curr_clip_shape->contains(corner3))) {
                continue;
            }
            if (java::fr_eq(j, 0)) {
                (java::fr_assign(curr_line, p_polyline->arr[(i + 3)]));
                (java::fr_assign(side1, curr_line->side_of(corner1)));
                (java::fr_assign(side2, curr_line->side_of(corner2)));
            } else {
                (java::fr_assign(side1, curr_line->side_of(corner3)));
            }
            if ((!java::fr_eq(side1, side2))) {
                geometry::planar::Polyline* reduced_polyline = java::narrow<geometry::planar::Polyline*>(p_polyline->skip_lines(java::fr_num((i + 1)), java::fr_num((i + 2))));
                if (java::fr_eq(reduced_polyline->arr.length, (p_polyline->arr.length - 2))) {
                    int32_t shape_no = java::fr_num((i - 1));
                    if (java::fr_eq(j, 0)) {
                        ++shape_no;
                    }
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(reduced_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(shape_no)));
                    if (this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)) {
                        if ((!java::fr_eq(board->changed_area, nullptr))) {
                            this->board->changed_area->join(corner1, java::fr_num(curr_layer));
                            this->board->changed_area->join(corner2, java::fr_num(curr_layer));
                            this->board->changed_area->join(corner3, java::fr_num(curr_layer));
                        }
                        return java::narrow<geometry::planar::Polyline*>(reduced_polyline);
                    }
                }
            }
        }
    }
    return java::narrow<geometry::planar::Polyline*>(p_polyline);
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::smoothen_start_corner_at_trace(board::PolylineTrace* p_trace) {
    bool acute_angle = java::fr_num(false);
    bool bend = java::fr_num(false);
    geometry::planar::FloatPoint* other_trace_corner_approx = nullptr;
    geometry::planar::Line* other_trace_line = nullptr;
    geometry::planar::Line* other_prev_trace_line = nullptr;
    geometry::planar::Polyline* trace_polyline = java::narrow<geometry::planar::Polyline*>(p_trace->polyline());
    geometry::planar::Point* curr_end_corner = java::narrow<geometry::planar::Point*>(trace_polyline->corner(java::fr_num(0)));
    if (((!java::fr_eq(this->curr_clip_shape, nullptr)) && this->curr_clip_shape->is_outside(curr_end_corner))) {
        return nullptr;
    }
    geometry::planar::Point* curr_prev_end_corner = java::narrow<geometry::planar::Point*>(trace_polyline->corner(java::fr_num(1)));
    bool skip_short_segment = java::fr_num((!(java::narrow<geometry::planar::IntPoint*>(curr_end_corner) != nullptr) && (java::fr_cmp(curr_end_corner->to_float()->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_prev_end_corner->to_float())), this->SKIP_LENGTH) < 0)));
    int32_t start_line_no = java::fr_num(1);
    if (skip_short_segment) {
        if ((java::fr_cmp(trace_polyline->corner_count(), 3) < 0)) {
            return nullptr;
        }
        (java::fr_assign(curr_prev_end_corner, trace_polyline->corner(java::fr_num(2))));
        ++start_line_no;
    }
    geometry::planar::Side* prev_corner_side = nullptr;
    geometry::planar::Direction* line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[start_line_no]->direction());
    geometry::planar::Direction* prev_line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[(start_line_no + 1)]->direction());
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_trace->get_start_contacts());
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (((java::narrow<board::PolylineTrace*>(curr_contact) != nullptr) && !curr_contact->is_shove_fixed())) {
            geometry::planar::Polyline* contact_trace_polyline = java::narrow<geometry::planar::Polyline*>(java::narrow<board::PolylineTrace*>(curr_contact)->polyline());
            geometry::planar::FloatPoint* curr_other_trace_corner_approx = nullptr;
            geometry::planar::Line* curr_other_trace_line = nullptr;
            geometry::planar::Line* curr_other_prev_trace_line = nullptr;
            if (contact_trace_polyline->first_corner()->equals(curr_end_corner)) {
                (java::fr_assign(curr_other_trace_corner_approx, contact_trace_polyline->corner_approx(java::fr_num(1))));
                (java::fr_assign(curr_other_trace_line, contact_trace_polyline->arr[1]));
                (java::fr_assign(curr_other_prev_trace_line, contact_trace_polyline->arr[2]));
            } else {
                int32_t curr_corner_no = java::fr_num((contact_trace_polyline->corner_count() - 2));
                (java::fr_assign(curr_other_trace_corner_approx, contact_trace_polyline->corner_approx(java::fr_num(curr_corner_no))));
                (java::fr_assign(curr_other_trace_line, contact_trace_polyline->arr[(curr_corner_no + 1)]->opposite()));
                (java::fr_assign(curr_other_prev_trace_line, contact_trace_polyline->arr[curr_corner_no]));
            }
            geometry::planar::Side* curr_prev_corner_side = java::narrow<geometry::planar::Side*>(curr_prev_end_corner->side_of(java::narrow<geometry::planar::Line*>(curr_other_trace_line)));
            datastructures::Signum* curr_projection = java::narrow<datastructures::Signum*>(line_direction->projection(java::narrow<geometry::planar::Direction*>(curr_other_trace_line->direction())));
            bool other_trace_found = java::fr_num(false);
            if ((java::fr_eq(curr_projection, datastructures::Signum::POSITIVE) && (!java::fr_eq(curr_prev_corner_side, geometry::planar::Side::COLLINEAR)))) {
                (java::fr_assign(acute_angle, true));
                (java::fr_assign(other_trace_found, true));
            } else             if ((java::fr_eq(curr_projection, datastructures::Signum::ZERO) && (java::fr_cmp(trace_polyline->corner_count(), 2) > 0))) {
                if (java::fr_eq(prev_line_direction->projection(java::narrow<geometry::planar::Direction*>(curr_other_trace_line->direction())), datastructures::Signum::POSITIVE)) {
                    (java::fr_assign(bend, true));
                    (java::fr_assign(other_trace_found, true));
                }
            }
            if (other_trace_found) {
                (java::fr_assign(other_trace_corner_approx, curr_other_trace_corner_approx));
                (java::fr_assign(other_trace_line, curr_other_trace_line));
                (java::fr_assign(prev_corner_side, curr_prev_corner_side));
                (java::fr_assign(other_prev_trace_line, curr_other_prev_trace_line));
            }
        } else {
            return nullptr;
        }
    }
    }
    int32_t new_line_count = java::fr_num((trace_polyline->arr.length + 1));
    int32_t diff = java::fr_num(1);
    if (skip_short_segment) {
        --new_line_count;
        --diff;
    }
    if (acute_angle) {
        geometry::planar::Direction* new_line_dir = nullptr;
        if (java::fr_eq(prev_corner_side, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(new_line_dir, other_trace_line->direction()->turn_45_degree(java::fr_num(2))));
        } else {
            (java::fr_assign(new_line_dir, other_trace_line->direction()->turn_45_degree(java::fr_num(6))));
        }
        geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(curr_end_corner->to_float()->round()), java::narrow<geometry::planar::Direction*>(new_line_dir)));
        double translate_dist = java::fr_num(((geometry::planar::Limits::sqrt2 - 1) * this->curr_half_width));
        double prev_corner_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(curr_prev_end_corner->to_float()))));
        double other_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(other_trace_corner_approx))));
        (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, prev_corner_dist)));
        (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, other_dist)));
        if ((java::fr_cmp(translate_dist, 0.99) >= 0)) {
            (java::fr_assign(translate_dist, java::lang::Math::max((translate_dist - 1), 1)));
            if (java::fr_eq(translate_line->side_of(curr_prev_end_corner), geometry::planar::Side::ON_THE_LEFT)) {
                (java::fr_assign(translate_dist, -translate_dist));
            }
            geometry::planar::Line* add_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(translate_dist)));
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(new_line_count);
            (java::fr_assign(new_lines[0], other_trace_line));
            (java::fr_assign(new_lines[1], add_line));
            for (int32_t i = 2; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[(i - diff)]));
            }
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    } else     if (bend) {
        java::Array<geometry::planar::Line*> check_line_arr = java::Array<geometry::planar::Line*>(new_line_count);
        (java::fr_assign(check_line_arr[0], other_prev_trace_line));
        (java::fr_assign(check_line_arr[1], other_trace_line));
        for (int32_t i = 2; (java::fr_cmp(i, check_line_arr.length) < 0); ++i) {
            (java::fr_assign(check_line_arr[i], trace_polyline->arr[(i - diff)]));
        }
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(check_line_arr, java::fr_num(0)));
        if ((!java::fr_eq(new_line, nullptr))) {
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(trace_polyline->arr.length);
            (java::fr_assign(new_lines[0], other_trace_line));
            (java::fr_assign(new_lines[1], new_line));
            for (int32_t i = 2; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[i]));
            }
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    }
    return nullptr;
}

geometry::planar::Polyline* PullTightAlgoAnyAngle::smoothen_end_corner_at_trace(board::PolylineTrace* p_trace) {
    bool acute_angle = java::fr_num(false);
    bool bend = java::fr_num(false);
    geometry::planar::FloatPoint* other_trace_corner_approx = nullptr;
    geometry::planar::Line* other_trace_line = nullptr;
    geometry::planar::Line* other_prev_trace_line = nullptr;
    geometry::planar::Polyline* trace_polyline = java::narrow<geometry::planar::Polyline*>(p_trace->polyline());
    geometry::planar::Point* curr_end_corner = java::narrow<geometry::planar::Point*>(trace_polyline->last_corner());
    if (((!java::fr_eq(this->curr_clip_shape, nullptr)) && this->curr_clip_shape->is_outside(curr_end_corner))) {
        return nullptr;
    }
    geometry::planar::Point* curr_prev_end_corner = java::narrow<geometry::planar::Point*>(trace_polyline->corner(java::fr_num((trace_polyline->corner_count() - 2))));
    bool skip_short_segment = java::fr_num((!(java::narrow<geometry::planar::IntPoint*>(curr_end_corner) != nullptr) && (java::fr_cmp(curr_end_corner->to_float()->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_prev_end_corner->to_float())), this->SKIP_LENGTH) < 0)));
    int32_t end_line_no = java::fr_num((trace_polyline->arr.length - 2));
    if (skip_short_segment) {
        if ((java::fr_cmp(trace_polyline->corner_count(), 3) < 0)) {
            return nullptr;
        }
        (java::fr_assign(curr_prev_end_corner, trace_polyline->corner(java::fr_num((trace_polyline->corner_count() - 3)))));
        --end_line_no;
    }
    geometry::planar::Side* prev_corner_side = nullptr;
    geometry::planar::Direction* line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[end_line_no]->direction()->opposite());
    geometry::planar::Direction* prev_line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[end_line_no]->direction()->opposite());
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_trace->get_end_contacts());
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (((java::narrow<board::PolylineTrace*>(curr_contact) != nullptr) && !curr_contact->is_shove_fixed())) {
            geometry::planar::Polyline* contact_trace_polyline = java::narrow<geometry::planar::Polyline*>(java::narrow<board::PolylineTrace*>(curr_contact)->polyline());
            if ((java::fr_cmp(contact_trace_polyline->corner_count(), 2) > 0)) {
                geometry::planar::FloatPoint* curr_other_trace_corner_approx = nullptr;
                geometry::planar::Line* curr_other_trace_line = nullptr;
                geometry::planar::Line* curr_other_prev_trace_line = nullptr;
                if (contact_trace_polyline->first_corner()->equals(curr_end_corner)) {
                    (java::fr_assign(curr_other_trace_corner_approx, contact_trace_polyline->corner_approx(java::fr_num(1))));
                    (java::fr_assign(curr_other_trace_line, contact_trace_polyline->arr[1]));
                    (java::fr_assign(curr_other_prev_trace_line, contact_trace_polyline->arr[2]));
                } else {
                    int32_t curr_corner_no = java::fr_num((contact_trace_polyline->corner_count() - 2));
                    (java::fr_assign(curr_other_trace_corner_approx, contact_trace_polyline->corner_approx(java::fr_num(curr_corner_no))));
                    (java::fr_assign(curr_other_trace_line, contact_trace_polyline->arr[(curr_corner_no + 1)]->opposite()));
                    (java::fr_assign(curr_other_prev_trace_line, contact_trace_polyline->arr[curr_corner_no]));
                }
                geometry::planar::Side* curr_prev_corner_side = java::narrow<geometry::planar::Side*>(curr_prev_end_corner->side_of(java::narrow<geometry::planar::Line*>(curr_other_trace_line)));
                datastructures::Signum* curr_projection = java::narrow<datastructures::Signum*>(line_direction->projection(java::narrow<geometry::planar::Direction*>(curr_other_trace_line->direction())));
                bool other_trace_found = java::fr_num(false);
                if ((java::fr_eq(curr_projection, datastructures::Signum::POSITIVE) && (!java::fr_eq(curr_prev_corner_side, geometry::planar::Side::COLLINEAR)))) {
                    (java::fr_assign(acute_angle, true));
                    (java::fr_assign(other_trace_found, true));
                } else                 if ((java::fr_eq(curr_projection, datastructures::Signum::ZERO) && (java::fr_cmp(trace_polyline->corner_count(), 2) > 0))) {
                    if (java::fr_eq(prev_line_direction->projection(java::narrow<geometry::planar::Direction*>(curr_other_trace_line->direction())), datastructures::Signum::POSITIVE)) {
                        (java::fr_assign(bend, true));
                        (java::fr_assign(other_trace_found, true));
                    }
                }
                if (other_trace_found) {
                    (java::fr_assign(other_trace_corner_approx, curr_other_trace_corner_approx));
                    (java::fr_assign(other_trace_line, curr_other_trace_line));
                    (java::fr_assign(prev_corner_side, curr_prev_corner_side));
                    (java::fr_assign(other_prev_trace_line, curr_other_prev_trace_line));
                }
            }
        } else {
            return nullptr;
        }
    }
    }
    int32_t new_line_count = java::fr_num((trace_polyline->arr.length + 1));
    int32_t diff = java::fr_num(0);
    if (skip_short_segment) {
        --new_line_count;
        ++diff;
    }
    if (acute_angle) {
        geometry::planar::Direction* new_line_dir = nullptr;
        if (java::fr_eq(prev_corner_side, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(new_line_dir, other_trace_line->direction()->turn_45_degree(java::fr_num(6))));
        } else {
            (java::fr_assign(new_line_dir, other_trace_line->direction()->turn_45_degree(java::fr_num(2))));
        }
        geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(curr_end_corner->to_float()->round()), java::narrow<geometry::planar::Direction*>(new_line_dir)));
        double translate_dist = java::fr_num(((geometry::planar::Limits::sqrt2 - 1) * this->curr_half_width));
        double prev_corner_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(curr_prev_end_corner->to_float()))));
        double other_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(other_trace_corner_approx))));
        (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, prev_corner_dist)));
        (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, other_dist)));
        if ((java::fr_cmp(translate_dist, 0.99) >= 0)) {
            (java::fr_assign(translate_dist, java::lang::Math::max((translate_dist - 1), 1)));
            if (java::fr_eq(translate_line->side_of(curr_prev_end_corner), geometry::planar::Side::ON_THE_LEFT)) {
                (java::fr_assign(translate_dist, -translate_dist));
            }
            geometry::planar::Line* add_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(translate_dist)));
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(new_line_count);
            for (int32_t i = 0; (java::fr_cmp(i, (trace_polyline->arr.length - 1)) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[i]));
            }
            (java::fr_assign(new_lines[(new_lines.length - 2)], add_line));
            (java::fr_assign(new_lines[(new_lines.length - 1)], other_trace_line));
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    } else     if (bend) {
        java::Array<geometry::planar::Line*> check_line_arr = java::Array<geometry::planar::Line*>(new_line_count);
        for (int32_t i = 0; (java::fr_cmp(i, (check_line_arr.length - 2)) < 0); ++i) {
            (java::fr_assign(check_line_arr[i], trace_polyline->arr[(i + diff)]));
        }
        (java::fr_assign(check_line_arr[(check_line_arr.length - 2)], other_trace_line));
        (java::fr_assign(check_line_arr[(check_line_arr.length - 1)], other_prev_trace_line));
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(check_line_arr, java::fr_num((check_line_arr.length - 5))));
        if ((!java::fr_eq(new_line, nullptr))) {
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(trace_polyline->arr.length);
            for (int32_t i = 0; (java::fr_cmp(i, (new_lines.length - 2)) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[i]));
            }
            (java::fr_assign(new_lines[(new_lines.length - 2)], new_line));
            (java::fr_assign(new_lines[(new_lines.length - 1)], other_trace_line));
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    }
    return nullptr;
}
}
