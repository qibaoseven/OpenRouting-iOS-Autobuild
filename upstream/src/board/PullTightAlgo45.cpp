#include "board/PullTightAlgo45.h"
#include "autoroute/BumpArena.h"
#include "board/fr_package.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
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
#include "geometry/planar/TmpObjects.h"

#include <memory>

namespace board {
PullTightAlgo45::PullTightAlgo45(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) : board::PullTightAlgo(p_board, p_only_net_no_arr, p_stoppable_thread, p_time_limit, p_keep_point, p_keep_point_layer) {

}

geometry::planar::Polyline* PullTightAlgo45::pull_tight(geometry::planar::Polyline* p_polyline) {
    p_polyline = this->collapse_orthogonal_jogs(p_polyline);
    geometry::planar::Polyline* new_result = java::narrow<geometry::planar::Polyline*>(this->avoid_acid_traps(java::narrow<geometry::planar::Polyline*>(p_polyline)));
    geometry::planar::Polyline* prev_result = nullptr;
    while ((!java::fr_eq(new_result, prev_result))) {
            if (this->is_stop_requested()) {
                break;
            }
            (java::fr_assign(prev_result, new_result));
            geometry::planar::Polyline* tmp1 = java::narrow<geometry::planar::Polyline*>(this->reduce_corners(java::narrow<geometry::planar::Polyline*>(prev_result)));
            geometry::planar::Polyline* tmp2 = java::narrow<geometry::planar::Polyline*>(this->smoothen_corners(java::narrow<geometry::planar::Polyline*>(tmp1)));
            (java::fr_assign(new_result, this->reposition_lines(java::narrow<geometry::planar::Polyline*>(tmp2))));
        }
    return java::narrow<geometry::planar::Polyline*>(new_result);
}

board::AngleRestriction* PullTightAlgo45::get_angle_restriction() {
    return java::narrow<board::AngleRestriction*>(board::AngleRestriction::FORTYFIVE_DEGREE);
}

geometry::planar::Polyline* PullTightAlgo45::reduce_corners(geometry::planar::Polyline* p_polyline) {
    if ((java::fr_cmp(p_polyline->arr.length, 4) <= 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    int32_t new_corner_count = java::fr_num(1);
    java::Array<geometry::planar::Point*> curr_corner = java::Array<geometry::planar::Point*>(4);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(curr_corner[i], p_polyline->corner(java::fr_num(i))));
        if (!(java::narrow<geometry::planar::IntPoint*>(curr_corner[i]) != nullptr)) {
            return java::narrow<geometry::planar::Polyline*>(p_polyline);
        }
    }
    java::Array<int8_t> curr_corner_in_clip_shape = java::Array<bool>(4);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        if (java::fr_eq(curr_clip_shape, nullptr)) {
            (java::fr_assign(curr_corner_in_clip_shape[i], true));
        } else {
            (java::fr_assign(curr_corner_in_clip_shape[i], !this->curr_clip_shape->is_outside(curr_corner[i])));
        }
    }
    bool polyline_changed = java::fr_num(false);
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>((p_polyline->arr.length - 3));
    (java::fr_assign(new_corners[0], curr_corner[0]));
    java::Array<geometry::planar::Point*> curr_check_points = java::Array<geometry::planar::Point*>(2);
    geometry::planar::Point* new_corner = nullptr;
    auto drop_vector = [](geometry::planar::Vector* p_vector) {
        if (p_vector != geometry::planar::Vector::ZERO)
            delete p_vector;
    };
    // translate_by returns its source point for a zero vector.
    auto drop_new_corner = [&](geometry::planar::Point* p_source) {
        if (new_corner != p_source)
            delete new_corner;
        new_corner = nullptr;
    };
    auto join_changed = [&](geometry::planar::Point* p_corner) {
        std::unique_ptr<geometry::planar::FloatPoint> corner_f(p_corner->to_float());
        this->board->changed_area->join(corner_f.get(), curr_layer);
    };
    // 1 or 0 for the trace check of the segment, -1 if the segment degenerates.
    auto check_segment = [&](geometry::planar::Point* p_from, geometry::planar::Point* p_to) {
        java::Array<geometry::planar::Point*> points = java::Array<geometry::planar::Point*>(2);
        points[0] = p_from;
        points[1] = p_to;
        geometry::planar::Polyline* check_polyline = new geometry::planar::Polyline(points);
        int32_t result = -1;
        if (check_polyline->arr.length == 3) {
            geometry::planar::TileShape* shape_to_check = check_polyline->offset_shape(curr_half_width, 0);
            result = this->board->check_trace_shape(shape_to_check, curr_layer, curr_net_no_arr, curr_cl_type, this->contact_pins) ? 1 : 0;
            geometry::planar::free_offset_shape(shape_to_check);
        }
        geometry::planar::free_point_polyline(check_polyline);
        return result;
    };
    int32_t corner_no = java::fr_num(3);
    while ((java::fr_cmp(corner_no, (p_polyline->arr.length - 1)) < 0)) {
            bool corner_removed = java::fr_num(false);
            (java::fr_assign(curr_corner[3], p_polyline->corner(java::fr_num(corner_no))));
            if (!(java::narrow<geometry::planar::IntPoint*>(curr_corner[3]) != nullptr)) {
                return java::narrow<geometry::planar::Polyline*>(p_polyline);
            }
            if ((curr_corner[1]->equals(curr_corner[2]) || ((java::fr_cmp(corner_no, (p_polyline->arr.length - 2)) < 0) && java::fr_eq(curr_corner[3]->side_of(java::narrow<geometry::planar::Point*>(curr_corner[1]), java::narrow<geometry::planar::Point*>(curr_corner[2])), geometry::planar::Side::COLLINEAR)))) {
                ++corner_no;
                (java::fr_assign(curr_corner[2], curr_corner[3]));
                (java::fr_assign(curr_corner_in_clip_shape[2], curr_corner_in_clip_shape[3]));
                if ((java::fr_cmp(corner_no, (p_polyline->arr.length - 1)) < 0)) {
                    (java::fr_assign(curr_corner[3], p_polyline->corner(java::fr_num(corner_no))));
                    if (!(java::narrow<geometry::planar::IntPoint*>(curr_corner[3]) != nullptr)) {
                        return java::narrow<geometry::planar::Polyline*>(p_polyline);
                    }
                }
                (java::fr_assign(polyline_changed, true));
            }
            (java::fr_assign(curr_corner_in_clip_shape[3], (java::fr_eq(curr_clip_shape, nullptr) || !this->curr_clip_shape->is_outside(curr_corner[3]))));
            if (((curr_corner_in_clip_shape[1] && curr_corner_in_clip_shape[2]) && curr_corner_in_clip_shape[3])) {
                geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(curr_corner[3]->difference_by(curr_corner[2]));
                (java::fr_assign(new_corner, curr_corner[1]->translate_by(delta)));
                drop_vector(delta);
                if (curr_corner[3]->equals(curr_corner[2])) {
                    (java::fr_assign(corner_removed, true));
                } else                 if (java::fr_eq(new_corner->side_of(java::narrow<geometry::planar::Point*>(curr_corner[0]), java::narrow<geometry::planar::Point*>(curr_corner[1])), geometry::planar::Side::COLLINEAR)) {
                    int32_t first_check = check_segment(new_corner, curr_corner[1]);
                    if (first_check < 0) {
                        (java::fr_assign(corner_removed, true));
                    } else if (first_check > 0) {
                        if (new_corner->equals(curr_corner[3])) {
                            (java::fr_assign(corner_removed, true));
                        } else {
                            (java::fr_assign(corner_removed, check_segment(new_corner, curr_corner[3]) != 0));
                        }
                    }
                }
                if (!corner_removed)
                    drop_new_corner(curr_corner[1]);
            }
            if ((((!corner_removed && curr_corner_in_clip_shape[0]) && curr_corner_in_clip_shape[1]) && curr_corner_in_clip_shape[2])) {
                geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(curr_corner[0]->difference_by(curr_corner[1]));
                (java::fr_assign(new_corner, curr_corner[2]->translate_by(delta)));
                drop_vector(delta);
                if (curr_corner[0]->equals(curr_corner[1])) {
                    (java::fr_assign(corner_removed, true));
                } else                 if (java::fr_eq(new_corner->side_of(java::narrow<geometry::planar::Point*>(curr_corner[2]), java::narrow<geometry::planar::Point*>(curr_corner[3])), geometry::planar::Side::COLLINEAR)) {
                    int32_t first_check = check_segment(new_corner, curr_corner[0]);
                    if (first_check < 0) {
                        (java::fr_assign(corner_removed, true));
                    } else if (first_check > 0) {
                        (java::fr_assign(corner_removed, check_segment(new_corner, curr_corner[2]) != 0));
                    }
                }
                if (!corner_removed)
                    drop_new_corner(curr_corner[2]);
            }
            if (corner_removed) {
                (java::fr_assign(polyline_changed, true));
                (java::fr_assign(curr_corner[1], new_corner));
                (java::fr_assign(curr_corner_in_clip_shape[1], (java::fr_eq(curr_clip_shape, nullptr) || !this->curr_clip_shape->is_outside(curr_corner[1]))));
                if ((!java::fr_eq(board->changed_area, nullptr))) {
                    join_changed(new_corner);
                    join_changed(curr_corner[1]);
                    join_changed(curr_corner[2]);
                }
            } else {
                (java::fr_assign(new_corners[new_corner_count], curr_corner[1]));
                ++new_corner_count;
                (java::fr_assign(curr_corner[0], curr_corner[1]));
                (java::fr_assign(curr_corner[1], curr_corner[2]));
                (java::fr_assign(curr_corner_in_clip_shape[0], curr_corner_in_clip_shape[1]));
                (java::fr_assign(curr_corner_in_clip_shape[1], curr_corner_in_clip_shape[2]));
            }
            (java::fr_assign(curr_corner[2], curr_corner[3]));
            (java::fr_assign(curr_corner_in_clip_shape[2], curr_corner_in_clip_shape[3]));
            ++corner_no;
        }
    if (!polyline_changed) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    java::Array<geometry::planar::Point*> adjusted_corners = java::Array<geometry::planar::Point*>((new_corner_count + 2));
    for (int32_t i = 0; (java::fr_cmp(i, new_corner_count) < 0); ++i) {
        (java::fr_assign(adjusted_corners[i], new_corners[i]));
    }
    (java::fr_assign(adjusted_corners[new_corner_count], curr_corner[1]));
    (java::fr_assign(adjusted_corners[(new_corner_count + 1)], curr_corner[2]));
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(adjusted_corners));
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Polyline* PullTightAlgo45::smoothen_corners(geometry::planar::Polyline* p_polyline) {
    autoroute::ScratchScope scratch_scope(false);
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(p_polyline);
    bool polyline_changed = java::fr_num(true);
    while (polyline_changed) {
            if ((java::fr_cmp(result->arr.length, 4) < 0)) {
                return java::narrow<geometry::planar::Polyline*>(result);
            }
            (java::fr_assign(polyline_changed, false));
            java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(result->arr.length);
            java::arraycopy(result->arr, 0, line_arr, 0, line_arr.length);
            for (int32_t i = 1; (java::fr_cmp(i, (line_arr.length - 2)) < 0); ++i) {
                geometry::planar::Direction* d1 = java::narrow<geometry::planar::Direction*>(line_arr[i]->direction());
                geometry::planar::Direction* d2 = java::narrow<geometry::planar::Direction*>(line_arr[(i + 1)]->direction());
                if (((d1->is_multiple_of_45_degree() && d2->is_multiple_of_45_degree()) && (!java::fr_eq(d1->projection(java::narrow<geometry::planar::Direction*>(d2)), datastructures::Signum::POSITIVE)))) {
                    geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->smoothen_corner(line_arr, java::fr_num(i)));
                    if (java::fr_eq(new_line, nullptr)) {
                        (java::fr_assign(new_line, this->smoothen_sharp_corner(line_arr, java::fr_num(i))));
                    }
                    if ((!java::fr_eq(new_line, nullptr))) {
                        (java::fr_assign(polyline_changed, true));
                        java::Array<geometry::planar::Line*> tmp_lines = java::Array<geometry::planar::Line*>((line_arr.length + 1));
                        java::arraycopy(line_arr, 0, tmp_lines, 0, (i + 1));
                        (java::fr_assign(tmp_lines[(i + 1)], new_line));
                        java::arraycopy(line_arr, (i + 1), tmp_lines, (i + 2), (tmp_lines.length - (i + 2)));
                        (java::fr_assign(line_arr, tmp_lines));
                        ++i;
                    }
                }
            }
            if (polyline_changed) {
                geometry::planar::Polyline* next = new geometry::planar::Polyline(line_arr);
                if (result != p_polyline)
                    geometry::planar::free_unkept_polyline(result, next, p_polyline);
                (java::fr_assign(result, next));
            }
        }
    return java::narrow<geometry::planar::Polyline*>(result);
}

