#include "board/RoutingBoard.h"
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/Stoppable.h"
#include "datastructures/TimeLimit.h"
#include "autoroute2/session.h"
#include "interactive/InteractiveActionThread.h"
#include "datastructures/ShapeTree.h"
#include "rules/ViaInfo.h"
#include "rules/BoardRules.h"
#include "autoroute/AutorouteControl.h"
#include "autoroute/AutorouteEngine.h"
#include "rules/Net.h"
#include "rules/ViaInfo.h"
#include "rules/BoardRules.h"
#include "datastructures/TimeLimit.h"
#include "datastructures/Stoppable.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/PolylineShape.h"
#include "interactive/Settings.h"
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
#include <vector>

namespace board {
RoutingBoard::RoutingBoard(geometry::planar::IntBox* p_bounding_box, board::LayerStructure* p_layer_structure, java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_outline_cl_class_no, rules::BoardRules* p_rules, board::Communication* p_board_communication, board::TestLevel* p_test_level) : board::BasicBoard(p_bounding_box, p_layer_structure, p_outline_shapes, p_outline_cl_class_no, p_rules, p_board_communication, p_test_level) {
    this->shove_failing_obstacle = nullptr;
    this->shove_failing_layer = -1;

}

RoutingBoard::RoutingBoard() {
    this->shove_failing_obstacle = nullptr;
    this->shove_failing_layer = -1;
}

bool RoutingBoard::remove_items_and_pull_tight(java::util::Collection<board::Item*>* p_item_list, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_delete_fixed) {
    bool result = java::fr_num(true);
    geometry::planar::IntOctagon* tidy_region = nullptr;
    bool calculate_tidy_region;
    if ((java::fr_cmp(p_tidy_width, java::lang::Integer::MAX_VALUE) < 0)) {
        (java::fr_assign(tidy_region, geometry::planar::IntOctagon::EMPTY));
        (java::fr_assign(calculate_tidy_region, (java::fr_cmp(p_tidy_width, 0) > 0)));
    } else {
        (java::fr_assign(tidy_region, nullptr));
        (java::fr_assign(calculate_tidy_region, false));
    }
    this->start_marking_changed_area();
    java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((!p_with_delete_fixed && curr_item->is_delete_fixed()) || curr_item->is_user_fixed())) {
                (java::fr_assign(result, false));
            } else {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->tile_shape_count()) < 0); ++i) {
                    geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(curr_item->get_tile_shape(java::fr_num(i)));
                    changed_area->join(curr_shape, java::fr_num(curr_item->shape_layer(java::fr_num(i))));
                    if (calculate_tidy_region) {
                        (java::fr_assign(tidy_region, tidy_region->union_(curr_shape->bounding_octagon())));
                    }
                }
                this->remove_item(java::narrow<board::Item*>(curr_item));
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    changed_nets->add(curr_item->get_net_no(java::fr_num(i)));
                }
            }
        }
    for (auto* fr_fe_curr_net_no : java::iterate(changed_nets)) {
        java::lang::Integer* curr_net_no = java::narrow<java::lang::Integer*>(fr_fe_curr_net_no);
{
        this->combine_traces(java::fr_num(curr_net_no));
    }
    }
    if (calculate_tidy_region) {
        (java::fr_assign(tidy_region, tidy_region->enlarge(java::fr_num(p_tidy_width))));
    }
    this->opt_changed_area(java::Array<int32_t>(0), java::narrow<geometry::planar::IntOctagon*>(tidy_region), java::fr_num(p_pull_tight_accuracy), nullptr, java::narrow<datastructures::Stoppable*>(nullptr), java::fr_num(this->PULL_TIGHT_TIME_LIMIT));
    return java::fr_num(result);
}

void RoutingBoard::start_marking_changed_area() {
    if (java::fr_eq(this->changed_area, nullptr)) {
        (java::fr_assign(this->changed_area, new board::ChangedArea(this->get_layer_count())));
    }
}

void RoutingBoard::join_changed_area(geometry::planar::FloatPoint* p_point, int32_t p_layer) {
    if ((!java::fr_eq(this->changed_area, nullptr))) {
        changed_area->join(p_point, java::fr_num(p_layer));
    }
}

void RoutingBoard::mark_all_changed_area() {
    this->start_marking_changed_area();
    java::Array<geometry::planar::FloatPoint*> board_corners = java::Array<geometry::planar::FloatPoint*>(4);
    (java::fr_assign(board_corners[0], this->bounding_box->ll->to_float()));
    (java::fr_assign(board_corners[1], new geometry::planar::FloatPoint(this->bounding_box->ur->x, this->bounding_box->ll->y)));
    (java::fr_assign(board_corners[2], this->bounding_box->ur->to_float()));
    (java::fr_assign(board_corners[3], new geometry::planar::FloatPoint(this->bounding_box->ll->x, this->bounding_box->ur->y)));
    for (int32_t i = 0; (java::fr_cmp(i, this->get_layer_count()) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, 4) < 0); ++j) {
            this->join_changed_area(java::narrow<geometry::planar::FloatPoint*>(board_corners[j]), java::fr_num(i));
        }
    }
}

void RoutingBoard::opt_changed_area(java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_accuracy, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit) {
    this->opt_changed_area(p_only_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(p_clip_shape), java::fr_num(p_accuracy), p_trace_cost_arr, java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::fr_num(p_time_limit), java::narrow<geometry::planar::Point*>(nullptr), java::fr_num(0));
}

void RoutingBoard::opt_changed_area(java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_accuracy, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer) {
    if (java::fr_eq(this->changed_area, nullptr)) {
        return;
    }
    if ((!java::fr_eq(p_clip_shape, geometry::planar::IntOctagon::EMPTY))) {
        board::PullTightAlgo* pull_tight_algo = java::narrow<board::PullTightAlgo*>(board::PullTightAlgo::get_instance(java::narrow<board::RoutingBoard*>(this), p_only_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(p_clip_shape), java::fr_num(p_accuracy), java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::fr_num(p_time_limit), java::narrow<geometry::planar::Point*>(p_keep_point), java::fr_num(p_keep_point_layer)));
        pull_tight_algo->opt_changed_area(p_trace_cost_arr);
    }
    this->join_graphics_update_box(java::narrow<geometry::planar::IntBox*>(changed_area->surrounding_box()));
    (java::fr_assign(this->changed_area, nullptr));
}

