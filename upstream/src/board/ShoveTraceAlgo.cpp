#include "board/ShoveTraceAlgo.h"
#include "autoroute/BumpArena.h"
#include <memory>
#include "board/fr_package.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/LineSegment.h"
#include "rules/ClearanceMatrix.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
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
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"
#include "geometry/planar/TmpObjects.h"

namespace {
void drop_line_segment(geometry::planar::LineSegment* p_segment, bool p_owns_lines) {
    delete p_segment->precalculated_start_point;
    delete p_segment->precalculated_end_point;
    if (p_owns_lines) {
        for (geometry::planar::Line* curr : { p_segment->start, p_segment->middle, p_segment->end }) {
            delete curr->dir;
            delete curr;
        }
    }
    delete p_segment;
}

// LineSegment::to_polyline keeps the segment lines or replaces them by opposite() copies sharing a and b.
void drop_segment_polyline(geometry::planar::Polyline* p_polyline, geometry::planar::LineSegment* p_segment) {
    for (int32_t i = 0; i < p_polyline->arr.length; ++i) {
        geometry::planar::Line* curr = p_polyline->arr[i];
        if (curr != p_segment->start && curr != p_segment->middle && curr != p_segment->end) {
            delete curr->dir;
            delete curr;
        }
    }
    for (int32_t i = 0; i < p_polyline->precalculated_float_corners.length; ++i)
        delete p_polyline->precalculated_float_corners[i];
    for (int32_t i = 0; i < p_polyline->precalculated_corners.length; ++i)
        delete p_polyline->precalculated_corners[i];
    if (p_polyline->precalculated_bounding_box != nullptr) {
        delete p_polyline->precalculated_bounding_box->ll;
        delete p_polyline->precalculated_bounding_box->ur;
        delete p_polyline->precalculated_bounding_box;
    }
    p_polyline->precalculated_float_corners = nullptr;
    p_polyline->precalculated_corners = nullptr;
    p_polyline->precalculated_bounding_box = nullptr;
    delete p_polyline;
}

void drop_line(geometry::planar::Line* p_line) {
    delete p_line->a;
    delete p_line->b;
    delete p_line->dir;
    delete p_line;
}

// Offset shapes own their border lines and the cached simplex of an octagon.
void drop_offset_shape(geometry::planar::TileShape* p_shape) {
    if (p_shape == nullptr || p_shape == geometry::planar::IntOctagon::EMPTY || p_shape == geometry::planar::IntBox::EMPTY || p_shape == geometry::planar::Simplex::EMPTY)
        return;
    if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(p_shape)) {
        geometry::planar::Simplex* cached = oct->precalculated_to_simplex;
        if (cached != nullptr && cached != geometry::planar::Simplex::EMPTY) {
            oct->precalculated_to_simplex = nullptr;
            for (int32_t i = 0; i < cached->arr.length; ++i)
                drop_line(cached->arr[i]);
            cached->delete_precalculated();
            delete cached;
        }
    } else if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_shape)) {
        delete box->ll;
        delete box->ur;
    } else if (geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(p_shape)) {
        for (int32_t i = 0; i < simplex->arr.length; ++i)
            drop_line(simplex->arr[i]);
        simplex->delete_precalculated();
    }
    delete p_shape;
}
}