geometry::planar::Line* PullTightAlgo45::smoothen_sharp_corner(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_no) {
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 1)])));
    if ((!java::fr_eq(curr_corner->x, static_cast<int32_t>(curr_corner->x)))) {
        geometry::planar::Line* result = java::narrow<geometry::planar::Line*>(this->smoothen_non_integer_corner(p_line_arr, java::fr_num(p_no)));
{
            if ((!java::fr_eq(result, nullptr))) {
                return java::narrow<geometry::planar::Line*>(result);
            }
        }
    }
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no - 1)])));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_no + 1)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 2)])));
    geometry::planar::Direction* prev_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[p_no]->direction());
    geometry::planar::Direction* next_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[(p_no + 1)]->direction());
    geometry::planar::Direction* new_line_dir = java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Vector*>(prev_dir->get_vector()->add(next_dir->get_vector()))));
    geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(curr_corner->round()), java::narrow<geometry::planar::Direction*>(new_line_dir)));
    double translate_dist = java::fr_num(((geometry::planar::Limits::sqrt2 - 1) * this->curr_half_width));
    double prev_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner))));
    double next_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner))));
    (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, prev_dist)));
    (java::fr_assign(translate_dist, java::lang::Math::min(translate_dist, next_dist)));
    if ((java::fr_cmp(translate_dist, 0.99) < 0)) {
        return nullptr;
    }
    (java::fr_assign(translate_dist, java::lang::Math::max((translate_dist - 1), 1)));
    if (java::fr_eq(translate_line->side_of(next_corner), geometry::planar::Side::ON_THE_LEFT)) {
        (java::fr_assign(translate_dist, -translate_dist));
    }
    geometry::planar::Line* result = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(translate_dist)));
    if ((!java::fr_eq(board->changed_area, nullptr))) {
        this->board->changed_area->join(curr_corner, java::fr_num(curr_layer));
    }
    return java::narrow<geometry::planar::Line*>(result);
}

