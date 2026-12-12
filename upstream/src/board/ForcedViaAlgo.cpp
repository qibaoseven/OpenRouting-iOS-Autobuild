#include "board/ForcedViaAlgo.h"
#include <memory>
#include "board/fr_package.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Limits.h"
#include "rules/ViaInfo.h"
#include "library/Padstack.h"
#include "rules/ViaInfo.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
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

namespace {
// Translated copies and bounding shapes of these are fresh; Simplex and polygons cache theirs.
bool has_fresh_bounds(geometry::planar::Shape* p_shape)
{
    return dynamic_cast<geometry::planar::Circle*>(p_shape) != nullptr || dynamic_cast<geometry::planar::IntBox*>(p_shape) != nullptr
        || dynamic_cast<geometry::planar::IntOctagon*>(p_shape) != nullptr;
}

void drop_fresh_shape(geometry::planar::Shape* p_shape, geometry::planar::IntPoint* p_shared_center)
{
    if (auto* circle = dynamic_cast<geometry::planar::Circle*>(p_shape)) {
        if (circle->center != p_shared_center)
            delete circle->center;
    } else if (auto* box = dynamic_cast<geometry::planar::IntBox*>(p_shape)) {
        delete box->ll;
        delete box->ur;
    }
    delete p_shape;
}

// the pad shape moved to the via location and its bounding tile
struct DropPadShapes {
    geometry::planar::Shape* source = nullptr;
    geometry::planar::Shape* pad = nullptr;
    geometry::planar::TileShape* tile = nullptr;
    geometry::planar::Circle* trace_circle = nullptr;
    geometry::planar::TileShape* trace_tile = nullptr;
    board::CalcFromSide* from_side = nullptr;
    ~DropPadShapes()
    {
        if (from_side != nullptr && from_side != board::CalcFromSide::NOT_CALCULATED) {
            delete from_side->border_intersection;
            delete from_side;
        }
        if (trace_tile != nullptr)
            drop_fresh_shape(trace_tile, nullptr);
        if (trace_circle != nullptr)
            drop_fresh_shape(trace_circle, trace_circle->center);
        if (pad == nullptr || !has_fresh_bounds(pad))
            return;
        if (tile != nullptr && tile != pad)
            drop_fresh_shape(tile, nullptr);
        if (pad != source)
            drop_fresh_shape(pad, nullptr);
    }
};
}