double RoutingBoard::check_trace_segment(geometry::planar::Point* p_from_point, geometry::planar::Point* p_to_point, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_class_no, bool p_only_not_shovable_obstacles) {
    if (p_from_point->equals(p_to_point)) {
        return java::fr_num(0);
    }
    geometry::planar::Polyline* curr_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(p_from_point, p_to_point));
    geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(curr_polyline, 1));
    double result = this->check_trace_segment(java::narrow<geometry::planar::LineSegment*>(curr_line_segment), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_trace_half_width), java::fr_num(p_cl_class_no), java::fr_num(p_only_not_shovable_obstacles));
    geometry::planar::free_polyline_segment(curr_line_segment);
    geometry::planar::free_point_polyline(curr_polyline);
    return result;
}

double RoutingBoard::check_trace_segment(geometry::planar::LineSegment* p_line_segment, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_class_no, bool p_only_not_shovable_obstacles) {
    geometry::planar::Polyline* check_polyline = java::narrow<geometry::planar::Polyline*>(p_line_segment->to_polyline());
    if ((!java::fr_eq(check_polyline->arr.length, 3))) {
        geometry::planar::free_segment_polyline(check_polyline, p_line_segment);
        return java::fr_num(0);
    }
    geometry::planar::TileShape* shape_to_check = java::narrow<geometry::planar::TileShape*>(check_polyline->offset_shape(java::fr_num(p_trace_half_width), java::fr_num(0)));
    geometry::planar::FloatPoint* from_point = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->start_point_approx());
    geometry::planar::FloatPoint* to_point = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->end_point_approx());
    double line_length = java::fr_num(to_point->distance(java::narrow<geometry::planar::FloatPoint*>(from_point)));
    double ok_length = java::fr_num(java::lang::Integer::MAX_VALUE);
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    java::util::Collection<datastructures::ShapeTree_TreeEntry*>* obstacle_entries = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(default_tree->overlapping_tree_entries_with_clearance(java::narrow<geometry::planar::ConvexShape*>(shape_to_check), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_class_no)));
    // The obstacle entries are fresh copies owned by the list.
    struct Scratch {
        geometry::planar::Polyline* polyline;
        geometry::planar::LineSegment* segment;
        geometry::planar::TileShape* shape;
        geometry::planar::FloatPoint* from;
        geometry::planar::FloatPoint* to;
        java::util::Collection<datastructures::ShapeTree_TreeEntry*>* entries;
        ~Scratch()
        {
            for (auto* entry : java::iterate(entries))
                delete entry;
            delete entries;
            delete from;
            delete to;
            geometry::planar::free_offset_shape(shape);
            geometry::planar::free_segment_polyline(polyline, segment);
        }
    } scratch{check_polyline, p_line_segment, shape_to_check, from_point, to_point, obstacle_entries};
    for (auto* fr_fe_curr_obstacle_entry : java::iterate(obstacle_entries)) {
        datastructures::ShapeTree_TreeEntry* curr_obstacle_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(fr_fe_curr_obstacle_entry);
{
        if (!(java::narrow<board::Item*>(curr_obstacle_entry->object) != nullptr)) {
            continue;
        }
        board::Item* curr_obstacle = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_obstacle_entry->object));
        if (((p_only_not_shovable_obstacles && curr_obstacle->is_route()) && !curr_obstacle->is_shove_fixed())) {
            continue;
        }
        geometry::planar::TileShape* curr_obstacle_shape = java::narrow<geometry::planar::TileShape*>(curr_obstacle_entry->object->get_tree_shape(default_tree, curr_obstacle_entry->shape_index_in_object));
        geometry::planar::TileShape* curr_offset_shape = nullptr;
        geometry::planar::FloatPoint* nearest_obstacle_point = nullptr;
        double shorten_value;
        if (default_tree->is_clearance_compensation_used()) {
            (java::fr_assign(curr_offset_shape, shape_to_check));
            (java::fr_assign(shorten_value, (p_trace_half_width + this->rules->clearance_matrix->clearance_compensation_value(java::fr_num(curr_obstacle->clearance_class_no()), java::fr_num(p_layer)))));
        } else {
            int32_t clearance_value = java::fr_num(this->clearance_value(java::fr_num(curr_obstacle->clearance_class_no()), java::fr_num(p_cl_class_no), java::fr_num(p_layer)));
            (java::fr_assign(curr_offset_shape, java::narrow<geometry::planar::TileShape*>(shape_to_check->offset(clearance_value))));
            (java::fr_assign(shorten_value, (p_trace_half_width + clearance_value)));
        }
        struct DropOffset {
            geometry::planar::TileShape* offset;
            geometry::planar::TileShape* src;
            ~DropOffset()
            {
                if (offset != src)
                    geometry::planar::free_offset_shape(offset);
            }
        } drop_offset{curr_offset_shape, shape_to_check};
        geometry::planar::TileShape* intersection = java::narrow<geometry::planar::TileShape*>(curr_obstacle_shape->intersection(curr_offset_shape));
        if (intersection->is_empty()) {
            continue;
        }
        (java::fr_assign(nearest_obstacle_point, intersection->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(from_point))));
        double projection = java::fr_num((from_point->scalar_product(java::narrow<geometry::planar::FloatPoint*>(to_point), java::narrow<geometry::planar::FloatPoint*>(nearest_obstacle_point)) / line_length));
        (java::fr_assign(projection, java::lang::Math::max(0.0, ((projection - shorten_value) - 1))));
        if ((java::fr_cmp(projection, ok_length) < 0)) {
            (java::fr_assign(ok_length, projection));
            if ((java::fr_cmp(ok_length, 0) <= 0)) {
                return java::fr_num(0);
            }
        }
    }
    }
    return java::fr_num(ok_length);
}

