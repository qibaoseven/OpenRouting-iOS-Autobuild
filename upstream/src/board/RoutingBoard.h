#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/BasicBoard.h"
namespace board {
class RoutingBoard : public board::BasicBoard {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777160LL;
    RoutingBoard(geometry::planar::IntBox* p_bounding_box, board::LayerStructure* p_layer_structure, java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_outline_cl_class_no, rules::BoardRules* p_rules, board::Communication* p_board_communication, board::TestLevel* p_test_level);
    virtual bool remove_items_and_pull_tight(java::util::Collection<board::Item*>* p_item_list, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_delete_fixed);
    virtual void start_marking_changed_area();
    virtual void join_changed_area(geometry::planar::FloatPoint* p_point, int32_t p_layer);
    virtual void mark_all_changed_area();
    virtual void opt_changed_area(java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_accuracy, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit);
    virtual void opt_changed_area(java::Array<int32_t> p_only_net_no_arr, geometry::planar::IntOctagon* p_clip_shape, int32_t p_accuracy, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, datastructures::Stoppable* p_stoppable_thread, int32_t p_time_limit, geometry::planar::Point* p_keep_point, int32_t p_keep_point_layer);
    virtual double check_trace_segment(geometry::planar::Point* p_from_point, geometry::planar::Point* p_to_point, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_class_no, bool p_only_not_shovable_obstacles);
    virtual double check_trace_segment(geometry::planar::LineSegment* p_line_segment, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_trace_half_width, int32_t p_cl_class_no, bool p_only_not_shovable_obstacles);
    virtual bool check_move_item(board::Item* p_item, geometry::planar::Vector* p_vector, java::util::Collection<board::Item*>* p_ignore_items);
    virtual bool check_change_net(board::Item* p_item, int32_t p_new_net_no);
    virtual bool move_drill_item(board::DrillItem* p_drill_item, geometry::planar::Vector* p_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, int32_t p_pull_tight_time_limit);
    virtual board::Item* pick_nearest_routing_item(geometry::planar::Point* p_location, int32_t p_layer, board::Item* p_from_item);
    virtual bool forced_via(rules::ViaInfo* p_via_info, geometry::planar::Point* p_location, java::Array<int32_t> p_net_no_arr, int32_t p_trace_clearance_class_no, java::Array<int32_t> p_trace_pen_halfwidth_arr, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, int32_t p_pull_tight_time_limit);
    virtual geometry::planar::Point* insert_forced_trace_segment(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_check, datastructures::TimeLimit* p_time_limit);
    virtual bool check_forced_trace_polyline(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth);
    virtual geometry::planar::Point* insert_forced_trace_polyline(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class_no, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth, int32_t p_max_spring_over_recursion_depth, int32_t p_tidy_width, int32_t p_pull_tight_accuracy, bool p_with_check, datastructures::TimeLimit* p_time_limit);
    virtual autoroute::AutorouteEngine_AutorouteResult* autoroute(board::Item* p_item, interactive::Settings* p_settings, int32_t p_via_costs, datastructures::Stoppable* p_stoppable_thread, datastructures::TimeLimit* p_time_limit);
    virtual autoroute::AutorouteEngine_AutorouteResult* fanout(board::Pin* p_pin, interactive::Settings* p_settings, int32_t p_ripup_costs, datastructures::Stoppable* p_stoppable_thread, datastructures::TimeLimit* p_time_limit);
    virtual bool connect_to_trace(geometry::planar::IntPoint* p_from_point, board::Trace* p_to_trace, int32_t p_pen_half_width, int32_t p_cl_type);
    virtual bool contains_trace_tails(java::util::Collection<board::Item*>* p_items, java::Array<int32_t> p_except_net_no_arr);
    virtual bool remove_trace_tails(int32_t p_net_no, board::Item_StopConnectionOption* p_stop_connection_option);
    virtual void change_conduction_is_obstacle(bool p_value);
    virtual bool reduce_nets_of_route_items();
    virtual board::Item* get_shove_failing_obstacle();
    virtual void set_shove_failing_obstacle(board::Item* p_item);
    virtual int32_t get_shove_failing_layer();
    virtual void set_shove_failing_layer(int32_t p_layer);
    virtual void clear_shove_failing_obstacle();
    board::ChangedArea* changed_area = nullptr;
    board::Item* shove_failing_obstacle = nullptr;
    int32_t shove_failing_layer = 0;
    static constexpr int32_t PULL_TIGHT_TIME_LIMIT = 2000;
    RoutingBoard();
    virtual ~RoutingBoard() = default;
};
}
