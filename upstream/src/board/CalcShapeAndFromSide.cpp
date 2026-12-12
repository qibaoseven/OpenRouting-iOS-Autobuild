#include "board/CalcShapeAndFromSide.h"
#include <algorithm>
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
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
#include "geometry/planar/TmpObjects.h"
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
CalcShapeAndFromSide::CalcShapeAndFromSide(board::PolylineTrace* p_trace, int32_t p_index, bool p_orthogonal, bool p_in_shove_check) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_trace->board->search_tree_manager->get_default_tree());
    geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(p_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(search_tree), java::fr_num(p_index)));
    board::CalcFromSide* curr_from_side = nullptr;
    bool cut_off_at_start = java::fr_num(false);
    bool cut_off_at_end = java::fr_num(false);
    auto own_simplex = [this](geometry::planar::TileShape* p_shape) {
        geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(p_shape);
        if (simplex != nullptr && simplex != geometry::planar::Simplex::EMPTY)
            own_simplexes.push_back(simplex);
    };
    if (p_orthogonal) {
        geometry::planar::IntBox* box = curr_shape->bounding_box();
        if (java::narrow<geometry::planar::IntOctagon*>(curr_shape) != nullptr)
            own_box = box;
        curr_shape = box;
    } else {
        const bool box_tree_shape = java::narrow<geometry::planar::IntBox*>(curr_shape) != nullptr;
        (java::fr_assign(curr_shape, curr_shape->to_Simplex()));
        if (box_tree_shape)
            own_simplex(curr_shape);
        geometry::planar::Line* end_cutline = java::narrow<geometry::planar::Line*>(this->calc_cutline_at_end(java::fr_num(p_index), java::narrow<board::PolylineTrace*>(p_trace)));
        if ((!java::fr_eq(end_cutline, nullptr))) {
            geometry::planar::TileShape* cut_plane = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(end_cutline));
            own_simplex(cut_plane);
            geometry::planar::TileShape* tmp_shape = java::narrow<geometry::planar::TileShape*>(curr_shape->intersection(cut_plane));
            if (tmp_shape != curr_shape && tmp_shape != cut_plane)
                own_simplex(tmp_shape);
            if (((!java::fr_eq(tmp_shape, curr_shape)) && !tmp_shape->is_empty())) {
                (java::fr_assign(curr_shape, tmp_shape->to_Simplex()));
                (java::fr_assign(cut_off_at_end, true));
            }
        }
        geometry::planar::Line* start_cutline = java::narrow<geometry::planar::Line*>(this->calc_cutline_at_start(java::fr_num(p_index), java::narrow<board::PolylineTrace*>(p_trace)));
        if ((!java::fr_eq(start_cutline, nullptr))) {
            geometry::planar::TileShape* cut_plane = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(start_cutline));
            own_simplex(cut_plane);
            geometry::planar::TileShape* tmp_shape = java::narrow<geometry::planar::TileShape*>(curr_shape->intersection(cut_plane));
            if (tmp_shape != curr_shape && tmp_shape != cut_plane)
                own_simplex(tmp_shape);
            if (((!java::fr_eq(tmp_shape, curr_shape)) && !tmp_shape->is_empty())) {
                (java::fr_assign(curr_shape, tmp_shape->to_Simplex()));
                (java::fr_assign(cut_off_at_start, true));
            }
        }
        int32_t from_side_no = java::fr_num(-1);
        geometry::planar::Line* curr_cut_line = nullptr;
        if (java::fr_eq(cut_off_at_start, true)) {
            (java::fr_assign(curr_cut_line, start_cutline));
            (java::fr_assign(from_side_no, curr_shape->border_line_index(java::narrow<geometry::planar::Line*>(curr_cut_line))));
        }
        if (((java::fr_cmp(from_side_no, 0) < 0) && java::fr_eq(cut_off_at_end, true))) {
            (java::fr_assign(curr_cut_line, end_cutline));
            (java::fr_assign(from_side_no, curr_shape->border_line_index(java::narrow<geometry::planar::Line*>(curr_cut_line))));
        }
        if ((java::fr_cmp(from_side_no, 0) >= 0)) {
            geometry::planar::FloatPoint* border_intersection = java::narrow<geometry::planar::FloatPoint*>(curr_cut_line->intersection_approx(java::narrow<geometry::planar::Line*>(curr_shape->border_line(java::fr_num(from_side_no)))));
            (java::fr_assign(curr_from_side, new board::CalcFromSide(from_side_no, border_intersection)));
        }
    }
    if ((java::fr_eq(curr_from_side, nullptr) && !p_in_shove_check)) {
        (java::fr_assign(curr_from_side, new board::CalcFromSide(p_trace->polyline(), p_index, curr_shape)));
    }
    (java::fr_assign(this->shape, curr_shape));
    (java::fr_assign(this->from_side, curr_from_side));
}