geometry::planar::Line* PullTightAlgo45::smoothen_non_integer_corner(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_no) {
    geometry::planar::Line* prev_line = java::narrow<geometry::planar::Line*>(p_line_arr[p_no]);
    geometry::planar::Line* next_line = java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 1)]);
    if (prev_line->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(next_line))) {
        return nullptr;
    }
    if (!(prev_line->is_diagonal() && next_line->is_diagonal())) {
        return nullptr;
    }
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(prev_line->intersection_approx(java::narrow<geometry::planar::Line*>(next_line)));
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(prev_line->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no - 1)])));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(next_line->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 2)])));
    geometry::planar::Line* result = nullptr;
    int32_t new_x = java::fr_num(0);
    int32_t new_y = java::fr_num(0);
    bool new_line_is_vertical = java::fr_num(false);
    bool new_line_is_horizontal = java::fr_num(false);
    if (((java::fr_cmp(prev_corner->x, curr_corner->x) > 0) && (java::fr_cmp(next_corner->x, curr_corner->x) > 0))) {
        (java::fr_assign(new_x, static_cast<int32_t>(java::lang::Math::ceil(curr_corner->x))));
        (java::fr_assign(new_y, static_cast<int32_t>(java::lang::Math::ceil(curr_corner->y))));
        (java::fr_assign(new_line_is_vertical, true));
    } else     if (((java::fr_cmp(prev_corner->x, curr_corner->x) < 0) && (java::fr_cmp(next_corner->x, curr_corner->x) < 0))) {
        (java::fr_assign(new_x, static_cast<int32_t>(java::lang::Math::floor(curr_corner->x))));
        (java::fr_assign(new_y, static_cast<int32_t>(java::lang::Math::floor(curr_corner->y))));
        (java::fr_assign(new_line_is_vertical, true));
    } else     if (((java::fr_cmp(prev_corner->y, curr_corner->y) > 0) && (java::fr_cmp(next_corner->y, curr_corner->y) > 0))) {
        (java::fr_assign(new_x, static_cast<int32_t>(java::lang::Math::ceil(curr_corner->x))));
        (java::fr_assign(new_y, static_cast<int32_t>(java::lang::Math::ceil(curr_corner->y))));
        (java::fr_assign(new_line_is_horizontal, true));
    } else     if (((java::fr_cmp(prev_corner->y, curr_corner->y) < 0) && (java::fr_cmp(next_corner->y, curr_corner->y) < 0))) {
        (java::fr_assign(new_x, static_cast<int32_t>(java::lang::Math::floor(curr_corner->x))));
        (java::fr_assign(new_y, static_cast<int32_t>(java::lang::Math::floor(curr_corner->y))));
        (java::fr_assign(new_line_is_horizontal, true));
    }
    geometry::planar::Direction* new_line_dir = nullptr;
    if (new_line_is_vertical) {
        if ((java::fr_cmp(prev_corner->y, next_corner->y) < 0)) {
            (java::fr_assign(new_line_dir, geometry::planar::Direction::UP));
        } else {
            (java::fr_assign(new_line_dir, geometry::planar::Direction::DOWN));
        }
    } else     if (new_line_is_horizontal) {
        if ((java::fr_cmp(prev_corner->x, next_corner->x) < 0)) {
            (java::fr_assign(new_line_dir, geometry::planar::Direction::RIGHT));
        } else {
            (java::fr_assign(new_line_dir, geometry::planar::Direction::LEFT));
        }
    } else {
        return nullptr;
    }
    geometry::planar::Point* line_a = java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(new_x, new_y));
    (java::fr_assign(result, new geometry::planar::Line(line_a, new_line_dir)));
    return java::narrow<geometry::planar::Line*>(result);
}