namespace board {
ShoveTraceAlgo::ShoveTraceAlgo(board::RoutingBoard* p_board) {
    (java::fr_assign(this->board, p_board));
}

bool ShoveTraceAlgo::check(geometry::planar::TileShape* p_trace_shape, board::CalcFromSide* p_from_side, geometry::planar::Direction* p_dir, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, datastructures::TimeLimit* p_time_limit) {
    autoroute::ScratchScope scratch_scope(false);
    if (((!java::fr_eq(p_time_limit, nullptr)) && p_time_limit->limit_exceeded())) {
        return java::fr_num(false);
    }
    if (p_trace_shape->is_empty()) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x6f\x76\x65\x54\x72\x61\x63\x65\x41\x75\x78\x2e\x63\x68\x65\x63\x6b\x3a\x20\x70\x5f\x74\x72\x61\x63\x65\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 43));
        return java::fr_num(true);
    }
    if (!p_trace_shape->is_contained_in(board->get_bounding_box())) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_outline()));
        return java::fr_num(false);
    }
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(p_trace_shape, p_layer, p_net_no_arr, p_cl_type, p_from_side, this->board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_trace_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    {
        std::unique_ptr<java::util::Collection<board::Item*>> ignore_items(this->get_ignore_items_at_tie_pins(java::narrow<geometry::planar::TileShape*>(p_trace_shape), java::fr_num(p_layer), p_net_no_arr));
        obstacles->removeAll(ignore_items.get());
    }
    bool obstacles_shovable = java::fr_num(shape_entries->store_items(obstacles, java::fr_num(false), java::fr_num(true)));
    if (!obstacles_shovable) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::fr_num(false);
    }
    int32_t trace_piece_count = java::fr_num(shape_entries->substitute_trace_count());
    if ((java::fr_cmp(shape_entries->stack_depth(), 1) > 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::fr_num(false);
    }
    double shape_radius = java::fr_num((0.5 * p_trace_shape->bounding_box()->min_width()));
    for (auto* fr_fe_curr_shove_via : java::iterate(shape_entries->shove_via_list)) {
        board::Via* curr_shove_via = java::narrow<board::Via*>(fr_fe_curr_shove_via);
{
        if (curr_shove_via->shares_net_no(p_net_no_arr)) {
            continue;
        }
        if ((java::fr_cmp(p_max_via_recursion_depth, 0) <= 0)) {
            this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(curr_shove_via));
            return java::fr_num(false);
        }
        std::unique_ptr<geometry::planar::FloatPoint> curr_shove_via_center(curr_shove_via->get_center()->to_float());
        java::Array<geometry::planar::IntPoint*> try_via_centers = board::MoveDrillItemAlgo::try_shove_via_points(java::narrow<geometry::planar::TileShape*>(p_trace_shape), java::fr_num(p_layer), java::narrow<board::Via*>(curr_shove_via), java::fr_num(p_cl_type), java::fr_num(true), java::narrow<board::RoutingBoard*>(this->board));
        double max_dist = java::fr_num(((0.5 * curr_shove_via->get_shape_on_layer(java::fr_num(p_layer))->bounding_box()->max_width()) + shape_radius));
        double max_dist_square = java::fr_num((max_dist * max_dist));
        bool shove_via_ok = java::fr_num(false);
        for (int32_t i = 0; (java::fr_cmp(i, try_via_centers.length) < 0); ++i) {
            bool try_center = java::fr_eq(i, 0);
            if (!try_center) {
                std::unique_ptr<geometry::planar::FloatPoint> try_center_float(try_via_centers[i]->to_float());
                try_center = java::fr_cmp(curr_shove_via_center->distance_square(try_center_float.get()), max_dist_square) <= 0;
            }
            if (try_center) {
                geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(try_via_centers[i]->difference_by(curr_shove_via->get_center()));
                struct DropDelta {
                    geometry::planar::Vector* vector;
                    ~DropDelta() { if (vector != geometry::planar::Vector::ZERO) delete vector; }
                } drop_delta{delta};
                std::unique_ptr<java::util::Collection<board::Item*>> ignore_items(new java::util::LinkedList<board::Item*>());
                if (board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(curr_shove_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(p_max_recursion_depth), java::fr_num((p_max_via_recursion_depth - 1)), ignore_items.get(), java::narrow<board::RoutingBoard*>(this->board), java::narrow<datastructures::TimeLimit*>(p_time_limit))) {
                    (java::fr_assign(shove_via_ok, true));
                    break;
                }
            }
        }
        if (!shove_via_ok) {
            return java::fr_num(false);
        }
    }
    }
    if (java::fr_eq(trace_piece_count, 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(shape_entries->get_found_obstacle()));
        return java::fr_num(false);
    }
    bool is_orthogonal_mode = java::fr_num((java::narrow<geometry::planar::IntBox*>(p_trace_shape) != nullptr));
    for (; ; ) {
        board::PolylineTrace* curr_substitute_trace = java::narrow<board::PolylineTrace*>(shape_entries->next_substitute_trace_piece());
        if (java::fr_eq(curr_substitute_trace, nullptr)) {
            break;
        }
        std::unique_ptr<board::PolylineTrace, void (*)(board::PolylineTrace*)> substitute_owner(curr_substitute_trace, &board::ShapeTraceEntries::discard_substitute_trace_piece);
        if ((java::fr_cmp(p_max_spring_over_recursion_depth, 0) > 0)) {
            geometry::planar::Polyline* new_polyline = java::narrow<geometry::planar::Polyline*>(this->spring_over(java::narrow<geometry::planar::Polyline*>(curr_substitute_trace->polyline()), java::fr_num(curr_substitute_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree))), java::fr_num(p_layer), curr_substitute_trace->net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num(false), java::fr_num(p_max_spring_over_recursion_depth), nullptr));
            if (java::fr_eq(new_polyline, nullptr)) {
                return java::fr_num(false);
            }
            if ((!java::fr_eq(new_polyline, curr_substitute_trace->polyline()))) {
                --p_max_spring_over_recursion_depth;
                curr_substitute_trace->change(java::narrow<geometry::planar::Polyline*>(new_polyline));
            }
        }
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->tile_shape_count()) < 0); ++i) {
            geometry::planar::Direction* curr_dir = java::narrow<geometry::planar::Direction*>(curr_substitute_trace->polyline()->arr[(i + 1)]->direction());
            bool is_in_front = java::fr_num((java::fr_eq(p_dir, nullptr) || p_dir->equals(java::narrow<geometry::planar::Direction*>(curr_dir))));
            if (is_in_front) {
                board::CalcShapeAndFromSide* curr = java::narrow<board::CalcShapeAndFromSide*>(new board::CalcShapeAndFromSide(curr_substitute_trace, i, is_orthogonal_mode, true));
                std::unique_ptr<board::CalcShapeAndFromSide> curr_owner(curr);
                if (!this->check(java::narrow<geometry::planar::TileShape*>(curr->shape), java::narrow<board::CalcFromSide*>(curr->from_side), java::narrow<geometry::planar::Direction*>(curr_dir), java::fr_num(p_layer), curr_substitute_trace->net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num((p_max_recursion_depth - 1)), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth), java::narrow<datastructures::TimeLimit*>(p_time_limit))) {
                    return java::fr_num(false);
                }
            }
        }
    }
    return java::fr_num(true);
}