CalcShapeAndFromSide::~CalcShapeAndFromSide() {
    std::sort(own_simplexes.begin(), own_simplexes.end());
    own_simplexes.erase(std::unique(own_simplexes.begin(), own_simplexes.end()), own_simplexes.end());
    for (geometry::planar::Simplex* curr : own_simplexes) {
        curr->delete_precalculated();
        delete curr;
    }
    geometry::planar::free_offset_shape(own_box);
    if (from_side != nullptr) {
        delete from_side->border_intersection;
        delete from_side;
    }
}

geometry::planar::Line* CalcShapeAndFromSide::calc_cutline_at_end(int32_t p_index, board::PolylineTrace* p_trace) {
    geometry::planar::Polyline* trace_lines = java::narrow<geometry::planar::Polyline*>(p_trace->polyline());
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_trace->board->search_tree_manager->get_default_tree());
    if ((java::fr_eq(p_index, (trace_lines->arr.length - 3)) || (java::fr_cmp(trace_lines->corner_approx(java::fr_num((trace_lines->arr.length - 2)))->distance(java::narrow<geometry::planar::FloatPoint*>(trace_lines->corner_approx(java::fr_num((p_index + 1))))), p_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree))) < 0))) {
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(trace_lines->arr[(trace_lines->arr.length - 1)]);
        geometry::planar::FloatPoint* is = java::narrow<geometry::planar::FloatPoint*>(trace_lines->corner_approx(java::fr_num((trace_lines->arr.length - 3))));
        geometry::planar::Line* cut_line = nullptr;
        if (java::fr_eq(curr_line->side_of(is), geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(cut_line, curr_line->opposite()));
        } else {
            (java::fr_assign(cut_line, curr_line));
        }
        return java::narrow<geometry::planar::Line*>(cut_line);
    }
    return nullptr;
}

geometry::planar::Line* CalcShapeAndFromSide::calc_cutline_at_start(int32_t p_index, board::PolylineTrace* p_trace) {
    geometry::planar::Polyline* trace_lines = java::narrow<geometry::planar::Polyline*>(p_trace->polyline());
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_trace->board->search_tree_manager->get_default_tree());
    if ((java::fr_eq(p_index, 0) || (java::fr_cmp(trace_lines->corner_approx(java::fr_num(0))->distance(java::narrow<geometry::planar::FloatPoint*>(trace_lines->corner_approx(java::fr_num(p_index)))), p_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree))) < 0))) {
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(trace_lines->arr[0]);
        geometry::planar::FloatPoint* is = java::narrow<geometry::planar::FloatPoint*>(trace_lines->corner_approx(java::fr_num(1)));
        geometry::planar::Line* cut_line = nullptr;
        if (java::fr_eq(curr_line->side_of(is), geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(cut_line, curr_line->opposite()));
        } else {
            (java::fr_assign(cut_line, curr_line));
        }
        return java::narrow<geometry::planar::Line*>(cut_line);
    }
    return nullptr;
}
}