geometry::planar::Line* PullTightAlgo45::smoothen_corner(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_no) {
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no - 1)])));
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[p_no]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 1)])));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_arr[(p_no + 1)]->intersection_approx(java::narrow<geometry::planar::Line*>(p_line_arr[(p_no + 2)])));
    geometry::planar::Direction* prev_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[p_no]->direction());
    geometry::planar::Direction* next_dir = java::narrow<geometry::planar::Direction*>(p_line_arr[(p_no + 1)]->direction());
    geometry::planar::Direction* new_line_dir = java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Vector*>(prev_dir->get_vector()->add(next_dir->get_vector()))));
    geometry::planar::Line* translate_line = java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(curr_corner->round()), java::narrow<geometry::planar::Direction*>(new_line_dir)));
    double prev_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner))));
    double next_dist = java::fr_num(java::lang::Math::abs(translate_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(next_corner))));
    if ((java::fr_eq(prev_dist, 0) || java::fr_eq(next_dist, 0))) {
        return nullptr;
    }
    double max_translate_dist;
    geometry::planar::FloatPoint* nearest_corner = nullptr;
    if ((java::fr_cmp(prev_dist, next_dist) <= 0)) {
        (java::fr_assign(max_translate_dist, prev_dist));
        (java::fr_assign(nearest_corner, prev_corner));
    } else {
        (java::fr_assign(max_translate_dist, next_dist));
        (java::fr_assign(nearest_corner, next_corner));
    }
    if ((java::fr_cmp(max_translate_dist, 1) < 0)) {
        return nullptr;
    }
    (java::fr_assign(max_translate_dist, java::lang::Math::max((max_translate_dist - 1), 1)));
    if (java::fr_eq(translate_line->side_of(next_corner), geometry::planar::Side::ON_THE_LEFT)) {
        (java::fr_assign(max_translate_dist, -max_translate_dist));
    }
    java::Array<geometry::planar::Line*> check_lines = java::Array<geometry::planar::Line*>(3);
    (java::fr_assign(check_lines[0], p_line_arr[p_no]));
    (java::fr_assign(check_lines[2], p_line_arr[(p_no + 1)]));
    double translate_dist = java::fr_num(max_translate_dist);
    double delta_dist = java::fr_num(max_translate_dist);
    geometry::planar::Side* side_of_nearest_corner = java::narrow<geometry::planar::Side*>(translate_line->side_of(nearest_corner));
    int32_t sign = java::fr_num(datastructures::Signum::as_int(java::fr_num(max_translate_dist)));
    geometry::planar::Line* result = nullptr;
    while ((java::fr_cmp(java::lang::Math::abs(delta_dist), this->min_translate_dist) > 0)) {
            bool check_ok = java::fr_num(false);
            geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(translate_line->translate(java::fr_num(translate_dist)));
            geometry::planar::Side* new_line_side_of_nearest_corner = java::narrow<geometry::planar::Side*>(new_line->side_of(nearest_corner));
            if ((java::fr_eq(new_line_side_of_nearest_corner, side_of_nearest_corner) || java::fr_eq(new_line_side_of_nearest_corner, geometry::planar::Side::COLLINEAR))) {
                (java::fr_assign(check_lines[1], new_line));
                geometry::planar::Polyline* tmp = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(check_lines));
                if (java::fr_eq(tmp->arr.length, 3)) {
                    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(tmp->offset_shape(java::fr_num(curr_half_width), java::fr_num(0)));
                    (java::fr_assign(check_ok, this->board->check_trace_shape(java::narrow<geometry::planar::TileShape*>(shape_to_check), java::fr_num(curr_layer), curr_net_no_arr, java::fr_num(curr_cl_type), this->contact_pins)));
                    geometry::planar::free_offset_shape(shape_to_check);
                }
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
                    (java::fr_assign(result, check_lines[1]));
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
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(board->changed_area, nullptr)))) {
        geometry::planar::FloatPoint* new_prev_corner = java::narrow<geometry::planar::FloatPoint*>(check_lines[0]->intersection_approx(java::narrow<geometry::planar::Line*>(result)));
        geometry::planar::FloatPoint* new_next_corner = java::narrow<geometry::planar::FloatPoint*>(check_lines[2]->intersection_approx(java::narrow<geometry::planar::Line*>(result)));
        this->board->changed_area->join(new_prev_corner, java::fr_num(curr_layer));
        this->board->changed_area->join(new_next_corner, java::fr_num(curr_layer));
        this->board->changed_area->join(curr_corner, java::fr_num(curr_layer));
    }
    return java::narrow<geometry::planar::Line*>(result);
}

