#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ForcedViaAlgo : public virtual java::lang::Object {
public:
    static board::ForcedPadAlgo_CheckDrillResult* check_layer(double p_via_radius, int32_t p_cl_class, bool p_attach_smd_allowed, geometry::planar::TileShape* p_room_shape, geometry::planar::Point* p_location, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board);
    static bool check(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board);
    static bool insert(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_trace_clearance_class_no, java::Array<int32_t> p_trace_pen_halfwidth_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, board::RoutingBoard* p_board);
    static board::CalcFromSide* calculate_from_side(geometry::planar::FloatPoint* p_via_location, geometry::planar::TileShape* p_via_shape, geometry::planar::Simplex* p_room_shape, double p_dist, bool is_90_degree);
    ForcedViaAlgo() = default;
    virtual ~ForcedViaAlgo() = default;
};
}
