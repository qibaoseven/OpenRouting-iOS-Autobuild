#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class SearchTreeManager : public virtual java::lang::Object {
public:
    SearchTreeManager(board::BasicBoard* p_board);
    virtual void insert(board::Item* p_item);
    virtual void remove(board::Item* p_item);
    virtual board::ShapeSearchTree* get_default_tree();
    virtual bool validate_entries(board::Item* p_item);
    virtual bool is_clearance_compensation_used();
    virtual void set_clearance_compensation_used(bool p_value);
    virtual void clearance_value_changed();
    virtual void clearance_class_removed(int32_t p_no);
    virtual void reset_compensated_trees();
    virtual void reinsert_tree_items();
    virtual void remove_all_board_items();
    virtual void insert_all_board_items();
    virtual void merge_entries_in_front(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no);
    virtual void merge_entries_at_end(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no);
    virtual void change_entries(board::PolylineTrace* p_obj, geometry::planar::Polyline* p_new_polyline, int32_t p_keep_at_start_count, int32_t p_keep_at_end_count);
    virtual void reuse_entries_after_cutout(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_start_piece, board::PolylineTrace* p_end_piece);
    java::util::Collection<board::ShapeSearchTree*>* compensated_search_trees = nullptr;
    board::ShapeSearchTree* default_tree = nullptr;
    board::BasicBoard* board = nullptr;
    bool clearance_compensation_used = false;
    SearchTreeManager() = default;
    virtual ~SearchTreeManager() = default;
};
}
