#include "board/MoveDrillItemAlgo.h"
#include <memory>
#include "board/fr_package.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/TmpObjects.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntOctagon.h"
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
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
bool MoveDrillItemAlgo::check(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, java::util::Collection<board::Item*>* p_ignore_items, board::RoutingBoard* p_board, datastructures::TimeLimit* p_time_limit) {
    if (((!java::fr_eq(p_time_limit, nullptr)) && p_time_limit->limit_exceeded())) {
        return java::fr_num(false);
    }
    if (p_drill_item->is_shove_fixed()) {
        return java::fr_num(false);
    }
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_drill_item->get_normal_contacts());
    std::unique_ptr<java::util::Collection<board::Item*>> contact_list_owner(contact_list);
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (!((java::narrow<board::Trace*>(curr_contact) != nullptr) || (java::narrow<board::ConductionArea*>(curr_contact) != nullptr))) {
            return java::fr_num(false);
        }
    }
    }
    java::util::Collection<board::Item*>* ignore_items = nullptr;
    std::unique_ptr<java::util::Collection<board::Item*>> ignore_items_owner;
    if (java::fr_eq(p_ignore_items, nullptr)) {
        (java::fr_assign(ignore_items, new java::util::LinkedList<board::Item*>()));
        ignore_items_owner.reset(ignore_items);
    } else {
        (java::fr_assign(ignore_items, p_ignore_items));
    }
    ignore_items->add(p_drill_item);
    board::ForcedPadAlgo* forced_pad_algo = java::narrow<board::ForcedPadAlgo*>(new board::ForcedPadAlgo(p_board));
    std::unique_ptr<board::ForcedPadAlgo> forced_pad_algo_owner(forced_pad_algo);
    bool attach_allowed = java::fr_num(false);
    if ((java::narrow<board::Via*>(p_drill_item) != nullptr)) {
        (java::fr_assign(attach_allowed, java::narrow<board::Via*>(p_drill_item)->attach_allowed));
    }
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_board->search_tree_manager->get_default_tree());
    for (int32_t curr_layer = p_drill_item->first_layer(); (java::fr_cmp(curr_layer, p_drill_item->last_layer()) <= 0); ++curr_layer) {
        int32_t curr_ind = java::fr_num((curr_layer - p_drill_item->first_layer()));
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(p_drill_item->get_tree_shape(java::narrow<datastructures::ShapeTree*>(search_tree), java::fr_num(curr_ind)));
        if (java::fr_eq(curr_shape, nullptr)) {
            continue;
        }
        geometry::planar::ConvexShape* new_shape = java::narrow<geometry::planar::ConvexShape*>(java::narrow<geometry::planar::ConvexShape*>(curr_shape->translate_by(p_vector)));
        geometry::planar::TileShape* curr_tile_shape = nullptr;
        if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(curr_tile_shape, new_shape->bounding_box()));
        } else {
            (java::fr_assign(curr_tile_shape, new_shape->bounding_octagon()));
        }
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(p_drill_item->get_center(), curr_tile_shape));
        struct DropLayerShapes {
            geometry::planar::TileShape* tree_shape;
            geometry::planar::ConvexShape* moved_shape;
            geometry::planar::TileShape* tile_shape;
            board::CalcFromSide* from_side;
            ~DropLayerShapes() {
                delete from_side->border_intersection;
                delete from_side;
                geometry::planar::TileShape* moved_tile = java::narrow<geometry::planar::TileShape*>(moved_shape);
                // A Simplex caches its bounding shapes and frees them itself.
                if (tile_shape != moved_tile && java::narrow<geometry::planar::Simplex*>(moved_shape) == nullptr)
                    geometry::planar::free_offset_shape(tile_shape);
                if (moved_shape != tree_shape && moved_tile != nullptr)
                    geometry::planar::free_offset_shape(moved_tile);
            }
        } drop_layer_shapes{curr_shape, new_shape, curr_tile_shape, from_side};
        if (java::fr_eq(forced_pad_algo->check_forced_pad(java::narrow<geometry::planar::TileShape*>(curr_tile_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(curr_layer), p_drill_item->net_no_arr, java::fr_num(p_drill_item->clearance_class_no()), java::fr_num(attach_allowed), ignore_items, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(true), java::narrow<datastructures::TimeLimit*>(p_time_limit)), board::ForcedPadAlgo_CheckDrillResult::NOT_DRILLABLE)) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool MoveDrillItemAlgo::insert(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, geometry::planar::IntOctagon* p_tidy_region, board::RoutingBoard* p_board) {
    if (p_drill_item->is_shove_fixed()) {
        return java::fr_num(false);
    }
    bool attach_allowed = java::fr_num(false);
    if ((java::narrow<board::Via*>(p_drill_item) != nullptr)) {
        (java::fr_assign(attach_allowed, java::narrow<board::Via*>(p_drill_item)->attach_allowed));
    }
    board::ForcedPadAlgo* forced_pad_algo = java::narrow<board::ForcedPadAlgo*>(new board::ForcedPadAlgo(p_board));
    java::util::Collection<board::Item*>* ignore_items = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    ignore_items->add(p_drill_item);
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_board->search_tree_manager->get_default_tree());
    for (int32_t curr_layer = p_drill_item->first_layer(); (java::fr_cmp(curr_layer, p_drill_item->last_layer()) <= 0); ++curr_layer) {
        int32_t curr_ind = java::fr_num((curr_layer - p_drill_item->first_layer()));
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(p_drill_item->get_tree_shape(java::narrow<datastructures::ShapeTree*>(search_tree), java::fr_num(curr_ind)));
        if (java::fr_eq(curr_shape, nullptr)) {
            continue;
        }
        geometry::planar::ConvexShape* new_shape = java::narrow<geometry::planar::ConvexShape*>(java::narrow<geometry::planar::ConvexShape*>(curr_shape->translate_by(p_vector)));
        geometry::planar::TileShape* curr_tile_shape = nullptr;
        if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(curr_tile_shape, new_shape->bounding_box()));
        } else {
            (java::fr_assign(curr_tile_shape, new_shape->bounding_octagon()));
        }
        if ((!java::fr_eq(p_tidy_region, nullptr))) {
            (java::fr_assign(p_tidy_region, p_tidy_region->union_(curr_tile_shape->bounding_octagon())));
        }
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(p_drill_item->get_center(), curr_tile_shape));
        if (!forced_pad_algo->forced_pad(java::narrow<geometry::planar::TileShape*>(curr_tile_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(curr_layer), p_drill_item->net_no_arr, java::fr_num(p_drill_item->clearance_class_no()), java::fr_num(attach_allowed), ignore_items, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth))) {
            return java::fr_num(false);
        }
        geometry::planar::IntBox* curr_bounding_box = java::narrow<geometry::planar::IntBox*>(curr_shape->bounding_box());
        for (int32_t j = 0; (java::fr_cmp(j, 4) < 0); ++j) {
            p_board->join_changed_area(java::narrow<geometry::planar::FloatPoint*>(curr_bounding_box->corner_approx(j)), java::fr_num(curr_layer));
        }
    }
    p_drill_item->move_by(java::narrow<geometry::planar::Vector*>(p_vector));
    return java::fr_num(true);
}

