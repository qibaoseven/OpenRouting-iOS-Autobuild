#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ShoveTraceAlgo : public virtual java::lang::Object {
public:
    ShoveTraceAlgo(board::RoutingBoard* p_board);
    virtual bool check(geometry::planar::TileShape* p_trace_shape, board::CalcFromSide* p_from_side, geometry::planar::Direction* p_dir, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, datastructures::TimeLimit* p_time_limit);
    static double check(board::RoutingBoard* p_board, geometry::planar::LineSegment* p_line_segment, bool p_shove_to_the_left, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_type, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth);
    virtual bool insert(geometry::planar::TileShape* p_trace_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth);
    virtual java::util::Collection<board::Item*>* get_ignore_items_at_tie_pins(geometry::planar::TileShape* p_trace_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr);
    virtual geometry::planar::Polyline* spring_over(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_over_connected_pins, int32_t p_recursion_depth, java::util::TreeSet<board::Pin*>* p_contact_pins);
    virtual geometry::planar::Polyline* spring_over_obstacles(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::TreeSet<board::Pin*>* p_contact_pins);
    board::RoutingBoard* board = nullptr;
    ShoveTraceAlgo() = default;
    virtual ~ShoveTraceAlgo() = default;
};
}
