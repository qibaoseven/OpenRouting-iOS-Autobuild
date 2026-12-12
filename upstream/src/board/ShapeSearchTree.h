#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/MinAreaTree.h"
namespace board {
class ShapeSearchTree : public datastructures::MinAreaTree {
public:
    ShapeSearchTree(geometry::planar::ShapeBoundingDirections* p_directions, board::BasicBoard* p_board, int32_t p_compensated_clearance_class_no);
    virtual bool is_clearance_compensation_used();
    virtual int32_t clearance_compensation_value(int32_t p_clearance_class_no, int32_t p_layer);
    virtual void change_entries(board::PolylineTrace* p_obj, geometry::planar::Polyline* p_new_polyline, int32_t p_keep_at_start_count, int32_t p_keep_at_end_count);
    virtual void merge_entries_in_front(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no);
    virtual void merge_entries_at_end(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no);
    virtual void reuse_entries_after_cutout(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_start_piece, board::PolylineTrace* p_end_piece);
    virtual void overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, java::util::TreeSet<board::SearchTreeObject*>* p_obstacles);
    virtual java::util::TreeSet<board::SearchTreeObject*>* overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer);
    virtual void overlapping_tree_entries(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_tree_entries);
    virtual void overlapping_tree_entries(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_tree_entries);
    virtual void overlapping_tree_entries_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_cl_type, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_obstacle_entries);
    virtual void overlapping_objects_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_cl_type, java::util::TreeSet<board::SearchTreeObject*>* p_obstacles);
    virtual java::util::TreeSet<board::Item*>* overlapping_items_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class);
    virtual java::util::Collection<datastructures::ShapeTree_TreeEntry*>* overlapping_tree_entries_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class);
    virtual void reduce_trace_shape_at_tie_pin(board::Pin* p_tie_pin, board::PolylineTrace* p_trace);
    virtual void change_item_shape(board::Item* p_item, int32_t p_shape_no, geometry::planar::TileShape* p_new_shape);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::DrillItem* p_drill_item);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ObstacleArea* p_obstacle_area);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::BoardOutline* p_board_outline);
    virtual geometry::planar::TileShape* offset_shape(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_no);
    virtual java::Array<geometry::planar::TileShape*> offset_shapes(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_from_no, int32_t p_to_no);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::PolylineTrace* p_trace);
    virtual bool validate_entries(board::Item* p_item);
    int32_t compensated_clearance_class_no = 0;
    board::BasicBoard* board = nullptr;
    static int32_t last_generated_id_no;
    ShapeSearchTree() = default;
    virtual ~ShapeSearchTree() = default;
};
class ShapeSearchTree_EntrySortedByClearance : public virtual java::lang::Object {
public:
    ShapeSearchTree_EntrySortedByClearance(datastructures::ShapeTree_Leaf* p_leaf, int32_t p_clearance);
    virtual int32_t compareTo(board::ShapeSearchTree_EntrySortedByClearance* p_other);
    datastructures::ShapeTree_Leaf* leaf = nullptr;
    int32_t clearance = 0;
    int32_t entry_id_no = 0;
    ShapeSearchTree_EntrySortedByClearance() = default;
    virtual ~ShapeSearchTree_EntrySortedByClearance() = default;
};
}
