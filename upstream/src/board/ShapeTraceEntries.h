#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"
#include <vector>

namespace board {
class ShapeTraceEntries : public virtual java::lang::Object {
public:
    ShapeTraceEntries(geometry::planar::TileShape* p_shape, int32_t p_layer, java::Array<int32_t> p_own_net_nos, int32_t p_cl_type, board::CalcFromSide* p_from_side, board::RoutingBoard* p_board);
    virtual bool store_items(java::util::Collection<board::Item*>* p_item_list, bool p_is_pad_check, bool p_copper_sharing_allowed);
    virtual board::PolylineTrace* next_substitute_trace_piece();
    static void discard_substitute_trace_piece(board::PolylineTrace* p_piece);
    virtual int32_t stack_depth();
    virtual int32_t substitute_trace_count();
    virtual bool trace_tails_in_shape();
    virtual void cutout_traces(java::util::Collection<board::Item*>* p_item_list);
    virtual board::Item* get_found_obstacle();
    static void cutout_trace(board::PolylineTrace* p_trace, geometry::planar::ConvexShape* p_shape, int32_t p_cl_class);
    static void fast_cutout_trace(board::PolylineTrace* p_trace, geometry::planar::Polyline* p_start_piece, geometry::planar::Polyline* p_end_piece);
    virtual bool store_trace(board::PolylineTrace* p_trace);
    virtual void search_from_side();
    virtual void resort();
    virtual bool calculate_stack_levels();
    virtual java::Array<board::ShapeTraceEntries_EntryPoint*> pop_piece();
    virtual void insert_entry_point(board::PolylineTrace* p_trace, int32_t p_trace_line_no, int32_t p_edge_no, geometry::planar::FloatPoint* p_entry_approx);
    java::util::Collection<board::Via*>* shove_via_list = nullptr;
    geometry::planar::TileShape* shape = nullptr;
    int32_t layer = 0;
    java::Array<int32_t> own_net_nos{};
    int32_t cl_class = 0;
    board::CalcFromSide* from_side = nullptr;
    board::RoutingBoard* board = nullptr;
    board::ShapeTraceEntries_EntryPoint* list_anchor = nullptr;
    int32_t trace_piece_count = 0;
    int32_t max_stack_level = 0;
    bool shape_contains_trace_tails = false;
    board::Item* found_obstacle = nullptr;
    static constexpr double c_offset_add = 1;
    static bool net_nos_equal(java::Array<int32_t> p_net_nos_1, java::Array<int32_t> p_net_nos_2);
    ShapeTraceEntries();
    virtual ~ShapeTraceEntries();
private:
    // Every entry point ever inserted; the list_anchor chain drops nodes.
    std::vector<board::ShapeTraceEntries_EntryPoint*> all_entries;
    // From sides created here; their border_intersection belongs to an entry or is null.
    std::vector<board::CalcFromSide*> own_from_sides;
};
class ShapeTraceEntries_EntryPoint : public virtual java::lang::Object {
public:
    ShapeTraceEntries_EntryPoint(board::PolylineTrace* p_trace, int32_t p_trace_line_no, int32_t p_edge_no, geometry::planar::FloatPoint* p_entry_approx);
    board::PolylineTrace* trace = nullptr;
    int32_t trace_line_no = 0;
    int32_t edge_no = 0;
    geometry::planar::FloatPoint* entry_approx = nullptr;
    int32_t stack_level = 0;
    board::ShapeTraceEntries_EntryPoint* next = nullptr;
    ShapeTraceEntries_EntryPoint() = default;
    virtual ~ShapeTraceEntries_EntryPoint() = default;
};
}