double ShoveTraceAlgo::check(board::RoutingBoard* p_board, geometry::planar::LineSegment* p_line_segment, bool p_shove_to_the_left, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_type, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_board->search_tree_manager->get_default_tree());
    if (search_tree->is_clearance_compensation_used()) {
        (p_trace_half_width += search_tree->clearance_compensation_value(java::fr_num(p_cl_type), java::fr_num(p_layer)));
    }
    geometry::planar::Polyline* segment_polyline = p_line_segment->to_polyline();
    java::Array<geometry::planar::TileShape*> trace_shapes = segment_polyline->offset_shapes(java::fr_num(p_trace_half_width));
    drop_segment_polyline(segment_polyline, p_line_segment);
    struct DropTraceShapes {
        java::Array<geometry::planar::TileShape*>& shapes;
        ~DropTraceShapes() {
            for (int32_t i = 0; i < shapes.length; ++i)
                drop_offset_shape(shapes[i]);
        }
    } drop_trace_shapes{ trace_shapes };
    if ((!java::fr_eq(trace_shapes.length, 1))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x6f\x76\x65\x54\x72\x61\x63\x65\x41\x6c\x67\x6f\x2e\x63\x68\x65\x63\x6b\x3a\x20\x74\x72\x61\x63\x65\x5f\x73\x68\x61\x70\x65\x20\x63\x6f\x75\x6e\x74\x20\x31\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
        return java::fr_num(0);
    }
    geometry::planar::TileShape* trace_shape = java::narrow<geometry::planar::TileShape*>(trace_shapes[0]);
    if (trace_shape->is_empty()) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x6f\x76\x65\x54\x72\x61\x63\x65\x41\x6c\x67\x6f\x2e\x63\x68\x65\x63\x6b\x3a\x20\x74\x72\x61\x63\x65\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 42));
        return java::fr_num(0);
    }
    if (!trace_shape->is_contained_in(p_board->get_bounding_box())) {
        return java::fr_num(0);
    }
    board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(p_line_segment, trace_shape, p_shove_to_the_left));
    std::unique_ptr<board::CalcFromSide, void (*)(board::CalcFromSide*)> from_side_owner(from_side, [](board::CalcFromSide* p_from_side) {
        delete p_from_side->border_intersection;
        delete p_from_side;
    });
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(trace_shape, p_layer, p_net_no_arr, p_cl_type, from_side, p_board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(trace_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    bool obstacles_shovable = java::fr_num(shape_entries->store_items(obstacles, java::fr_num(false), java::fr_num(true)));
    if ((!obstacles_shovable || shape_entries->trace_tails_in_shape())) {
        return java::fr_num(0);
    }
    int32_t trace_piece_count = java::fr_num(shape_entries->substitute_trace_count());
    if ((java::fr_cmp(shape_entries->stack_depth(), 1) > 0)) {
        return java::fr_num(0);
    }
    geometry::planar::FloatPoint* start_corner_appprox = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->start_point_approx());
    geometry::planar::FloatPoint* end_corner_appprox = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->end_point_approx());
    std::unique_ptr<geometry::planar::FloatPoint> start_corner_owner(start_corner_appprox);
    std::unique_ptr<geometry::planar::FloatPoint> end_corner_owner(end_corner_appprox);
    double segment_length = java::fr_num(end_corner_appprox->distance(java::narrow<geometry::planar::FloatPoint*>(start_corner_appprox)));
    rules::ClearanceMatrix* cl_matrix = java::narrow<rules::ClearanceMatrix*>(p_board->rules->clearance_matrix);
    double result = java::fr_num(java::lang::Integer::MAX_VALUE);
    for (auto* fr_fe_curr_shove_via : java::iterate(shape_entries->shove_via_list)) {
        board::Via* curr_shove_via = java::narrow<board::Via*>(fr_fe_curr_shove_via);
{
        if (curr_shove_via->shares_net_no(p_net_no_arr)) {
            continue;
        }
        bool shove_via_ok = java::fr_num(false);
        if ((java::fr_cmp(p_max_via_recursion_depth, 0) > 0)) {
            java::Array<geometry::planar::IntPoint*> new_via_center = board::MoveDrillItemAlgo::try_shove_via_points(java::narrow<geometry::planar::TileShape*>(trace_shape), java::fr_num(p_layer), java::narrow<board::Via*>(curr_shove_via), java::fr_num(p_cl_type), java::fr_num(false), java::narrow<board::RoutingBoard*>(p_board));
            if ((java::fr_cmp(new_via_center.length, 0) <= 0)) {
                return java::fr_num(0);
            }
            geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(new_via_center[0]->difference_by(curr_shove_via->get_center()));
            java::util::Collection<board::Item*>* ignore_items = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
            (java::fr_assign(shove_via_ok, board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(curr_shove_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(p_max_recursion_depth), java::fr_num((p_max_via_recursion_depth - 1)), ignore_items, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr))));
            delete ignore_items;
            if (delta != geometry::planar::Vector::ZERO)
                delete delta;
        }
        if (!shove_via_ok) {
            geometry::planar::FloatPoint* via_center_appprox = java::narrow<geometry::planar::FloatPoint*>(curr_shove_via->get_center()->to_float());
            double projection = java::fr_num(start_corner_appprox->scalar_product(java::narrow<geometry::planar::FloatPoint*>(end_corner_appprox), java::narrow<geometry::planar::FloatPoint*>(via_center_appprox)));
            delete via_center_appprox;
            (projection /= segment_length);
            geometry::planar::IntBox* via_box = java::narrow<geometry::planar::IntBox*>(curr_shove_via->get_tree_shape_on_layer(java::narrow<board::ShapeSearchTree*>(search_tree), java::fr_num(p_layer))->bounding_box());
            double via_radius = java::fr_num((0.5 * via_box->max_width()));
            double curr_ok_lenght = java::fr_num(((projection - via_radius) - p_trace_half_width));
            if (!search_tree->is_clearance_compensation_used()) {
                (curr_ok_lenght -= cl_matrix->value(java::fr_num(p_cl_type), java::fr_num(curr_shove_via->clearance_class_no()), java::fr_num(p_layer)));
            }
            if ((java::fr_cmp(curr_ok_lenght, 0) <= 0)) {
                return java::fr_num(0);
            }
            (java::fr_assign(result, java::lang::Math::min(result, curr_ok_lenght)));
        }
    }
    }
    if (java::fr_eq(trace_piece_count, 0)) {
        return java::fr_num(result);
    }
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        return java::fr_num(0);
    }
    geometry::planar::Direction* line_direction = java::narrow<geometry::planar::Direction*>(p_line_segment->get_line()->direction());
    for (; ; ) {
        board::PolylineTrace* curr_substitute_trace = java::narrow<board::PolylineTrace*>(shape_entries->next_substitute_trace_piece());
        if (java::fr_eq(curr_substitute_trace, nullptr)) {
            break;
        }
        std::unique_ptr<board::PolylineTrace, void (*)(board::PolylineTrace*)> substitute_owner(curr_substitute_trace, &board::ShapeTraceEntries::discard_substitute_trace_piece);
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->tile_shape_count()) < 0); ++i) {
            geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(curr_substitute_trace->polyline(), (i + 1)));
            std::unique_ptr<geometry::planar::LineSegment, void (*)(geometry::planar::LineSegment*)> base_segment_owner(curr_line_segment, [](geometry::planar::LineSegment* p_segment) { drop_line_segment(p_segment, false); });
            std::unique_ptr<geometry::planar::LineSegment, void (*)(geometry::planar::LineSegment*)> opposite_segment_owner(nullptr, [](geometry::planar::LineSegment* p_segment) { drop_line_segment(p_segment, true); });
            if (p_shove_to_the_left) {
                (java::fr_assign(curr_line_segment, curr_line_segment->opposite()));
                opposite_segment_owner.reset(curr_line_segment);
            }
            bool is_in_front = java::fr_num(curr_line_segment->get_line()->direction()->equals(java::narrow<geometry::planar::Direction*>(line_direction)));
            if (is_in_front) {
                double shove_ok_length = java::fr_num(ShoveTraceAlgo::check(java::narrow<board::RoutingBoard*>(p_board), java::narrow<geometry::planar::LineSegment*>(curr_line_segment), java::fr_num(p_shove_to_the_left), java::fr_num(p_layer), curr_substitute_trace->net_no_arr, java::fr_num(curr_substitute_trace->get_half_width()), java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num((p_max_recursion_depth - 1)), java::fr_num(p_max_via_recursion_depth)));
                if ((java::fr_cmp(shove_ok_length, java::lang::Integer::MAX_VALUE) < 0)) {
                    if ((java::fr_cmp(shove_ok_length, 0) <= 0)) {
                        return java::fr_num(0);
                    }
                    std::unique_ptr<geometry::planar::FloatPoint> curr_start(curr_line_segment->start_point_approx());
                    std::unique_ptr<geometry::planar::FloatPoint> curr_end(curr_line_segment->end_point_approx());
                    double projection = java::fr_num(java::lang::Math::min(start_corner_appprox->scalar_product(java::narrow<geometry::planar::FloatPoint*>(end_corner_appprox), curr_start.get()), start_corner_appprox->scalar_product(java::narrow<geometry::planar::FloatPoint*>(end_corner_appprox), curr_end.get())));
                    (projection /= segment_length);
                    double curr_ok_length = java::fr_num((((shove_ok_length + projection) - p_trace_half_width) - curr_substitute_trace->get_half_width()));
                    if (search_tree->is_clearance_compensation_used()) {
                        (curr_ok_length -= search_tree->clearance_compensation_value(java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num(p_layer)));
                    } else {
                        (curr_ok_length -= cl_matrix->value(java::fr_num(p_cl_type), java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num(p_layer)));
                    }
                    if ((java::fr_cmp(curr_ok_length, 0) <= 0)) {
                        return java::fr_num(0);
                    }
                    (java::fr_assign(result, java::lang::Math::min(curr_ok_length, result)));
                }
                break;
            }
        }
    }
    return java::fr_num(result);
}