namespace board {
board::ForcedPadAlgo_CheckDrillResult* ForcedViaAlgo::check_layer(double p_via_radius, int32_t p_cl_class, bool p_attach_smd_allowed, geometry::planar::TileShape* p_room_shape, geometry::planar::Point* p_location, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board) {
    if ((java::fr_cmp(p_via_radius, 0) <= 0)) {
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::DRILLABLE);
    }
    if (!(java::narrow<geometry::planar::IntPoint*>(p_location) != nullptr)) {
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    std::unique_ptr<board::ForcedPadAlgo> forced_pad_algo(new board::ForcedPadAlgo(p_board));
    // The circle shares p_location as its center.
    std::unique_ptr<geometry::planar::Circle> via_circle(new geometry::planar::Circle(java::narrow<geometry::planar::IntPoint*>(p_location), static_cast<int32_t>(java::lang::Math::ceil(p_via_radius))));
    geometry::planar::ConvexShape* via_shape = via_circle.get();
    double check_radius = java::fr_num(((p_via_radius + (0.5 * p_board->clearance_value(java::fr_num(p_cl_class), java::fr_num(p_cl_class), java::fr_num(p_layer)))) + p_board->get_min_trace_half_width()));
    geometry::planar::TileShape* tile_shape = nullptr;
    bool is_90_degree;
    if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        (java::fr_assign(tile_shape, via_shape->bounding_box()));
        (java::fr_assign(is_90_degree, true));
    } else {
        (java::fr_assign(tile_shape, via_shape->bounding_octagon()));
        (java::fr_assign(is_90_degree, false));
    }
    // Circle::bounding_box and bounding_octagon are fresh; the octagon may cache its to_Simplex.
    struct DropTileShape {
        geometry::planar::TileShape* shape;
        ~DropTileShape() {
            if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(shape)) {
                delete box->ll;
                delete box->ur;
            } else if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(shape)) {
                geometry::planar::Simplex* cached = oct->precalculated_to_simplex;
                if (cached != nullptr && cached != geometry::planar::Simplex::EMPTY) {
                    oct->precalculated_to_simplex = nullptr;
                    cached->delete_precalculated();
                    delete cached;
                }
            }
            delete shape;
        }
    } drop_tile_shape{ tile_shape };
    std::unique_ptr<geometry::planar::FloatPoint> location_approx(p_location->to_float());
    const bool box_room_shape = java::narrow<geometry::planar::IntBox*>(p_room_shape) != nullptr;
    geometry::planar::Simplex* room_simplex = java::narrow<geometry::planar::Simplex*>(p_room_shape->to_Simplex());
    board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(ForcedViaAlgo::calculate_from_side(location_approx.get(), java::narrow<geometry::planar::TileShape*>(tile_shape), room_simplex, java::fr_num(check_radius), java::fr_num(is_90_degree)));
    if (box_room_shape) {
        for (int32_t i = 0; i < room_simplex->arr.length; ++i) {
            delete room_simplex->arr[i]->b;
            delete room_simplex->arr[i]->dir;
            delete room_simplex->arr[i];
        }
        room_simplex->delete_precalculated();
        delete room_simplex;
    }
    if (java::fr_eq(from_side, nullptr)) {
        return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE);
    }
    std::unique_ptr<board::CalcFromSide> from_side_owner(from_side);
    std::unique_ptr<geometry::planar::FloatPoint> from_side_point(from_side->border_intersection);
    board::ForcedPadAlgo_CheckDrillResult* result = java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(forced_pad_algo->check_forced_pad(java::narrow<geometry::planar::TileShape*>(tile_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_class), java::fr_num(p_attach_smd_allowed), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(false), java::narrow<datastructures::TimeLimit*>(nullptr)));
    return java::narrow<board::ForcedPadAlgo_CheckDrillResult*>(result);
}

