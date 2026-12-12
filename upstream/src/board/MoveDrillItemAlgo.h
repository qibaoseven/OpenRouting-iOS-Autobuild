#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class MoveDrillItemAlgo : public virtual java::lang::Object {
public:
    static bool check(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, java::util::Collection<board::Item*>* p_ignore_items, board::RoutingBoard* p_board, datastructures::TimeLimit* p_time_limit);
    static bool insert(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, geometry::planar::IntOctagon* p_tidy_region, board::RoutingBoard* p_board);
    static bool shove_vias(geometry::planar::TileShape* p_obstacle_shape, board::CalcFromSide* p_from_side, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::Collection<board::Item*>* p_ignore_items, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, bool p_copper_sharing_allowed, board::RoutingBoard* p_board);
    static java::Array<geometry::planar::IntPoint*> try_shove_via_points(geometry::planar::TileShape* p_obstacle_shape, int32_t p_layer, board::Via* p_via, int32_t p_cl_class_no, bool p_extended_check, board::RoutingBoard* p_board);
    MoveDrillItemAlgo() = default;
    virtual ~MoveDrillItemAlgo() = default;
};
}
