#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class OptViaAlgo : public virtual java::lang::Object {
public:
    static bool opt_via_location(board::RoutingBoard* p_board, board::Via* p_via, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, int32_t p_trace_pull_tight_accuracy, int32_t p_max_recursion_depth);
    static bool opt_plane_or_fanout_via(board::RoutingBoard* p_board, board::Via* p_via, int32_t p_trace_pull_tight_accuracy, int32_t p_max_recursion_depth);
    static geometry::planar::Point* reposition_via(board::RoutingBoard* p_board, board::Via* p_via, geometry::planar::IntPoint* p_to_location, int32_t p_trace_half_width, int32_t p_trace_layer, int32_t p_trace_cl_class);
    static bool reposition_via(board::RoutingBoard* p_board, board::Via* p_via, geometry::planar::IntPoint* p_to_location, int32_t p_trace_half_width_1, int32_t p_trace_layer_1, int32_t p_trace_cl_class_1, geometry::planar::IntPoint* p_connect_location, int32_t p_trace_half_width_2, int32_t p_trace_layer_2, int32_t p_trace_cl_class_2);
    static geometry::planar::Point* reposition_via(board::RoutingBoard* p_board, board::Via* p_via, int32_t p_first_trace_half_width, int32_t p_first_trace_cl_class, int32_t p_first_trace_layer, autoroute::AutorouteControl_ExpansionCostFactor* p_first_trace_costs, geometry::planar::Point* p_first_trace_from_corner, int32_t p_second_trace_half_width, int32_t p_second_trace_cl_class, int32_t p_second_trace_layer, autoroute::AutorouteControl_ExpansionCostFactor* p_second_trace_costs, geometry::planar::Point* p_second_trace_from_corner);
    OptViaAlgo() = default;
    virtual ~OptViaAlgo() = default;
};
}