bool ForcedViaAlgo::check(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board) {
    geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(p_location->difference_by(geometry::planar::Point::ZERO));
    std::unique_ptr<geometry::planar::Vector, void (*)(geometry::planar::Vector*)> vector_owner(translate_vector, [](geometry::planar::Vector* p_vector) {
        if (p_vector != geometry::planar::Vector::ZERO)
            delete p_vector;
    });
    int32_t calc_from_side_offset = java::fr_num(p_board->get_min_trace_half_width());
    std::unique_ptr<board::ForcedPadAlgo> forced_pad_algo(new board::ForcedPadAlgo(p_board));
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(p_via_info->get_padstack());
    for (int32_t i = via_padstack->from_layer(); (java::fr_cmp(i, via_padstack->to_layer()) <= 0); ++i) {
        geometry::planar::Shape* curr_pad_shape = java::narrow<geometry::planar::Shape*>(via_padstack->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_pad_shape, nullptr)) {
            continue;
        }
        DropPadShapes owned;
        owned.source = curr_pad_shape;
        (java::fr_assign(curr_pad_shape, java::narrow<geometry::planar::Shape*>(curr_pad_shape->translate_by(translate_vector))));
        owned.pad = curr_pad_shape;
        geometry::planar::TileShape* tile_shape = nullptr;
        if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(tile_shape, curr_pad_shape->bounding_box()));
        } else {
            (java::fr_assign(tile_shape, curr_pad_shape->bounding_octagon()));
        }
        owned.tile = tile_shape;
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(forced_pad_algo->calc_from_side(java::narrow<geometry::planar::TileShape*>(tile_shape), java::narrow<geometry::planar::Point*>(p_location), java::fr_num(i), java::fr_num(calc_from_side_offset), java::fr_num(p_via_info->get_clearance_class())));
        owned.from_side = from_side;
        if (java::fr_eq(forced_pad_algo->check_forced_pad(java::narrow<geometry::planar::TileShape*>(tile_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(i), p_net_no_arr, java::fr_num(p_via_info->get_clearance_class()), java::fr_num(p_via_info->attach_smd_allowed()), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(false), java::narrow<datastructures::TimeLimit*>(nullptr)), board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE)) {
            p_board->set_shove_failing_layer(java::fr_num(i));
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool ForcedViaAlgo::insert(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_trace_clearance_class_no, java::Array<int32_t> p_trace_pen_halfwidth_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board) {
    geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(p_location->difference_by(geometry::planar::Point::ZERO));
    std::unique_ptr<geometry::planar::Vector, void (*)(geometry::planar::Vector*)> vector_owner(translate_vector, [](geometry::planar::Vector* p_vector) {
        if (p_vector != geometry::planar::Vector::ZERO)
            delete p_vector;
    });
    int32_t calc_from_side_offset = java::fr_num(p_board->get_min_trace_half_width());
    std::unique_ptr<board::ForcedPadAlgo> forced_pad_algo(new board::ForcedPadAlgo(p_board));
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(p_via_info->get_padstack());
    for (int32_t i = via_padstack->from_layer(); (java::fr_cmp(i, via_padstack->to_layer()) <= 0); ++i) {
        geometry::planar::Shape* curr_pad_shape = java::narrow<geometry::planar::Shape*>(via_padstack->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_pad_shape, nullptr)) {
            continue;
        }
        DropPadShapes owned;
        owned.source = curr_pad_shape;
        (java::fr_assign(curr_pad_shape, java::narrow<geometry::planar::Shape*>(curr_pad_shape->translate_by(translate_vector))));
        owned.pad = curr_pad_shape;
        geometry::planar::TileShape* tile_shape = nullptr;
        geometry::planar::Circle* start_trace_circle = nullptr;
        if (((java::fr_cmp(p_trace_pen_halfwidth_arr[i], 0) > 0) && (java::narrow<geometry::planar::IntPoint*>(p_location) != nullptr))) {
            (java::fr_assign(start_trace_circle, new geometry::planar::Circle(java::narrow<geometry::planar::IntPoint*>(p_location), p_trace_pen_halfwidth_arr[i])));
        } else {
            (java::fr_assign(start_trace_circle, nullptr));
        }
        owned.trace_circle = start_trace_circle;
        geometry::planar::TileShape* start_trace_shape = nullptr;
        if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(tile_shape, curr_pad_shape->bounding_box()));
            if ((!java::fr_eq(start_trace_circle, nullptr))) {
                (java::fr_assign(start_trace_shape, start_trace_circle->bounding_box()));
            }
        } else {
            (java::fr_assign(tile_shape, curr_pad_shape->bounding_octagon()));
            if ((!java::fr_eq(start_trace_circle, nullptr))) {
                (java::fr_assign(start_trace_shape, start_trace_circle->bounding_octagon()));
            }
        }
        owned.tile = tile_shape;
        owned.trace_tile = start_trace_shape;
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(forced_pad_algo->calc_from_side(java::narrow<geometry::planar::TileShape*>(tile_shape), java::narrow<geometry::planar::Point*>(p_location), java::fr_num(i), java::fr_num(calc_from_side_offset), java::fr_num(p_via_info->get_clearance_class())));
        owned.from_side = from_side;
        if (!forced_pad_algo->forced_pad(java::narrow<geometry::planar::TileShape*>(tile_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(i), p_net_no_arr, java::fr_num(p_via_info->get_clearance_class()), java::fr_num(p_via_info->attach_smd_allowed()), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth))) {
            p_board->set_shove_failing_layer(java::fr_num(i));
            return java::fr_num(false);
        }
        if ((!java::fr_eq(start_trace_shape, nullptr))) {
            if (!forced_pad_algo->forced_pad(java::narrow<geometry::planar::TileShape*>(start_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(i), p_net_no_arr, java::fr_num(p_trace_clearance_class_no), java::fr_num(true), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth))) {
                p_board->set_shove_failing_layer(java::fr_num(i));
                return java::fr_num(false);
            }
        }
    }
    p_board->insert_via(java::narrow<library::Padstack*>(via_padstack), java::narrow<geometry::planar::Point*>(p_location), p_net_no_arr, java::fr_num(p_via_info->get_clearance_class()), java::narrow<board::FixedState*>(board::FixedState::UNFIXED), java::fr_num(p_via_info->attach_smd_allowed()));
    return java::fr_num(true);
}