bool RoutingBoard::check_move_item(board::Item* p_item, geometry::planar::Vector* p_vector, java::util::Collection<board::Item*>* p_ignore_items) {
    int32_t net_count = java::fr_num(p_item->net_no_arr.length);
    if ((java::fr_cmp(net_count, 1) > 0)) {
        return java::fr_num(false);
    }
    int32_t contact_count = java::fr_num(0);
    if ((java::narrow<board::Connectable*>(p_item) != nullptr)) {
        (java::fr_assign(contact_count, p_item->get_all_contacts()->size()));
    }
    if (((java::narrow<board::Trace*>(p_item) != nullptr) && (java::fr_cmp(contact_count, 0) > 0))) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(p_ignore_items, nullptr))) {
        p_ignore_items->add(p_item);
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_item->tile_shape_count()) < 0); ++i) {
        geometry::planar::TileShape* moved_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(p_item->get_tile_shape(java::fr_num(i))->translate_by(p_vector)));
        if (!moved_shape->is_contained_in(bounding_box)) {
            return java::fr_num(false);
        }
        java::util::TreeSet<board::Item*>* obstacles = java::narrow<java::util::TreeSet<board::Item*>*>(this->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(moved_shape), java::fr_num(p_item->shape_layer(java::fr_num(i))), p_item->net_no_arr, java::fr_num(p_item->clearance_class_no())));
        for (auto* fr_fe_curr_item : java::iterate(obstacles)) {
            board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
            if ((!java::fr_eq(p_ignore_items, nullptr))) {
                if (!p_ignore_items->contains(curr_item)) {
                    if (curr_item->is_obstacle(p_item)) {
                        return java::fr_num(false);
                    }
                }
            } else             if ((!java::fr_eq(curr_item, p_item))) {
                if (curr_item->is_obstacle(p_item)) {
                    return java::fr_num(false);
                }
            }
        }
        }
    }
    return java::fr_num(true);
}

bool RoutingBoard::check_change_net(board::Item* p_item, int32_t p_new_net_no) {
    java::Array<int32_t> net_no_arr = java::Array<int32_t>(1);
    (java::fr_assign(net_no_arr[0], p_new_net_no));
    for (int32_t i = 0; (java::fr_cmp(i, p_item->tile_shape_count()) < 0); ++i) {
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(p_item->get_tile_shape(java::fr_num(i)));
        java::util::TreeSet<board::Item*>* obstacles = java::narrow<java::util::TreeSet<board::Item*>*>(this->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(p_item->shape_layer(java::fr_num(i))), net_no_arr, java::fr_num(p_item->clearance_class_no())));
        for (auto* fr_fe_curr_ob : java::iterate(obstacles)) {
            board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(fr_fe_curr_ob);
{
            if ((((!java::fr_eq(curr_ob, p_item)) && (java::narrow<board::Connectable*>(curr_ob) != nullptr)) && !java::narrow<board::Connectable*>(curr_ob)->contains_net(java::fr_num(p_new_net_no)))) {
                return java::fr_num(false);
            }
        }
        }
    }
    return java::fr_num(true);
}

bool RoutingBoard::move_drill_item(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, int32_t p_pull_tight_time_limit) {
    this->clear_shove_failing_obstacle();
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_drill_item->get_normal_contacts());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contact_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_contact = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (java::fr_eq(curr_contact->get_fixed_state(), board::FixedState::SHOVE_FIXED)) {
                curr_contact->set_fixed_state(java::narrow<board::FixedState*>(board::FixedState::UNFIXED));
            }
        }
    geometry::planar::IntOctagon* tidy_region = nullptr;
    bool calculate_tidy_region;
    if ((java::fr_cmp(p_tidy_width, java::lang::Integer::MAX_VALUE) < 0)) {
        (java::fr_assign(tidy_region, geometry::planar::IntOctagon::EMPTY));
        (java::fr_assign(calculate_tidy_region, (java::fr_cmp(p_tidy_width, 0) > 0)));
    } else {
        (java::fr_assign(tidy_region, nullptr));
        (java::fr_assign(calculate_tidy_region, false));
    }
    java::Array<int32_t> net_no_arr = p_drill_item->net_no_arr;
    this->start_marking_changed_area();
    if (!board::MoveDrillItemAlgo::insert(java::narrow<board::DrillItem*>(p_drill_item), java::narrow<geometry::planar::Vector*>(p_vector), java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::narrow<geometry::planar::IntOctagon*>(tidy_region), java::narrow<board::RoutingBoard*>(this))) {
        return java::fr_num(false);
    }
    if (calculate_tidy_region) {
        (java::fr_assign(tidy_region, tidy_region->enlarge(java::fr_num(p_tidy_width))));
    }
    java::Array<int32_t> opt_net_no_arr;
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        (java::fr_assign(opt_net_no_arr, net_no_arr));
    } else {
        (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
    }
    this->opt_changed_area(opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(tidy_region), java::fr_num(p_pull_tight_accuracy), nullptr, java::narrow<datastructures::Stoppable*>(nullptr), java::fr_num(p_pull_tight_time_limit));
    return java::fr_num(true);
}

board::Item* RoutingBoard::pick_nearest_routing_item(geometry::planar::Point* p_location, int32_t p_layer, board::Item* p_from_item) {
    geometry::planar::TileShape* point_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(p_location));
    java::util::Collection<board::Item*>* found_items = java::narrow<java::util::Collection<board::Item*>*>(this->overlapping_items(java::narrow<geometry::planar::Area*>(point_shape), java::fr_num(p_layer)));
    geometry::planar::FloatPoint* pick_location = java::narrow<geometry::planar::FloatPoint*>(p_location->to_float());
    double min_dist = java::fr_num(java::lang::Integer::MAX_VALUE);
    board::Item* nearest_item = nullptr;
    java::util::TreeSet<board::Item*>* ignore_set = nullptr;
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(found_items->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (!curr_item->is_connectable()) {
                continue;
            }
            bool candidate_found = java::fr_num(false);
            double curr_dist = java::fr_num(0);
            if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item));
                if (((java::fr_cmp(p_layer, 0) < 0) || java::fr_eq(curr_trace->get_layer(), p_layer))) {
                    if ((java::narrow<board::DrillItem*>(nearest_item) != nullptr)) {
                        continue;
                    }
                    int32_t trace_radius = java::fr_num(curr_trace->get_half_width());
                    (java::fr_assign(curr_dist, curr_trace->polyline()->distance(java::narrow<geometry::planar::FloatPoint*>(pick_location))));
                    if (((java::fr_cmp(curr_dist, min_dist) < 0) && (java::fr_cmp(curr_dist, trace_radius) <= 0))) {
                        (java::fr_assign(candidate_found, true));
                    }
                }
            } else             if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(curr_item));
                if (((java::fr_cmp(p_layer, 0) < 0) || curr_drill_item->is_on_layer(java::fr_num(p_layer)))) {
                    geometry::planar::FloatPoint* drill_item_center = java::narrow<geometry::planar::FloatPoint*>(curr_drill_item->get_center()->to_float());
                    (java::fr_assign(curr_dist, drill_item_center->distance(java::narrow<geometry::planar::FloatPoint*>(pick_location))));
                    if (((java::fr_cmp(curr_dist, min_dist) < 0) || (java::narrow<board::Trace*>(nearest_item) != nullptr))) {
                        (java::fr_assign(candidate_found, true));
                    }
                }
            } else             if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
                if ((((java::fr_cmp(p_layer, 0) < 0) || java::fr_eq(curr_area->get_layer(), p_layer)) && java::fr_eq(nearest_item, nullptr))) {
                    (java::fr_assign(candidate_found, true));
                    (java::fr_assign(curr_dist, java::lang::Integer::MAX_VALUE));
                }
            }
            if (candidate_found) {
                if ((!java::fr_eq(p_from_item, nullptr))) {
                    if (java::fr_eq(ignore_set, nullptr)) {
                        (java::fr_assign(ignore_set, p_from_item->get_connected_set(java::fr_num(-1))));
                    }
                    if (ignore_set->contains(curr_item)) {
                        continue;
                    }
                }
                (java::fr_assign(min_dist, curr_dist));
                (java::fr_assign(nearest_item, curr_item));
            }
        }
    return java::narrow<board::Item*>(nearest_item);
}

