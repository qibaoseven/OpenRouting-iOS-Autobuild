#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/PullTightAlgo.h"
namespace board {
class PullTightAlgo90 : public board::PullTightAlgo {
public:
    PullTightAlgo90(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer);
    virtual geometry::planar::Polyline* pull_tight(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* try_skip_second_corner(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* try_skip_corners(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* smoothen_start_corner_at_trace(board::PolylineTrace* p_trace);
    virtual geometry::planar::Polyline* smoothen_end_corner_at_trace(board::PolylineTrace* p_trace);
    using board::PullTightAlgo::smoothen_start_corner_at_trace;
    using board::PullTightAlgo::smoothen_end_corner_at_trace;
    using board::PullTightAlgo::pull_tight;
    PullTightAlgo90() = default;
    virtual ~PullTightAlgo90() = default;
};
}