bool ShoveTraceAlgo::insert(geometry::planar::TileShape* p_trace_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth) {
    if (p_trace_shape->is_empty()) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x6f\x76\x65\x54\x72\x61\x63\x65\x41\x75\x78\x2e\x69\x6e\x73\x65\x72\x74\x3a\x20\x70\x5f\x74\x72\x61\x63\x65\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 44));
        return java::fr_num(true);
    }
    if (!p_trace_shape->is_contained_in(board->get_bounding_box())) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(board->get_outline()));
        return java::fr_num(false);
    }
    if (!board::MoveDrillItemAlgo::shove_vias(java::narrow<geometry::planar::TileShape*>(p_trace_shape), java::narrow<board::CalcFromSide*>(p_from_side), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type), p_ignore_items, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(true), java::narrow<board::RoutingBoard*>(this->board))) {
        return java::fr_num(false);
    }
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(p_trace_shape, p_layer, p_net_no_arr, p_cl_type, p_from_side, this->board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_trace_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    {
        std::unique_ptr<java::util::Collection<board::Item*>> ignore_items(this->get_ignore_items_at_tie_pins(java::narrow<geometry::planar::TileShape*>(p_trace_shape), java::fr_num(p_layer), p_net_no_arr));
        obstacles->removeAll(ignore_items.get());
    }
    bool obstacles_shovable = java::fr_num(shape_entries->store_items(obstacles, java::fr_num(false), java::fr_num(true)));
    if (!shape_entries->shove_via_list->isEmpty()) {
        (java::fr_assign(obstacles_shovable, false));
        auto* via_it = shape_entries->shove_via_list->iterator();
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(java::narrow<board::Via*>(via_it->next())));
        delete via_it;
        return java::fr_num(false);
    }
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
    bool is_orthogonal_mode = java::fr_num((java::narrow<geometry::planar::IntBox*>(p_trace_shape) != nullptr));
    for (; ; ) {
        board::PolylineTrace* curr_substitute_trace = java::narrow<board::PolylineTrace*>(shape_entries->next_substitute_trace_piece());
        if (java::fr_eq(curr_substitute_trace, nullptr)) {
            break;
        }
        std::unique_ptr<board::PolylineTrace, void (*)(board::PolylineTrace*)> substitute_owner(curr_substitute_trace, &board::ShapeTraceEntries::discard_substitute_trace_piece);
        if (curr_substitute_trace->first_corner()->equals(curr_substitute_trace->last_corner())) {
            continue;
        }
        if ((java::fr_cmp(p_max_spring_over_recursion_depth, 0) > 0)) {
            geometry::planar::Polyline* new_polyline = java::narrow<geometry::planar::Polyline*>(this->spring_over(java::narrow<geometry::planar::Polyline*>(curr_substitute_trace->polyline()), java::fr_num(curr_substitute_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree))), java::fr_num(p_layer), curr_substitute_trace->net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), java::fr_num(false), java::fr_num(p_max_spring_over_recursion_depth), nullptr));
            if (java::fr_eq(new_polyline, nullptr)) {
                return java::fr_num(false);
            }
            if ((!java::fr_eq(new_polyline, curr_substitute_trace->polyline()))) {
                --p_max_spring_over_recursion_depth;
                curr_substitute_trace->change(java::narrow<geometry::planar::Polyline*>(new_polyline));
            }
        }
        java::Array<int32_t> curr_net_no_arr = curr_substitute_trace->net_no_arr;
        for (int32_t i = 0; (java::fr_cmp(i, curr_substitute_trace->tile_shape_count()) < 0); ++i) {
            board::CalcShapeAndFromSide* curr = java::narrow<board::CalcShapeAndFromSide*>(new board::CalcShapeAndFromSide(curr_substitute_trace, i, is_orthogonal_mode, false));
            std::unique_ptr<board::CalcShapeAndFromSide> curr_owner(curr);
            if (!this->insert(java::narrow<geometry::planar::TileShape*>(curr->shape), java::narrow<board::CalcFromSide*>(curr->from_side), java::fr_num(p_layer), curr_net_no_arr, java::fr_num(curr_substitute_trace->clearance_class_no()), p_ignore_items, java::fr_num((p_max_recursion_depth - 1)), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth))) {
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
        geometry::planar::IntOctagon* clip_area = this->board->changed_area->get_area(java::fr_num(p_layer));
        curr_substitute_trace->normalize(clip_area);
        geometry::planar::free_offset_shape(clip_area);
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

java::util::Collection<board::Item*>* ShoveTraceAlgo::get_ignore_items_at_tie_pins(geometry::planar::TileShape* p_trace_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr) {
    java::util::Collection<board::SearchTreeObject*>* overlaps = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(this->board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(p_trace_shape), java::fr_num(p_layer)));
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_object : java::iterate(overlaps)) {
        board::SearchTreeObject* curr_object = java::narrow<board::SearchTreeObject*>(fr_fe_curr_object);
{
        if ((java::narrow<board::Pin*>(curr_object) != nullptr)) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(curr_object));
            if (curr_pin->shares_net_no(p_net_no_arr)) {
                std::unique_ptr<java::util::TreeSet<board::Item*>> contacts(curr_pin->get_all_contacts(java::fr_num(p_layer)));
                result->addAll(contacts.get());
            }
        }
    }
    }
    delete overlaps;
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

