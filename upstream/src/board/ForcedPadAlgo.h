#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ForcedPadAlgo : public virtual java::lang::Object {
public:
    ForcedPadAlgo(board::RoutingBoard* p_board);
    virtual board::ForcedPadAlgo_CheckDrillResult* check_forced_pad(geometry::planar::TileShape* p_pad_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_copper_sharing_allowed, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, bool p_check_only_front, datastructures::TimeLimit* p_time_limit);
    virtual bool forced_pad(geometry::planar::TileShape* p_pad_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, bool p_copper_sharing_allowed, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth);
    virtual board::CalcFromSide* calc_from_side(geometry::planar::TileShape* p_shape, geometry::planar::Point* p_shape_center, int32_t p_layer, int32_t p_offset, int32_t p_cl_class);
    static geometry::planar::TileShape* calc_check_chape_for_from_side(geometry::planar::TileShape* p_shape, geometry::planar::Point* p_shape_center, geometry::planar::Line* p_border_line);
    static bool in_front_of_pad(geometry::planar::Line* p_line, geometry::planar::TileShape* p_pad_shape, int32_t p_from_side, int32_t p_width, bool p_with_sides);
    board::RoutingBoard* board = nullptr;
    ForcedPadAlgo() = default;
    virtual ~ForcedPadAlgo() = default;
};
class ForcedPadAlgo_CheckDrillResult : public java::lang::Enum {
public:
    static board::ForcedPadAlgo_CheckDrillResult* DRILLABLE;
    static board::ForcedPadAlgo_CheckDrillResult* DRILLABLE_WITH_ATTACH_SMD;
    static board::ForcedPadAlgo_CheckDrillResult* NOT_DRILLABLE;
    static java::Array<board::ForcedPadAlgo_CheckDrillResult*> values();
    ForcedPadAlgo_CheckDrillResult(QString p_name, int32_t p_ord = 0);
    virtual ~ForcedPadAlgo_CheckDrillResult() = default;
};
}