bool RoutingBoard::forced_via(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_trace_clearance_class_no, java::Array<int32_t> p_trace_pen_halfwidth_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, int32_t p_pull_tight_time_limit) {
    this->clear_shove_failing_obstacle();
    this->start_marking_changed_area();
    bool result = java::fr_num(board::ForcedViaAlgo::insert(java::narrow<rules::ViaInfo*>(p_via_info), java::narrow<geometry::planar::Point*>(p_location), p_net_no_arr, java::fr_num(p_trace_clearance_class_no), p_trace_pen_halfwidth_arr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::narrow<board::RoutingBoard*>(this)));
    if (result) {
        geometry::planar::IntOctagon* tidy_clip_shape = nullptr;
        if ((java::fr_cmp(p_tidy_width, java::lang::Integer::MAX_VALUE) < 0)) {
            (java::fr_assign(tidy_clip_shape, p_location->surrounding_octagon()->enlarge(java::fr_num(p_tidy_width))));
        } else {
            (java::fr_assign(tidy_clip_shape, nullptr));
        }
        java::Array<int32_t> opt_net_no_arr;
        if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
            (java::fr_assign(opt_net_no_arr, p_net_no_arr));
        } else {
            (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
        }
        this->opt_changed_area(opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(tidy_clip_shape), java::fr_num(p_pull_tight_accuracy), nullptr, java::narrow<datastructures::Stoppable*>(nullptr), java::fr_num(p_pull_tight_time_limit));
    }
    return java::fr_num(result);
}

geometry::planar::Point* RoutingBoard::insert_forced_trace_segment(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_check, datastructures::TimeLimit* p_time_limit) {
    if (p_from_corner->equals(p_to_corner)) {
        return java::narrow<geometry::planar::Point*>(p_to_corner);
    }
    geometry::planar::Polyline* insert_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(p_from_corner, p_to_corner));
    geometry::planar::Point* ok_point = java::narrow<geometry::planar::Point*>(this->insert_forced_trace_polyline(java::narrow<geometry::planar::Polyline*>(insert_polyline), java::fr_num(p_half_width), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth), java::fr_num(p_tidy_width), java::fr_num(p_pull_tight_accuracy), java::fr_num(p_with_check), java::narrow<datastructures::TimeLimit*>(p_time_limit)));
    geometry::planar::Point* result = nullptr;
    if (java::fr_eq(ok_point, insert_polyline->first_corner())) {
        (java::fr_assign(result, p_from_corner));
    } else     if (java::fr_eq(ok_point, insert_polyline->last_corner())) {
        (java::fr_assign(result, p_to_corner));
    } else {
        (java::fr_assign(result, ok_point));
    }
    return java::narrow<geometry::planar::Point*>(result);
}