geometry::planar::Polyline* ShoveTraceAlgo::spring_over(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_over_connected_pins, int32_t p_recursion_depth, java::util::TreeSet<board::Pin*>* p_contact_pins) {
    board::Item* found_obstacle = nullptr;
    geometry::planar::IntBox* found_obstacle_bounding_box = nullptr;
    auto drop_drill_box = [](board::Item* p_item, geometry::planar::IntBox* p_box) {
        if (p_box == nullptr || p_box == geometry::planar::IntBox::EMPTY || java::narrow<board::DrillItem*>(p_item) == nullptr)
            return;
        delete p_box->ll;
        delete p_box->ur;
        delete p_box;
    };
    struct DropFoundBox {
        board::Item*& item;
        geometry::planar::IntBox*& box;
        decltype(drop_drill_box)& drop;
        ~DropFoundBox() { drop(item, box); }
    } drop_found_box{found_obstacle, found_obstacle_bounding_box, drop_drill_box};
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    java::Array<int32_t> check_net_no_arr;
    if (java::fr_eq(p_contact_pins, nullptr)) {
        (java::fr_assign(check_net_no_arr, p_net_no_arr));
    } else {
        (java::fr_assign(check_net_no_arr, java::Array<int32_t>(0)));
    }
    for (int32_t i = 0; (java::fr_cmp(i, (p_polyline->arr.length - 2)) < 0); ++i) {
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(p_polyline->offset_shape(java::fr_num(p_half_width), java::fr_num(i)));
        java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(p_layer), check_net_no_arr, java::fr_num(p_cl_type)));
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(obstacles->iterator());
        std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
        std::unique_ptr<java::util::Iterator<board::Item*>> it_owner(it);
        struct DropShape {
            geometry::planar::TileShape* shape;
            ~DropShape() { drop_offset_shape(shape); }
        } drop_curr_shape{curr_shape};
        while (it->hasNext()) {
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                bool is_obstacle;
                if (curr_item->shares_net_no(p_net_no_arr)) {
                    (java::fr_assign(is_obstacle, (((java::narrow<board::Pin*>(curr_item) != nullptr) && (!java::fr_eq(p_contact_pins, nullptr))) && !p_contact_pins->contains(curr_item))));
                } else                 if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                    (java::fr_assign(is_obstacle, java::narrow<board::ConductionArea*>(curr_item)->get_is_obstacle()));
                } else                 if (((java::narrow<board::ViaObstacleArea*>(curr_item) != nullptr) || (java::narrow<board::ComponentObstacleArea*>(curr_item) != nullptr))) {
                    (java::fr_assign(is_obstacle, false));
                } else                 if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
                    if (curr_item->is_shove_fixed()) {
                        (java::fr_assign(is_obstacle, true));
                        if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
                            java::util::Collection<board::Item*>* curr_contacts = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_normal_contacts());
                            std::unique_ptr<java::util::Collection<board::Item*>> curr_contacts_owner(curr_contacts);
                            for (auto* fr_fe_curr_contact : java::iterate(curr_contacts)) {
                                board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                                if (curr_contact->shares_net_no(p_net_no_arr)) {
                                    (java::fr_assign(is_obstacle, false));
                                }
                            }
                            }
                        }
                    } else {
                        (java::fr_assign(is_obstacle, false));
                    }
                } else {
                    (java::fr_assign(is_obstacle, !curr_item->is_route()));
                }
                if (is_obstacle) {
                    if (java::fr_eq(found_obstacle, nullptr)) {
                        (java::fr_assign(found_obstacle, curr_item));
                        (java::fr_assign(found_obstacle_bounding_box, curr_item->bounding_box()));
                    } else                     if ((!java::fr_eq(found_obstacle, curr_item))) {
                        geometry::planar::IntBox* curr_item_bounding_box = java::narrow<geometry::planar::IntBox*>(curr_item->bounding_box());
                        if (found_obstacle_bounding_box->intersects(curr_item_bounding_box)) {
                            if (curr_item_bounding_box->contains(java::narrow<geometry::planar::RegularTileShape*>(found_obstacle_bounding_box))) {
                                drop_drill_box(found_obstacle, found_obstacle_bounding_box);
                                (java::fr_assign(found_obstacle, curr_item));
                                (java::fr_assign(found_obstacle_bounding_box, curr_item_bounding_box));
                                (java::fr_assign(curr_item_bounding_box, nullptr));
                            } else                             if (!found_obstacle_bounding_box->contains(java::narrow<geometry::planar::RegularTileShape*>(curr_item_bounding_box))) {
                                drop_drill_box(curr_item, curr_item_bounding_box);
                                return nullptr;
                            }
                        }
                        drop_drill_box(curr_item, curr_item_bounding_box);
                    }
                }
            }
        if ((!java::fr_eq(found_obstacle, nullptr))) {
            break;
        }
    }
    if (java::fr_eq(found_obstacle, nullptr)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    if ((((java::fr_cmp(p_recursion_depth, 0) <= 0) || (java::narrow<board::BoardOutline*>(found_obstacle) != nullptr)) || ((java::narrow<board::Trace*>(found_obstacle) != nullptr) && !found_obstacle->is_shove_fixed()))) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(found_obstacle));
        return nullptr;
    }
    bool try_spring_over = java::fr_num(true);
    if (!p_over_connected_pins) {
        java::util::Collection<board::Item*>* contacts_on_layer = java::narrow<java::util::Collection<board::Item*>*>(found_obstacle->get_all_contacts(java::fr_num(p_layer)));
        std::unique_ptr<java::util::Collection<board::Item*>> contacts_on_layer_owner(contacts_on_layer);
        for (auto* fr_fe_curr_contact : java::iterate(contacts_on_layer)) {
            board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
            if ((java::narrow<board::Trace*>(curr_contact) != nullptr)) {
                (java::fr_assign(try_spring_over, false));
                break;
            }
        }
        }
    }
    geometry::planar::ConvexShape* obstacle_shape = nullptr;
    if (try_spring_over) {
        if (((java::narrow<board::ObstacleArea*>(found_obstacle) != nullptr) || (java::narrow<board::Trace*>(found_obstacle) != nullptr))) {
            if (java::fr_eq(found_obstacle->tree_shape_count(java::narrow<datastructures::ShapeTree*>(search_tree)), 1)) {
                (java::fr_assign(obstacle_shape, found_obstacle->get_tree_shape(java::narrow<datastructures::ShapeTree*>(search_tree), java::fr_num(0))));
            } else {
                (java::fr_assign(try_spring_over, false));
            }
        } else         if ((java::narrow<board::DrillItem*>(found_obstacle) != nullptr)) {
            board::DrillItem* found_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(found_obstacle));
            (java::fr_assign(obstacle_shape, found_drill_item->get_tree_shape_on_layer(java::narrow<board::ShapeSearchTree*>(search_tree), java::fr_num(p_layer))));
        }
    }
    if (!try_spring_over) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(found_obstacle));
        return nullptr;
    }
    geometry::planar::TileShape* offset_shape = nullptr;
    auto drop_fresh_shape = [&](geometry::planar::TileShape* p_shape) {
        if (p_shape != nullptr && p_shape != obstacle_shape)
            geometry::planar::free_offset_shape(p_shape);
    };
    auto replace_offset = [&](geometry::planar::TileShape* p_next) {
        // a simplex returns its cached bounding box and octagon
        if (geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(offset_shape)) {
            if (p_next == simplex->precalculated_bounding_box)
                simplex->precalculated_bounding_box = nullptr;
            if (p_next == simplex->precalculated_bounding_octagon)
                simplex->precalculated_bounding_octagon = nullptr;
        }
        if (p_next != offset_shape)
            drop_fresh_shape(offset_shape);
        (java::fr_assign(offset_shape, p_next));
    };
    if (search_tree->is_clearance_compensation_used()) {
        int32_t offset = java::fr_num((p_half_width + 1));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(obstacle_shape->enlarge(offset))));
    } else {
        int32_t offset = java::fr_num((p_half_width + 1));
        double half_cl_offset = java::fr_num((0.5 * board->clearance_value(java::fr_num(found_obstacle->clearance_class_no()), java::fr_num(p_cl_type), java::fr_num(p_layer))));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(obstacle_shape->enlarge((offset + half_cl_offset)))));
        replace_offset(java::narrow<geometry::planar::TileShape*>(offset_shape->enlarge(half_cl_offset)));
    }
    if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        replace_offset(offset_shape->bounding_box());
    } else     if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
        replace_offset(offset_shape->bounding_octagon());
    }
    struct DropOffset {
        geometry::planar::TileShape*& shape;
        geometry::planar::ConvexShape* keep;
        ~DropOffset() {
            if (shape == nullptr || shape == keep)
                return;
            // the result takes over the border lines of a simplex
            if (geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(shape)) {
                simplex->delete_precalculated();
                delete simplex;
            } else {
                geometry::planar::free_offset_shape(shape);
            }
        }
    } drop_offset{offset_shape, obstacle_shape};
    if ((offset_shape->contains_inside(java::narrow<geometry::planar::Point*>(p_polyline->first_corner())) || offset_shape->contains_inside(java::narrow<geometry::planar::Point*>(p_polyline->last_corner())))) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(found_obstacle));
        return nullptr;
    }
    java::Array<java::Array<int32_t>> entries = offset_shape->entrance_points(java::narrow<geometry::planar::Polyline*>(p_polyline));
    if (java::fr_eq(entries.length, 0)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    if ((java::fr_cmp(entries.length, 2) < 0)) {
        this->board->set_shove_failing_obstacle(java::narrow<board::Item*>(found_obstacle));
        return nullptr;
    }
    java::Array<geometry::planar::Polyline*> pieces = offset_shape->cutout(p_polyline);
    int32_t first_intersection_side_no = java::fr_num(entries[0][1]);
    int32_t last_intersection_side_no = java::fr_num(entries[(entries.length - 1)][1]);
    int32_t first_intersection_line_no = java::fr_num(entries[0][0]);
    int32_t last_intersection_line_no = java::fr_num(entries[(entries.length - 1)][0]);
    int32_t side_diff = java::fr_num((last_intersection_side_no - first_intersection_side_no));
    if ((java::fr_cmp(side_diff, 0) < 0)) {
        (side_diff += offset_shape->border_line_count());
    } else     if (java::fr_eq(side_diff, 0)) {
        geometry::planar::FloatPoint* compare_corner = java::narrow<geometry::planar::FloatPoint*>(offset_shape->corner_approx(first_intersection_side_no));
        geometry::planar::Line* first_border = java::narrow<geometry::planar::Line*>(offset_shape->border_line(java::fr_num(first_intersection_side_no)));
        geometry::planar::Line* second_border = java::narrow<geometry::planar::Line*>(offset_shape->border_line(java::fr_num(last_intersection_side_no)));
        geometry::planar::FloatPoint* first_intersection = java::narrow<geometry::planar::FloatPoint*>(p_polyline->arr[first_intersection_line_no]->intersection_approx(first_border));
        geometry::planar::FloatPoint* second_intersection = java::narrow<geometry::planar::FloatPoint*>(p_polyline->arr[last_intersection_line_no]->intersection_approx(second_border));
        if ((java::fr_cmp(compare_corner->distance(java::narrow<geometry::planar::FloatPoint*>(second_intersection)), compare_corner->distance(java::narrow<geometry::planar::FloatPoint*>(first_intersection))) < 0)) {
            (side_diff += offset_shape->border_line_count());
        }
        delete first_intersection;
        delete second_intersection;
        // a simplex caches its corners and keeps its border lines
        if (java::narrow<geometry::planar::RegularTileShape*>(offset_shape) != nullptr) {
            delete compare_corner;
            geometry::planar::free_owned_line(first_border);
            geometry::planar::free_owned_line(second_border);
        }
    }
    java::Array<geometry::planar::Line*> substitute_lines = java::Array<geometry::planar::Line*>((side_diff + 3));
    (java::fr_assign(substitute_lines[0], p_polyline->arr[first_intersection_line_no]));
    int32_t curr_edge_line_no = java::fr_num(first_intersection_side_no);
    for (int32_t i = 1; (java::fr_cmp(i, (side_diff + 1)) <= 0); ++i) {
        (java::fr_assign(substitute_lines[i], offset_shape->border_line(java::fr_num(curr_edge_line_no))));
        if (java::fr_eq(curr_edge_line_no, (offset_shape->border_line_count() - 1))) {
            (java::fr_assign(curr_edge_line_no, 0));
        } else {
            ++curr_edge_line_no;
        }
    }
    (java::fr_assign(substitute_lines[(side_diff + 2)], p_polyline->arr[last_intersection_line_no]));
    geometry::planar::Polyline* substitute_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(substitute_lines));
    geometry::planar::Polyline* result = java::narrow<geometry::planar::Polyline*>(substitute_polyline);
    std::unordered_set<geometry::planar::Line*> freed_lines;
    if ((java::fr_cmp(pieces.length, 0) > 0)) {
        (java::fr_assign(result, pieces[0]->combine(java::narrow<geometry::planar::Polyline*>(substitute_polyline))));
    }
    if ((java::fr_cmp(pieces.length, 1) > 0)) {
        geometry::planar::Polyline* combined = java::narrow<geometry::planar::Polyline*>(result->combine(java::narrow<geometry::planar::Polyline*>(pieces[1])));
        if (combined != result && result != substitute_polyline && result != p_polyline && result != pieces[0])
            geometry::planar::free_unkept_polyline(result, combined, p_polyline, nullptr, &freed_lines);
        (java::fr_assign(result, combined));
    }
    if (substitute_polyline != result && substitute_polyline != p_polyline)
        geometry::planar::free_unkept_polyline(substitute_polyline, result, p_polyline, nullptr, &freed_lines);
    for (int32_t i = 0; (java::fr_cmp(i, pieces.length) < 0); ++i) {
        if (pieces[i] != result && pieces[i] != p_polyline)
            geometry::planar::free_unkept_polyline(pieces[i], result, p_polyline, nullptr, &freed_lines);
    }
    geometry::planar::Polyline* sprung = java::narrow<geometry::planar::Polyline*>(this->spring_over(java::narrow<geometry::planar::Polyline*>(result), java::fr_num(p_half_width), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type), java::fr_num(p_over_connected_pins), java::fr_num((p_recursion_depth - 1)), p_contact_pins));
    if (sprung != result && result != p_polyline)
        geometry::planar::free_unkept_polyline(result, sprung, p_polyline, nullptr, &freed_lines);
    return sprung;
}