geometry::planar::Polyline* PullTightAlgo45::smoothen_start_corner_at_trace(board::PolylineTrace* p_trace) {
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
    geometry::planar::Side* prev_corner_side = nullptr;
    geometry::planar::Direction* line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[1]->direction());
    geometry::planar::Direction* prev_line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[2]->direction());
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
                if (curr_other_trace_line->direction()->is_orthogonal()) {
                    (java::fr_assign(acute_angle, true));
                    (java::fr_assign(other_trace_found, true));
                }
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
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>((trace_polyline->arr.length + 1));
            (java::fr_assign(new_lines[0], other_trace_line));
            (java::fr_assign(new_lines[1], add_line));
            for (int32_t i = 2; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[(i - 1)]));
            }
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    } else     if (bend) {
        java::Array<geometry::planar::Line*> check_line_arr = java::Array<geometry::planar::Line*>((trace_polyline->arr.length + 1));
        (java::fr_assign(check_line_arr[0], other_prev_trace_line));
        (java::fr_assign(check_line_arr[1], other_trace_line));
        for (int32_t i = 2; (java::fr_cmp(i, check_line_arr.length) < 0); ++i) {
            (java::fr_assign(check_line_arr[i], trace_polyline->arr[(i - 1)]));
        }
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(check_line_arr, java::fr_num(2)));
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