bool RoutingBoard::check_forced_trace_polyline(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    int32_t compensated_half_width = java::fr_num((p_half_width + search_tree->clearance_compensation_value(java::fr_num(p_clearance_class_no), java::fr_num(p_layer))));
    java::Array<geometry::planar::TileShape*> trace_shapes = p_polyline->offset_shapes(java::fr_num(compensated_half_width), java::fr_num(0), java::fr_num((p_polyline->arr.length - 1)));
    struct DropOffsetShapes {
        java::Array<geometry::planar::TileShape*>& shapes;
        ~DropOffsetShapes()
        {
            for (int32_t i = 0; i < shapes.length; ++i)
                geometry::planar::free_offset_shape(shapes[i]);
        }
    } drop_offset_shapes{trace_shapes};
    bool orthogonal_mode = java::fr_num(java::fr_eq(this->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE));
    board::ShoveTraceAlgo* shove_trace_algo = java::narrow<board::ShoveTraceAlgo*>(new board::ShoveTraceAlgo(this));
    for (int32_t i = 0; (java::fr_cmp(i, trace_shapes.length) < 0); ++i) {
        geometry::planar::TileShape* curr_trace_shape = java::narrow<geometry::planar::TileShape*>(trace_shapes[i]);
        geometry::planar::TileShape* orth_box = nullptr;
        if (orthogonal_mode) {
            orth_box = java::narrow<geometry::planar::TileShape*>(curr_trace_shape->bounding_box());
            if (orth_box != curr_trace_shape)
                curr_trace_shape = orth_box;
            else
                orth_box = nullptr;
        }
        struct DropOrthBox {
            geometry::planar::TileShape* box;
            ~DropOrthBox() { geometry::planar::free_offset_shape(box); }
        } drop_orth_box{orth_box};
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(p_polyline, (i + 1), curr_trace_shape));
        bool check_shove_ok = java::fr_num(shove_trace_algo->check(java::narrow<geometry::planar::TileShape*>(curr_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::narrow<geometry::planar::Direction*>(nullptr), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth), java::narrow<datastructures::TimeLimit*>(nullptr)));
        delete from_side->border_intersection;
        delete from_side;
        if (!check_shove_ok) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

geometry::planar::Point* RoutingBoard::insert_forced_trace_polyline(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_check, datastructures::TimeLimit* p_time_limit) {
    this->clear_shove_failing_obstacle();
    geometry::planar::Point* from_corner = java::narrow<geometry::planar::Point*>(p_polyline->first_corner());
    geometry::planar::Point* to_corner = java::narrow<geometry::planar::Point*>(p_polyline->last_corner());
    if (from_corner->equals(to_corner)) {
        return java::narrow<geometry::planar::Point*>(to_corner);
    }
    if (!((java::narrow<geometry::planar::IntPoint*>(from_corner) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(to_corner) != nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x6f\x75\x74\x69\x6e\x67\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x66\x6f\x72\x63\x65\x64\x5f\x74\x72\x61\x63\x65\x5f\x73\x65\x67\x6d\x65\x6e\x74\x3a\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x73", 72));
        return java::narrow<geometry::planar::Point*>(from_corner);
    }
    this->start_marking_changed_area();
    board::Trace* picked_trace = nullptr;
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
    std::unique_ptr<board::ItemSelectionFilter> filter_owner(filter);
    java::util::TreeSet<board::Item*>* picked_items = java::narrow<java::util::TreeSet<board::Item*>*>(this->pick_items(java::narrow<geometry::planar::Point*>(from_corner), java::fr_num(p_layer), java::narrow<board::ItemSelectionFilter*>(filter)));
    std::unique_ptr<java::util::TreeSet<board::Item*>> picked_owner(picked_items);
    if (java::fr_eq(picked_items->size(), 1)) {
        std::unique_ptr<java::util::Iterator<board::Item*>> it(picked_items->iterator());
        board::Trace* curr_picked_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(java::narrow<board::Item*>(it->next())));
        if ((((curr_picked_trace->nets_equal(p_net_no_arr) && java::fr_eq(curr_picked_trace->get_half_width(), p_half_width)) && java::fr_eq(curr_picked_trace->clearance_class_no(), p_clearance_class_no)) && (java::narrow<board::PolylineTrace*>(curr_picked_trace) != nullptr))) {
            (java::fr_assign(picked_trace, curr_picked_trace));
        }
    }
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    int32_t compensated_half_width = java::fr_num((p_half_width + search_tree->clearance_compensation_value(java::fr_num(p_clearance_class_no), java::fr_num(p_layer))));
    board::ShoveTraceAlgo* shove_trace_algo = java::narrow<board::ShoveTraceAlgo*>(new board::ShoveTraceAlgo(this));
    std::unique_ptr<board::ShoveTraceAlgo> shove_trace_algo_owner(shove_trace_algo);
    geometry::planar::Polyline* new_polyline = java::narrow<geometry::planar::Polyline*>(shove_trace_algo->spring_over_obstacles(java::narrow<geometry::planar::Polyline*>(p_polyline), java::fr_num(compensated_half_width), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), nullptr));
    struct RetireTemps {
        board::RoutingBoard* board;
        geometry::planar::Polyline* callers;
        std::vector<geometry::planar::Polyline*> list;
        ~RetireTemps()
        {
            if (!board->item_list->track_dropped)
                return;
            for (geometry::planar::Polyline* lines : list) {
                if (lines != nullptr && lines != callers)
                    board->retired_polylines.push_back(lines);
            }
        }
    } temps{this, p_polyline, {new_polyline}};
    if (java::fr_eq(new_polyline, nullptr)) {
        return java::narrow<geometry::planar::Point*>(from_corner);
    }
    geometry::planar::Polyline* combined_polyline = nullptr;
    if (java::fr_eq(picked_trace, nullptr)) {
        (java::fr_assign(combined_polyline, new_polyline));
    } else {
        board::PolylineTrace* combine_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(picked_trace));
        (java::fr_assign(combined_polyline, new_polyline->combine(java::narrow<geometry::planar::Polyline*>(combine_trace->polyline()))));
        temps.list.push_back(combined_polyline);
    }
    if ((java::fr_cmp(combined_polyline->arr.length, 3) < 0)) {
        return java::narrow<geometry::planar::Point*>(from_corner);
    }
    int32_t start_shape_no = java::fr_num((combined_polyline->arr.length - new_polyline->arr.length));
    java::Array<geometry::planar::TileShape*> trace_shapes = combined_polyline->offset_shapes(java::fr_num(compensated_half_width), java::fr_num(start_shape_no), java::fr_num((combined_polyline->arr.length - 1)));
    std::vector<geometry::planar::TileShape*> extra_shapes;
    struct DropShapes {
        java::Array<geometry::planar::TileShape*>& shapes;
        std::vector<geometry::planar::TileShape*>& extra;
        ~DropShapes()
        {
            for (int32_t i = 0; i < shapes.length; ++i)
                geometry::planar::free_offset_shape(shapes[i]);
            for (geometry::planar::TileShape* shape : extra)
                geometry::planar::free_offset_shape(shape);
        }
    } drop_shapes{trace_shapes, extra_shapes};
    // only IntOctagon::bounding_box() builds a new box
    auto orth_box = [&](geometry::planar::TileShape* p_shape) {
        geometry::planar::TileShape* box = p_shape->bounding_box();
        if (box != p_shape && java::narrow<geometry::planar::IntOctagon*>(p_shape) != nullptr)
            extra_shapes.push_back(box);
        return box;
    };
    int32_t last_shape_no = java::fr_num(trace_shapes.length);
    bool orthogonal_mode = java::fr_num(java::fr_eq(this->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE));
    for (int32_t i = 0; (java::fr_cmp(i, trace_shapes.length) < 0); ++i) {
        geometry::planar::TileShape* curr_trace_shape = java::narrow<geometry::planar::TileShape*>(trace_shapes[i]);
        if (orthogonal_mode) {
            curr_trace_shape = orth_box(curr_trace_shape);
        }
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(combined_polyline, (((combined_polyline->corner_count() - trace_shapes.length) - 1) + i), curr_trace_shape));
        if (p_with_check) {
            bool check_shove_ok = java::fr_num(shove_trace_algo->check(java::narrow<geometry::planar::TileShape*>(curr_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::narrow<geometry::planar::Direction*>(nullptr), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth), java::narrow<datastructures::TimeLimit*>(p_time_limit)));
            if (!check_shove_ok) {
                delete from_side->border_intersection;
                delete from_side;
                (java::fr_assign(last_shape_no, i));
                break;
            }
        }
        bool insert_ok = java::fr_num(shove_trace_algo->insert(java::narrow<geometry::planar::TileShape*>(curr_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth)));
        delete from_side->border_intersection;
        delete from_side;
        if (!insert_ok) {
            return nullptr;
        }
    }
    geometry::planar::Point* new_corner = java::narrow<geometry::planar::Point*>(to_corner);
    if ((java::fr_cmp(last_shape_no, trace_shapes.length) < 0)) {
        geometry::planar::TileShape* last_trace_shape = java::narrow<geometry::planar::TileShape*>(trace_shapes[last_shape_no]);
        if (orthogonal_mode) {
            last_trace_shape = orth_box(last_trace_shape);
        }
        int32_t sample_width = java::fr_num((2 * this->get_min_trace_half_width()));
        geometry::planar::FloatPoint* last_corner = java::narrow<geometry::planar::FloatPoint*>(new_polyline->corner_approx(java::fr_num((last_shape_no + 1))));
        geometry::planar::FloatPoint* prev_last_corner = java::narrow<geometry::planar::FloatPoint*>(new_polyline->corner_approx(java::fr_num(last_shape_no)));
        double last_segment_length = java::fr_num(last_corner->distance(java::narrow<geometry::planar::FloatPoint*>(prev_last_corner)));
        if ((java::fr_cmp(last_segment_length, (100 * sample_width)) > 0)) {
            return java::narrow<geometry::planar::Point*>(from_corner);
        }
        int32_t shape_index = java::fr_num((((combined_polyline->corner_count() - trace_shapes.length) - 1) + last_shape_no));
        if ((java::fr_cmp(last_segment_length, sample_width) > 0)) {
            (java::fr_assign(new_polyline, new_polyline->shorten(java::fr_num((new_polyline->arr.length - ((trace_shapes.length - last_shape_no) - 1))), java::fr_num(sample_width))));
            temps.list.push_back(new_polyline);
            geometry::planar::Point* curr_last_corner = java::narrow<geometry::planar::Point*>(new_polyline->last_corner());
            if (!(java::narrow<geometry::planar::IntPoint*>(curr_last_corner) != nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x69\x6e\x73\x65\x72\x74\x5f\x66\x6f\x72\x63\x65\x64\x5f\x74\x72\x61\x63\x65\x5f\x73\x65\x67\x6d\x65\x6e\x74\x3a\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
                return java::narrow<geometry::planar::Point*>(from_corner);
            }
            (java::fr_assign(new_corner, curr_last_corner));
            if (java::fr_eq(picked_trace, nullptr)) {
                (java::fr_assign(combined_polyline, new_polyline));
            } else {
                board::PolylineTrace* combine_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(picked_trace));
                (java::fr_assign(combined_polyline, new_polyline->combine(java::narrow<geometry::planar::Polyline*>(combine_trace->polyline()))));
                temps.list.push_back(combined_polyline);
            }
            if ((java::fr_cmp(combined_polyline->arr.length, 3) < 0)) {
                return java::narrow<geometry::planar::Point*>(new_corner);
            }
            (java::fr_assign(shape_index, (combined_polyline->arr.length - 3)));
            (java::fr_assign(last_trace_shape, combined_polyline->offset_shape(java::fr_num(compensated_half_width), java::fr_num(shape_index))));
            extra_shapes.push_back(last_trace_shape);
            if (orthogonal_mode) {
                last_trace_shape = orth_box(last_trace_shape);
            }
        }
        board::CalcFromSide* from_side = java::narrow<board::CalcFromSide*>(new board::CalcFromSide(combined_polyline, shape_index, last_trace_shape));
        bool check_shove_ok = java::fr_num(shove_trace_algo->check(java::narrow<geometry::planar::TileShape*>(last_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::narrow<geometry::planar::Direction*>(nullptr), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth), java::narrow<datastructures::TimeLimit*>(p_time_limit)));
        if (!check_shove_ok) {
            delete from_side->border_intersection;
            delete from_side;
            return java::narrow<geometry::planar::Point*>(from_corner);
        }
        bool insert_ok = java::fr_num(shove_trace_algo->insert(java::narrow<geometry::planar::TileShape*>(last_trace_shape), java::narrow<board::CalcFromSide*>(from_side), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class_no), nullptr, java::fr_num(p_max_recursion_depth), java::fr_num(p_max_via_recursion_depth), java::fr_num(p_max_spring_over_recursion_depth)));
        delete from_side->border_intersection;
        delete from_side;
        if (!insert_ok) {
            java::lang::System::out.println(QString::fromUtf8("\x73\x68\x6f\x76\x65\x20\x74\x72\x61\x63\x65\x20\x66\x61\x69\x6c\x65\x64", 18));
            return nullptr;
        }
    }
    for (int32_t i = 0; (java::fr_cmp(i, new_polyline->corner_count()) < 0); ++i) {
        this->join_changed_area(java::narrow<geometry::planar::FloatPoint*>(new_polyline->corner_approx(java::fr_num(i))), java::fr_num(p_layer));
    }
    board::PolylineTrace* new_trace = java::narrow<board::PolylineTrace*>(this->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(new_polyline), java::fr_num(p_layer), java::fr_num(p_half_width), p_net_no_arr, java::fr_num(p_clearance_class_no), java::narrow<board::FixedState*>(board::FixedState::UNFIXED)));
    new_trace->combine();
    geometry::planar::IntOctagon* tidy_region = nullptr;
    if ((java::fr_cmp(p_tidy_width, java::lang::Integer::MAX_VALUE) < 0)) {
        (java::fr_assign(tidy_region, new_corner->surrounding_octagon()->enlarge(java::fr_num(p_tidy_width))));
    }
    java::Array<int32_t> opt_net_no_arr;
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        (java::fr_assign(opt_net_no_arr, p_net_no_arr));
    } else {
        (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
    }
    board::PullTightAlgo* pull_tight_algo = java::narrow<board::PullTightAlgo*>(board::PullTightAlgo::get_instance(java::narrow<board::RoutingBoard*>(this), opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(tidy_region), java::fr_num(p_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(nullptr), java::fr_num(-1), java::narrow<geometry::planar::Point*>(new_corner), java::fr_num(p_layer)));
    std::unique_ptr<board::PullTightAlgo> pull_tight_owner(pull_tight_algo);
    geometry::planar::IntOctagon* clip_area = changed_area->get_area(java::fr_num(p_layer));
    const bool normalized = new_trace->normalize(clip_area);
    geometry::planar::free_offset_shape(clip_area);
    if (normalized) {
        pull_tight_algo->split_traces_at_keep_point();
        board::ItemSelectionFilter* item_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
        std::unique_ptr<board::ItemSelectionFilter> item_filter_owner(item_filter);
        java::util::TreeSet<board::Item*>* curr_picked_items = java::narrow<java::util::TreeSet<board::Item*>*>(this->pick_items(java::narrow<geometry::planar::Point*>(new_corner), java::fr_num(p_layer), java::narrow<board::ItemSelectionFilter*>(item_filter)));
        std::unique_ptr<java::util::TreeSet<board::Item*>> curr_picked_owner(curr_picked_items);
        (java::fr_assign(new_trace, nullptr));
        if (!curr_picked_items->isEmpty()) {
            std::unique_ptr<java::util::Iterator<board::Item*>> it(curr_picked_items->iterator());
            board::Item* found_trace = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(found_trace) != nullptr)) {
                (java::fr_assign(new_trace, java::narrow<board::PolylineTrace*>(found_trace)));
            }
        }
    }
    if (((java::fr_cmp(p_tidy_width, 0) > 0) && (!java::fr_eq(new_trace, nullptr)))) {
        new_trace->pull_tight(java::narrow<board::PullTightAlgo*>(pull_tight_algo));
    }
    return java::narrow<geometry::planar::Point*>(new_corner);
}