geometry::planar::Polyline* ShoveTraceAlgo::spring_over_obstacles(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::TreeSet<board::Pin*>* p_contact_pins) {
    int32_t c_max_spring_over_recursion_depth = java::fr_num(20);
    geometry::planar::Polyline* counter_clock_wise_result = java::narrow<geometry::planar::Polyline*>(this->spring_over(java::narrow<geometry::planar::Polyline*>(p_polyline), java::fr_num(p_half_width), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type), java::fr_num(true), java::fr_num(c_max_spring_over_recursion_depth), p_contact_pins));
    if (java::fr_eq(counter_clock_wise_result, p_polyline)) {
        return java::narrow<geometry::planar::Polyline*>(p_polyline);
    }
    geometry::planar::Polyline* reversed = java::narrow<geometry::planar::Polyline*>(p_polyline->reverse());
    geometry::planar::Polyline* clock_wise_result = java::narrow<geometry::planar::Polyline*>(this->spring_over(java::narrow<geometry::planar::Polyline*>(reversed), java::fr_num(p_half_width), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type), java::fr_num(true), java::fr_num(c_max_spring_over_recursion_depth), p_contact_pins));
    std::unordered_set<geometry::planar::Line*> freed_lines;
    geometry::planar::Polyline* result = nullptr;
    if (((!java::fr_eq(clock_wise_result, nullptr)) && (!java::fr_eq(counter_clock_wise_result, nullptr)))) {
        if ((java::fr_cmp(clock_wise_result->length_approx(), counter_clock_wise_result->length_approx()) <= 0)) {
            (java::fr_assign(result, clock_wise_result->reverse()));
        } else {
            (java::fr_assign(result, counter_clock_wise_result));
        }
    } else     if ((!java::fr_eq(clock_wise_result, nullptr))) {
        (java::fr_assign(result, clock_wise_result->reverse()));
    } else     if ((!java::fr_eq(counter_clock_wise_result, nullptr))) {
        (java::fr_assign(result, counter_clock_wise_result));
    }
    geometry::planar::free_unkept_polyline(counter_clock_wise_result, result, p_polyline, reversed, &freed_lines);
    geometry::planar::free_unkept_polyline(clock_wise_result, result, p_polyline, reversed, &freed_lines);
    geometry::planar::free_unkept_polyline(reversed, result, p_polyline, nullptr, &freed_lines);
    return java::narrow<geometry::planar::Polyline*>(result);
}
}