geometry::planar::Polyline* PullTightAlgo45::smoothen_end_corner_at_trace(board::PolylineTrace* p_trace) {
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
    geometry::planar::Side* prev_corner_side = nullptr;
    geometry::planar::Direction* line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[(trace_polyline->arr.length - 2)]->direction()->opposite());
    geometry::planar::Direction* prev_line_direction = java::narrow<geometry::planar::Direction*>(trace_polyline->arr[(trace_polyline->arr.length - 3)]->direction()->opposite());
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_trace->get_end_contacts());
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
                if (curr_other_trace_line->direction()->is_orthogonal()) {
                    (java::fr_assign(acute_angle, true));
                    (java::fr_assign(other_trace_found, true));
                }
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
            java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>((trace_polyline->arr.length + 1));
            for (int32_t i = 0; (java::fr_cmp(i, (trace_polyline->arr.length - 1)) < 0); ++i) {
                (java::fr_assign(new_lines[i], trace_polyline->arr[i]));
            }
            (java::fr_assign(new_lines[(new_lines.length - 2)], add_line));
            (java::fr_assign(new_lines[(new_lines.length - 1)], other_trace_line));
            return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
        }
    } else     if (bend) {
        java::Array<geometry::planar::Line*> check_line_arr = java::Array<geometry::planar::Line*>((trace_polyline->arr.length + 1));
        for (int32_t i = 0; (java::fr_cmp(i, (trace_polyline->arr.length - 1)) < 0); ++i) {
            (java::fr_assign(check_line_arr[i], trace_polyline->arr[i]));
        }
        (java::fr_assign(check_line_arr[(check_line_arr.length - 2)], other_trace_line));
        (java::fr_assign(check_line_arr[(check_line_arr.length - 1)], other_prev_trace_line));
        geometry::planar::Line* new_line = java::narrow<geometry::planar::Line*>(this->reposition_line(check_line_arr, java::fr_num((trace_polyline->arr.length - 2))));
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