bool MoveDrillItemAlgo::shove_vias(geometry::planar::TileShape* p_obstacle_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, bool p_copper_sharing_allowed, board::RoutingBoard* p_board) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_board->search_tree_manager->get_default_tree());
    board::ShapeTraceEntries* shape_entries = java::narrow<board::ShapeTraceEntries*>(new board::ShapeTraceEntries(p_obstacle_shape, p_layer, p_net_no_arr, p_cl_type, p_from_side, p_board));
    std::unique_ptr<board::ShapeTraceEntries> shape_entries_owner(shape_entries);
    java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(search_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_obstacle_shape), java::fr_num(p_layer), java::Array<int32_t>(0), java::fr_num(p_cl_type)));
    std::unique_ptr<java::util::Collection<board::Item*>> obstacles_owner(obstacles);
    if (!shape_entries->store_items(obstacles, java::fr_num(false), java::fr_num(p_copper_sharing_allowed))) {
        return java::fr_num(true);
    }
    if ((!java::fr_eq(p_ignore_items, nullptr))) {
        shape_entries->shove_via_list->removeAll(p_ignore_items);
    }
    if (shape_entries->shove_via_list->isEmpty()) {
        return java::fr_num(true);
    }
    double shape_radius = java::fr_num((0.5 * p_obstacle_shape->bounding_box()->min_width()));
    for (auto* fr_fe_curr_via : java::iterate(shape_entries->shove_via_list)) {
        board::Via* curr_via = java::narrow<board::Via*>(fr_fe_curr_via);
{
        if (curr_via->shares_net_no(p_net_no_arr)) {
            continue;
        }
        if ((java::fr_cmp(p_max_via_recursion_depth, 0) <= 0)) {
            return java::fr_num(true);
        }
        java::Array<geometry::planar::IntPoint*> try_via_centers = MoveDrillItemAlgo::try_shove_via_points(java::narrow<geometry::planar::TileShape*>(p_obstacle_shape), java::fr_num(p_layer), java::narrow<board::Via*>(curr_via), java::fr_num(p_cl_type), java::fr_num(true), java::narrow<board::RoutingBoard*>(p_board));
        geometry::planar::IntPoint* new_via_center = nullptr;
        double max_dist = java::fr_num(((0.5 * curr_via->get_shape_on_layer(java::fr_num(p_layer))->bounding_box()->max_width()) + shape_radius));
        double max_dist_square = java::fr_num((max_dist * max_dist));
        geometry::planar::IntPoint* curr_via_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(curr_via->get_center()));
        std::unique_ptr<geometry::planar::FloatPoint> check_via_center(curr_via_center->to_float());
        geometry::planar::Vector* rel_coor = nullptr;
        for (int32_t i = 0; (java::fr_cmp(i, try_via_centers.length) < 0); ++i) {
            bool try_center = java::fr_eq(i, 0);
            if (!try_center) {
                std::unique_ptr<geometry::planar::FloatPoint> try_center_float(try_via_centers[i]->to_float());
                try_center = java::fr_cmp(check_via_center->distance_square(try_center_float.get()), max_dist_square) <= 0;
            }
            if (try_center) {
                std::unique_ptr<java::util::Collection<board::Item*>> ignore_items_owner(new java::util::LinkedList<board::Item*>());
                java::util::Collection<board::Item*>* ignore_items = ignore_items_owner.get();
                if ((!java::fr_eq(p_ignore_items, nullptr))) {
                    ignore_items->addAll(p_ignore_items);
                }
                (java::fr_assign(rel_coor, try_via_centers[i]->difference_by(curr_via_center)));
                bool shove_ok = java::fr_num(MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(curr_via), java::narrow<geometry::planar::Vector*>(rel_coor), java::fr_num(p_max_recursion_depth), java::fr_num((p_max_via_recursion_depth - 1)), ignore_items, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr)));
                if (shove_ok) {
                    (java::fr_assign(new_via_center, try_via_centers[i]));
                    break;
                }
            }
        }
        if (java::fr_eq(new_via_center, nullptr)) {
            continue;
        }
        if (!MoveDrillItemAlgo::insert(java::narrow<board::DrillItem*>(curr_via), java::narrow<geometry::planar::Vector*>(rel_coor), java::fr_num(p_max_recursion_depth), java::fr_num((p_max_via_recursion_depth - 1)), java::narrow<geometry::planar::IntOctagon*>(nullptr), java::narrow<board::RoutingBoard*>(p_board))) {
            return java::fr_num(false);
        }
    }
    }
    return java::fr_num(true);
}

