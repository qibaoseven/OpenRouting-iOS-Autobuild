#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class PullTightAlgo : public virtual java::lang::Object {
public:
    static board::PullTightAlgo* get_instance(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_min_translate_dist, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer);
    PullTightAlgo(board::RoutingBoard* p_board, java::Array<int32_t> p_only_net_no_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer);
    virtual void opt_changed_area(java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr);
    virtual geometry::planar::Polyline* pull_tight(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type, java::util::TreeSet<board::Pin*>* p_contact_pins);
    virtual bool is_stop_requested();
    virtual geometry::planar::Polyline* reposition_lines(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Line* reposition_line(java::Array<geometry::planar::Line*> p_line_arr, int32_t p_no);
    virtual geometry::planar::Polyline* skip_segments_of_length_0(geometry::planar::Polyline* p_polyline);
    virtual bool smoothen_end_corners_at_trace(board::PolylineTrace* p_trace);
    virtual bool smoothen_end_corners_at_trace_1(board::PolylineTrace* p_trace);
    virtual bool split_traces_at_keep_point();
    virtual geometry::planar::Polyline* smoothen_end_corners_at_trace_2(board::PolylineTrace* p_trace);
    virtual geometry::planar::Polyline* avoid_acid_traps(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* collapse_orthogonal_jogs(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Polyline* pull_tight(geometry::planar::Polyline* p_polyline) = 0;
    virtual geometry::planar::Polyline* smoothen_start_corner_at_trace(board::PolylineTrace* p_trace) = 0;
    virtual geometry::planar::Polyline* smoothen_end_corner_at_trace(board::PolylineTrace* p_trace) = 0;
    board::RoutingBoard* board = nullptr;
    java::Array<int32_t> only_net_no_arr{};
    int32_t curr_layer = 0;
    int32_t curr_half_width = 0;
    java::Array<int32_t> curr_net_no_arr{};
    int32_t curr_cl_type = 0;
    geometry::planar::IntOctagon* curr_clip_shape = nullptr;
    java::util::TreeSet<board::Pin*>* contact_pins = nullptr;
    int32_t min_translate_dist = 0;
    static constexpr double c_max_cos_angle = 0.999;
    static constexpr double c_min_corner_dist_square = 0.9;
    datastructures::Stoppable* stoppable_thread = nullptr;
    datastructures::TimeLimit* time_limit = nullptr;
    geometry::planar::Point* keep_point = nullptr;
    int32_t keep_point_layer = 0;
    PullTightAlgo() = default;
    virtual ~PullTightAlgo() = default;
};
}