autoroute::AutorouteEngine_AutorouteResult* RoutingBoard::autoroute(board::Item* p_item, interactive::Settings* p_settings, int32_t p_via_costs, datastructures::Stoppable* p_stoppable_thread, datastructures::TimeLimit* p_time_limit) {
    int code = autoroute2::route_item(this, p_item, p_settings, p_via_costs, dynamic_cast<interactive::InteractiveActionThread*>(p_stoppable_thread));
    if (code == 2)
        return autoroute::AutorouteEngine_AutorouteResult::ALREADY_CONNECTED;
    if (code == 1)
        return autoroute::AutorouteEngine_AutorouteResult::ROUTED;
    return autoroute::AutorouteEngine_AutorouteResult::NOT_ROUTED;
}

autoroute::AutorouteEngine_AutorouteResult* RoutingBoard::fanout(board::Pin* p_pin, interactive::Settings* p_settings, int32_t p_ripup_costs, datastructures::Stoppable* p_stoppable_thread, datastructures::TimeLimit* p_time_limit) {
    int code = autoroute2::fanout_pin(this, p_pin, p_settings, p_ripup_costs, dynamic_cast<interactive::InteractiveActionThread*>(p_stoppable_thread));
    if (code == 2)
        return autoroute::AutorouteEngine_AutorouteResult::ALREADY_CONNECTED;
    if (code == 1)
        return autoroute::AutorouteEngine_AutorouteResult::ROUTED;
    return autoroute::AutorouteEngine_AutorouteResult::NOT_ROUTED;
}