java::Array<geometry::planar::IntPoint*> MoveDrillItemAlgo::try_shove_via_points(geometry::planar::TileShape* p_obstacle_shape, int32_t p_layer, board::Via* p_via, int32_t p_cl_class_no, bool p_extended_check, board::RoutingBoard* p_board) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(p_board->search_tree_manager->get_default_tree());
    geometry::planar::TileShape* curr_via_shape = java::narrow<geometry::planar::TileShape*>(p_via->get_tree_shape_on_layer(java::narrow<board::ShapeSearchTree*>(search_tree), java::fr_num(p_layer)));
    if (java::fr_eq(curr_via_shape, nullptr)) {
        return java::Array<geometry::planar::IntPoint*>(0);
    }
    bool is_int_octagon = java::fr_num(p_obstacle_shape->is_IntOctagon());
    double clearance_value = java::fr_num(p_board->clearance_value(java::fr_num(p_cl_class_no), java::fr_num(p_via->clearance_class_no()), java::fr_num(p_layer)));
    double shove_distance;
    if ((java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE) || is_int_octagon)) {
        (java::fr_assign(shove_distance, (0.5 * curr_via_shape->bounding_box()->max_width())));
        if (!search_tree->is_clearance_compensation_used()) {
            (shove_distance += clearance_value);
        }
    } else {
        (java::fr_assign(shove_distance, 0));
        if (!search_tree->is_clearance_compensation_used()) {
            (shove_distance += (0.5 * clearance_value));
        }
    }
    (shove_distance += 2);
    geometry::planar::IntPoint* curr_via_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_via->get_center()));
    java::Array<geometry::planar::IntPoint*> try_via_centers;
    int32_t try_count = java::fr_num(1);
    if (java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        geometry::planar::IntBox* curr_offset_box = java::narrow<geometry::planar::IntBox*>(p_obstacle_shape->bounding_box()->offset(shove_distance));
        if (p_extended_check) {
            (java::fr_assign(try_count, 2));
        }
        (java::fr_assign(try_via_centers, curr_offset_box->nearest_border_projections(java::narrow<geometry::planar::IntPoint*>(curr_via_center), java::fr_num(try_count))));
    } else     if (is_int_octagon) {
        geometry::planar::IntOctagon* curr_offset_octagon = java::narrow<geometry::planar::IntOctagon*>(p_obstacle_shape->bounding_octagon()->enlarge(shove_distance));
        if (p_extended_check) {
            (java::fr_assign(try_count, 4));
        }
        (java::fr_assign(try_via_centers, curr_offset_octagon->nearest_border_projections(java::narrow<geometry::planar::IntPoint*>(curr_via_center), java::fr_num(try_count))));
    } else {
        geometry::planar::TileShape* curr_offset_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(p_obstacle_shape->enlarge(shove_distance)));
        if (!search_tree->is_clearance_compensation_used()) {
            (java::fr_assign(curr_via_shape, java::narrow<geometry::planar::TileShape*>(curr_via_shape->enlarge((0.5 * clearance_value)))));
        }
        if (p_extended_check) {
            (java::fr_assign(try_count, 4));
        }
        java::Array<geometry::planar::FloatPoint*> shove_deltas = curr_offset_shape->nearest_relative_outside_locations(java::narrow<geometry::planar::TileShape*>(curr_via_shape), java::fr_num(try_count));
        (java::fr_assign(try_via_centers, java::Array<geometry::planar::IntPoint*>(shove_deltas.length)));
        for (int32_t i = 0; (java::fr_cmp(i, try_via_centers.length) < 0); ++i) {
            geometry::planar::Vector* curr_delta = java::narrow<geometry::planar::Vector*>(shove_deltas[i]->round()->difference_by(geometry::planar::Point::ZERO));
            (java::fr_assign(try_via_centers[i], java::narrow<geometry::planar::IntPoint*>(curr_via_center->translate_by(curr_delta))));
        }
    }
    return try_via_centers;
}
}
