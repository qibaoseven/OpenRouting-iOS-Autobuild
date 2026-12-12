#include "board/PullTightAlgo90.h"
#include "board/fr_package.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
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
PullTightAlgo90::PullTightAlgo90(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) : board::PullTightAlgo(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer) {

}

geometry::planar::Polyline* PullTightAlgo90::pull_tight(geometry::planar::Polyline* p_polyline) {
    p_polyline = this->collapse_orthogonal_jogs(p_polyline);
    geometry::planar::Polyline* new_result = java::narrow<geometry::planar::Polyline*>(this->avoid_acid_traps(java::narrow<geometry::planar::Polyline*>(p_polyline)));
    geometry::planar::Polyline* prev_result = nullptr;
    while ((!java::fr_eq(new_result, prev_result))) {
            if (this->is_stop_requested()) {
                break;
            }
            (java::fr_assign(prev_result, new_result));
            geometry::planar::Polyline* tmp1 = java::narrow<geometry::planar::Polyline*>(this->try_skip_second_corner(java::narrow<geometry::planar::Polyline*>(prev_result)));
            geometry::planar::Polyline* tmp2 = java::narrow<geometry::planar::Polyline*>(this->try_skip_corners(java::narrow<geometry::planar::Polyline*>(tmp1)));
            (java::fr_assign(new_result, this->reposition_lines(java::narrow<geometry::planar::Polyline*>(tmp2))));
        }
    return java::narrow<geometry::planar::Polyline*>(new_result);
}

geometry::planar::Polyline* PullTightAlgo90::try_skip_second_corner(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 5) < 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    java::Array<geometry::planar::Line*> check_lines = java::Array<geometry::planar::Line*>(4);
    (java::fr_assign(check_lines[0], p_polyline->arr[1]));
    (java::fr_assign(check_lines[1], p_polyline->arr[0]));
    (java::fr_assign(check_lines[2], p_polyline->arr[3]));
    (java::fr_assign(check_lines[3], p_polyline->arr[4]));
    geometry::planar::Polyline* check_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(check_lines));
    if (((!java::fr_eq(check_polyline->arr.length, 4)) || ((!java::fr_eq(curr_clip_shape, nullptr)) && !this->curr_clip_shape->contains(check_polyline->corner_approx(java::fr_num(1)))))) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(check_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(i)));
        if (!this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)) {
            return java::narrow<geometry::planar::Polyline*>(p_polyline);
        }
    }
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>((p_polyline->arr.length - 1));
    (java::fr_assign(new_lines[0], p_polyline->arr[1]));
    (java::fr_assign(new_lines[1], p_polyline->arr[0]));
    for (int32_t i = 2; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
        (java::fr_assign(new_lines[i], p_polyline->arr[(i + 1)]));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
}

geometry::planar::Polyline* PullTightAlgo90::try_skip_corners(geometry::planar::Polyline* p_polyline) {
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(p_polyline->arr.length);
    (java::fr_assign(new_lines[0], p_polyline->arr[0]));
    (java::fr_assign(new_lines[1], p_polyline->arr[1]));
    int32_t new_line_index = java::fr_num(1);
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Line*> check_lines = java::Array<geometry::planar::Line*>(4);
    bool second_last_corner_skipped = java::fr_num(false);
    for (int32_t i = 5; (java::fr_cmp(i, p_polyline->arr.length) <= 0); ++i) {
        bool skip_lines = java::fr_num(false);
        bool in_clip_shape = java::fr_num((java::fr_eq(curr_clip_shape, nullptr) || this->curr_clip_shape->contains(p_polyline->corner_approx(java::fr_num((i - 3))))));
        if (in_clip_shape) {
            (java::fr_assign(check_lines[0], new_lines[(new_line_index - 1)]));
            (java::fr_assign(check_lines[1], new_lines[new_line_index]));
            (java::fr_assign(check_lines[2], p_polyline->arr[(i - 1)]));
            if ((java::fr_cmp(i, p_polyline->arr.length) < 0)) {
                (java::fr_assign(check_lines[3], p_polyline->arr[i]));
            } else {
                (java::fr_assign(check_lines[3], p_polyline->arr[(i - 2)]));
            }
            geometry::planar::Polyline* check_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(check_lines));
            (java::fr_assign(skip_lines, (java::fr_eq(check_polyline->arr.length, 4) && (java::fr_eq(curr_clip_shape, nullptr) || this->curr_clip_shape->contains(check_polyline->corner_approx(java::fr_num(1)))))));
            if (skip_lines) {
                geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(check_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(0)));
                (java::fr_assign(skip_lines, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
            }
            if (skip_lines) {
                geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(check_polyline->offset_shape(java::fr_num(curr_half_width), java::fr_num(1)));
                (java::fr_assign(skip_lines, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
            }
        }
        if (skip_lines) {
            if (java::fr_eq(i, p_polyline->arr.length)) {
                (java::fr_assign(second_last_corner_skipped, true));
            }
            if ((!java::fr_eq(board->changed_area, nullptr))) {
                geometry::planar::FloatPoint* new_corner = java::narrow<geometry::planar::FloatPoint*>(check_lines[1]->intersection_approx(java::narrow<geometry::planar::Line*>(check_lines[2])));
                this->board->changed_area->join(new_corner, java::fr_num(curr_layer));
                geometry::planar::FloatPoint* skipped_corner = java::narrow<geometry::planar::FloatPoint*>(p_polyline->arr[(i - 2)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_polyline->arr[(i - 3)])));
                this->board->changed_area->join(skipped_corner, java::fr_num(curr_layer));
            }
            (java::fr_assign(polyline_changed, true));
            ++i;
        } else {
            ++new_line_index;
            (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(i - 3)]));
        }
    }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    if (second_last_corner_skipped) {
        ++new_line_index;
        (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(p_polyline->arr.length - 1)]));
        ++new_line_index;
        (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(p_polyline->arr.length - 2)]));
    } else {
        for (int32_t i = 3; (java::fr_cmp(i, 0) > 0); --i) {
            ++new_line_index;
            (java::fr_assign(new_lines[new_line_index], p_polyline->arr[(p_polyline->arr.length - i)]));
        }
    }
    java::Array<geometry::planar::Line*> cleaned_new_lines = java::Array<geometry::planar::Line*>((new_line_index + 1));
    java::arraycopy(new_lines, 0, cleaned_new_lines, 0, cleaned_new_lines.length);
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(cleaned_new_lines));
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Polyline* PullTightAlgo90::smoothen_start_corner_at_trace(board::PolylineTrace* p_trace) {
    return nullptr;
}

geometry::planar::Polyline* PullTightAlgo90::smoothen_end_corner_at_trace(board::PolylineTrace* p_trace) {
    return nullptr;
}
}