bool RoutingBoard::connect_to_trace(geometry::planar::IntPoint* p_from_point, board::Trace* p_to_trace, int32_t p_pen_half_width, int32_t p_cl_type) {
    geometry::planar::Point* first_corner = java::narrow<geometry::planar::Point*>(p_to_trace->first_corner());
    geometry::planar::Point* last_corner = java::narrow<geometry::planar::Point*>(p_to_trace->last_corner());
    java::Array<int32_t> net_no_arr = p_to_trace->net_no_arr;
    if (!(java::narrow<board::PolylineTrace*>(p_to_trace) != nullptr)) {
        return java::fr_num(false);
    }
    board::PolylineTrace* to_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(p_to_trace));
    if (to_trace->polyline()->contains(java::narrow<geometry::planar::Point*>(p_from_point))) {
        return java::fr_num(true);
    }
    geometry::planar::LineSegment* projection_line = java::narrow<geometry::planar::LineSegment*>(to_trace->polyline()->projection_line(java::narrow<geometry::planar::Point*>(p_from_point)));
    if (java::fr_eq(projection_line, nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Polyline* connection_line = java::narrow<geometry::planar::Polyline*>(projection_line->to_polyline());
    if ((java::fr_eq(connection_line, nullptr) || (!java::fr_eq(connection_line->arr.length, 3)))) {
        return java::fr_num(false);
    }
    int32_t trace_layer = java::fr_num(p_to_trace->get_layer());
    if (!this->check_polyline_trace(java::narrow<geometry::planar::Polyline*>(connection_line), java::fr_num(trace_layer), java::fr_num(p_pen_half_width), p_to_trace->net_no_arr, java::fr_num(p_cl_type))) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->changed_area, nullptr))) {
        for (int32_t i = 0; (java::fr_cmp(i, connection_line->corner_count()) < 0); ++i) {
            this->changed_area->join(connection_line->corner_approx(java::fr_num(i)), java::fr_num(trace_layer));
        }
    }
    this->insert_trace(connection_line, java::fr_num(trace_layer), java::fr_num(p_pen_half_width), net_no_arr, java::fr_num(p_cl_type), java::narrow<board::FixedState*>(board::FixedState::UNFIXED));
    if (!p_from_point->equals(first_corner)) {
        board::Trace* tail = java::narrow<board::Trace*>(this->get_trace_tail(java::narrow<geometry::planar::Point*>(first_corner), java::fr_num(trace_layer), net_no_arr));
        if (((!java::fr_eq(tail, nullptr)) && !tail->is_user_fixed())) {
            this->remove_item(java::narrow<board::Item*>(tail));
        }
    }
    if (!p_from_point->equals(last_corner)) {
        board::Trace* tail = java::narrow<board::Trace*>(this->get_trace_tail(java::narrow<geometry::planar::Point*>(last_corner), java::fr_num(trace_layer), net_no_arr));
        if (((!java::fr_eq(tail, nullptr)) && !tail->is_user_fixed())) {
            this->remove_item(java::narrow<board::Item*>(tail));
        }
    }
    return java::fr_num(true);
}

bool RoutingBoard::contains_trace_tails(java::util::Collection<board::Item*>* p_items, java::Array<int32_t> p_except_net_no_arr) {
    std::unique_ptr<java::util::Iterator<board::Item*>> it(p_items->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Trace*>(curr_ob) != nullptr)) {
                board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_ob));
                if (!curr_trace->nets_equal(p_except_net_no_arr)) {
                    if (curr_trace->is_tail()) {
                        return java::fr_num(true);
                    }
                }
            }
        }
    return java::fr_num(false);
}

