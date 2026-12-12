#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/PullTightAlgo.h"
namespace board {
class PullTightAlgoAnyAngle : public board::PullTightAlgo {
public:
    PullTightAlgoAnyAngle(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer);
    virtual geometry::planar::Polyline* pull_tight(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* reduce_corners(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* smoothen_corners(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* reposition_lines(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* reduce_lines(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Line* smoothen_corner(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_start_no);
    virtual geometry::planar::Line* reposition_line(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_start_no);
    virtual geometry::planar::Polyline* skip_lines(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* smoothen_start_corner_at_trace(board::PolylineTrace* p_trace);
    virtual geometry::planar::Polyline* smoothen_end_corner_at_trace(board::PolylineTrace* p_trace);
    static double SKIP_LENGTH;
    using board::PullTightAlgo::reposition_line;
    using board::PullTightAlgo::smoothen_end_corner_at_trace;
    using board::PullTightAlgo::smoothen_start_corner_at_trace;
    using board::PullTightAlgo::reposition_lines;
    using board::PullTightAlgo::pull_tight;
    PullTightAlgoAnyAngle() = default;
    virtual ~PullTightAlgoAnyAngle() = default;
};
}