board::CalcFromSide* ForcedViaAlgo::calculate_from_side(geometry::planar::FloatPoint* p_via_location, geometry::planar::TileShape* p_via_shape, geometry::planar::Simplex* p_room_shape, double p_dist, bool is_90_degree) {
    geometry::planar::IntBox* via_box = java::narrow<geometry::planar::IntBox*>(p_via_shape->bounding_box());
    struct DropViaBox {
        geometry::planar::IntBox* box;
        bool fresh;
        ~DropViaBox() {
            if (fresh) {
                delete box->ll;
                delete box->ur;
                delete box;
            }
        }
    } drop_via_box{ via_box, via_box != p_via_shape && via_box != geometry::planar::IntBox::EMPTY };
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        geometry::planar::FloatPoint* check_point = nullptr;
        double border_x;
        double border_y;
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint(p_via_location->x, (p_via_location->y - p_dist))));
            (java::fr_assign(border_x, p_via_location->x));
            (java::fr_assign(border_y, via_box->ll->y));
        } else         if (java::fr_eq(i, 1)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x + p_dist), p_via_location->y)));
            (java::fr_assign(border_x, via_box->ur->x));
            (java::fr_assign(border_y, p_via_location->y));
        } else         if (java::fr_eq(i, 2)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint(p_via_location->x, (p_via_location->y + p_dist))));
            (java::fr_assign(border_x, p_via_location->x));
            (java::fr_assign(border_y, via_box->ur->y));
        } else {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x - p_dist), p_via_location->y)));
            (java::fr_assign(border_x, via_box->ll->x));
            (java::fr_assign(border_y, p_via_location->y));
        }
        const bool check_point_inside = p_room_shape->contains(check_point);
        delete check_point;
        if (check_point_inside) {
            int32_t from_side_no;
            if (is_90_degree) {
                (java::fr_assign(from_side_no, i));
            } else {
                (java::fr_assign(from_side_no, (2 * i)));
            }
            geometry::planar::FloatPoint* curr_border_point = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(border_x, border_y));
            return java::narrow<board::CalcFromSide*>(new board::CalcFromSide(from_side_no, curr_border_point));
        }
    }
    if (is_90_degree) {
        return nullptr;
    }
    double dist = java::fr_num((p_dist / geometry::planar::Limits::sqrt2));
    double border_dist = java::fr_num((via_box->max_width() / (2 * geometry::planar::Limits::sqrt2)));
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        geometry::planar::FloatPoint* check_point = nullptr;
        double border_x;
        double border_y;
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x + dist), (p_via_location->y - dist))));
            (java::fr_assign(border_x, (p_via_location->x + border_dist)));
            (java::fr_assign(border_y, (p_via_location->y - border_dist)));
        } else         if (java::fr_eq(i, 1)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x + dist), (p_via_location->y + dist))));
            (java::fr_assign(border_x, (p_via_location->x + border_dist)));
            (java::fr_assign(border_y, (p_via_location->y + border_dist)));
        } else         if (java::fr_eq(i, 2)) {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x - dist), (p_via_location->y + dist))));
            (java::fr_assign(border_x, (p_via_location->x - border_dist)));
            (java::fr_assign(border_y, (p_via_location->y + border_dist)));
        } else {
            (java::fr_assign(check_point, new geometry::planar::FloatPoint((p_via_location->x - dist), (p_via_location->y - dist))));
            (java::fr_assign(border_x, (p_via_location->x - border_dist)));
            (java::fr_assign(border_y, (p_via_location->y - border_dist)));
        }
        const bool check_point_inside = p_room_shape->contains(check_point);
        delete check_point;
        if (check_point_inside) {
            int32_t from_side_no = java::fr_num(((2 * i) + 1));
            geometry::planar::FloatPoint* curr_border_point = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(border_x, border_y));
            return java::narrow<board::CalcFromSide*>(new board::CalcFromSide(from_side_no, curr_border_point));
        }
    }
    return nullptr;
}
}