bool RoutingBoard::remove_trace_tails(int32_t p_net_no, board::Item_StopConnectionOption* p_stop_connection_option) {
    java::util::TreeSet<board::Item*>* stub_set = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(this->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (!curr_item->is_route()) {
            continue;
        }
        if ((!java::fr_eq(curr_item->net_count(), 1))) {
            continue;
        }
        if (((java::fr_cmp(p_net_no, 0) > 0) && (!java::fr_eq(curr_item->get_net_no(java::fr_num(0)), p_net_no)))) {
            continue;
        }
        if (curr_item->is_tail()) {
            if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
                if (java::fr_eq(p_stop_connection_option, board::Item_StopConnectionOption::VIA)) {
                    continue;
                }
                if (java::fr_eq(p_stop_connection_option, board::Item_StopConnectionOption::FANOUT_VIA)) {
                    if (curr_item->is_fanout_via(nullptr)) {
                        continue;
                    }
                }
            }
            stub_set->add(curr_item);
        }
    }
    }
    java::util::TreeSet<board::Item*>* stub_connections = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_item : java::iterate(stub_set)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        int32_t item_contact_count = java::fr_num(curr_item->get_normal_contacts()->size());
        if (java::fr_eq(item_contact_count, 1)) {
            stub_connections->addAll(curr_item->get_connection_items(java::narrow<board::Item_StopConnectionOption*>(p_stop_connection_option)));
        } else {
            stub_connections->add(curr_item);
        }
    }
    }
    if (stub_connections->isEmpty()) {
        return java::fr_num(false);
    }
    this->remove_items(stub_connections, java::fr_num(false));
    this->combine_traces(java::fr_num(p_net_no));
    return java::fr_num(true);
}

void RoutingBoard::change_conduction_is_obstacle(bool p_value) {
    if ((!java::fr_eq(this->rules->get_ignore_conduction(), p_value))) {
        return;
    }
    bool something_changed = java::fr_num(false);
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(this->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
            board::ConductionArea* curr_conduction_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
            board::Layer* curr_layer = java::narrow<board::Layer*>(layer_structure->arr[curr_conduction_area->get_layer()]);
            if ((curr_layer->is_signal && (!java::fr_eq(curr_conduction_area->get_is_obstacle(), p_value)))) {
                curr_conduction_area->set_is_obstacle(java::fr_num(p_value));
                (java::fr_assign(something_changed, true));
            }
        }
    }
    this->rules->set_ignore_conduction(java::fr_num(!p_value));
    if (something_changed) {
        this->search_tree_manager->reinsert_tree_items();
    }
}

bool RoutingBoard::reduce_nets_of_route_items() {
    bool result = java::fr_num(false);
    bool something_changed = java::fr_num(true);
    while (something_changed) {
            (java::fr_assign(something_changed, false));
            java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->item_list->start_read_object());
            std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
            for (; ; ) {
                datastructures::UndoableObjects_Storable* curr_ob = java::narrow<datastructures::UndoableObjects_Storable*>(this->item_list->read_object(it));
                if (java::fr_eq(curr_ob, nullptr)) {
                    break;
                }
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
                if (((java::fr_cmp(curr_item->net_no_arr.length, 1) <= 0) || java::fr_eq(curr_item->get_fixed_state(), board::FixedState::SYSTEM_FIXED))) {
                    continue;
                }
                if ((java::narrow<board::Via*>(curr_ob) != nullptr)) {
                    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_normal_contacts());
                    for (auto fr_fe_curr_net_no : java::iterate(curr_item->net_no_arr)) {
                        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
                        for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
                            board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                            if (!curr_contact->contains_net(java::fr_num(curr_net_no))) {
                                curr_item->remove_from_net(java::fr_num(curr_net_no));
                                (java::fr_assign(something_changed, true));
                                break;
                            }
                        }
                        }
                        if (something_changed) {
                            break;
                        }
                    }
                    }
                } else                 if ((java::narrow<board::Trace*>(curr_ob) != nullptr)) {
                    board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_ob));
                    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(curr_trace->get_start_contacts());
                    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
                        for (auto fr_fe_curr_net_no : java::iterate(curr_item->net_no_arr)) {
                            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
                            bool pin_found = java::fr_num(false);
                            for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
                                board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                                if ((java::narrow<board::Pin*>(curr_contact) != nullptr)) {
                                    (java::fr_assign(pin_found, true));
                                    if (!curr_contact->contains_net(java::fr_num(curr_net_no))) {
                                        curr_item->remove_from_net(java::fr_num(curr_net_no));
                                        (java::fr_assign(something_changed, true));
                                        break;
                                    }
                                }
                            }
                            }
                            if (!pin_found) {
                                for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
                                    board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                                    if ((!(java::narrow<board::Pin*>(curr_contact) != nullptr) && !curr_contact->contains_net(java::fr_num(curr_net_no)))) {
                                        curr_item->remove_from_net(java::fr_num(curr_net_no));
                                        (java::fr_assign(something_changed, true));
                                        break;
                                    }
                                }
                                }
                            }
                        }
                        }
                        if (something_changed) {
                            break;
                        }
                        (java::fr_assign(contacts, curr_trace->get_end_contacts()));
                    }
                    if (something_changed) {
                        break;
                    }
                }
                if (something_changed) {
                    break;
                }
            }
        }
    return java::fr_num(result);
}

board::Item* RoutingBoard::get_shove_failing_obstacle() {
    return java::narrow<board::Item*>(this->shove_failing_obstacle);
}

void RoutingBoard::set_shove_failing_obstacle(board::Item* p_item) {
    (java::fr_assign(this->shove_failing_obstacle, p_item));
}

int32_t RoutingBoard::get_shove_failing_layer() {
    return java::fr_num(this->shove_failing_layer);
}

void RoutingBoard::set_shove_failing_layer(int32_t p_layer) {
    (java::fr_assign(this->shove_failing_layer, p_layer));
}

void RoutingBoard::clear_shove_failing_obstacle() {
    (java::fr_assign(this->shove_failing_obstacle, nullptr));
    (java::fr_assign(this->shove_failing_layer, -1));
}
}
