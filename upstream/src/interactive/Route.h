#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class Route : public virtual java::lang::Object {
public:
    Route(geometry::planar::Point* p_start_corner, int32_t p_layer, java::Array<int32_t> p_pen_half_width_arr, java::Array<int8_t> p_layer_active_arr, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, rules::ViaRule* p_via_rule, bool p_push_enabled, int32_t p_trace_tidy_width, int32_t p_pull_tight_accuracy, board::Item* p_start_item, java::util::TreeSet<board::Item*>* p_target_set, board::RoutingBoard* p_board, bool p_is_stitch_mode, bool p_with_neckdown, bool p_via_snap_to_smd_center, bool p_hilight_shove_failing_obstacle);
    virtual bool next_corner(geometry::planar::FloatPoint* p_corner);
    virtual bool change_layer(int32_t p_to_layer);
    virtual bool snap_to_smd_center(int32_t p_layer);
    virtual bool connect_to_target(geometry::planar::IntPoint* p_from_point);
    virtual bool connect(geometry::planar::Point* p_from_point, geometry::planar::IntPoint* p_to_point);
    virtual int32_t nearest_target_layer();
    virtual java::util::TreeSet<interactive::Route_SwapPinInfo*>* calculate_swap_pin_infos();
    virtual void draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    virtual java::Array<geometry::planar::Point*> angled_connection(geometry::planar::Point* p_from_point, geometry::planar::Point* p_to_point);
    virtual void calculate_target_points_and_areas();
    virtual geometry::planar::Point* get_last_corner();
    virtual bool is_layer_active(int32_t p_layer);
    virtual void calc_nearest_target_point(geometry::planar::FloatPoint* p_from_point);
    virtual void set_shove_failing_obstacle(board::Item* p_item);
    virtual geometry::planar::Point* try_neckdown_at_start(geometry::planar::IntPoint* p_to_corner);
    virtual geometry::planar::Point* try_neckdown_at_end(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner);
    java::Array<int32_t> net_no_arr{};
    geometry::planar::Point* prev_corner = nullptr;
    int32_t layer = 0;
    board::Item* start_item = nullptr;
    java::util::TreeSet<board::Item*>* target_set = nullptr;
    java::util::TreeSet<interactive::Route_SwapPinInfo*>* swap_pin_infos = nullptr;
    java::util::Collection<interactive::Route_TargetPoint*>* target_points = nullptr;
    java::util::Collection<board::Item*>* target_traces_and_areas = nullptr;
    geometry::planar::FloatPoint* nearest_target_point = nullptr;
    board::Item* nearest_target_item = nullptr;
    java::Array<int32_t> pen_half_width_arr{};
    java::Array<int8_t> layer_active{};
    int32_t clearance_class = 0;
    rules::ViaRule* via_rule = nullptr;
    int32_t max_shove_trace_recursion_depth = 0;
    int32_t max_shove_via_recursion_depth = 0;
    int32_t max_spring_over_recursion_depth = 0;
    int32_t trace_tidy_width = 0;
    int32_t pull_tight_accuracy = 0;
    board::RoutingBoard* board = nullptr;
    bool is_stitch_mode = false;
    bool with_neckdown = false;
    bool via_snap_to_smd_center = false;
    bool hilight_shove_failing_obstacle = false;
    int32_t pull_tight_time_limit = 0;
    board::Item* shove_failing_obstacle = nullptr;
    static constexpr int32_t CHECK_FORCED_TRACE_TIME_LIMIT = 3000;
    static constexpr int32_t PULL_TIGHT_TIME_LIMIT = 2000;
    Route();
    virtual ~Route() = default;
};
class Route_TargetPoint : public virtual java::lang::Object {
public:
    Route_TargetPoint(geometry::planar::FloatPoint* p_location, board::Item* p_item);
    geometry::planar::FloatPoint* location = nullptr;
    board::Item* item = nullptr;
    Route_TargetPoint() = default;
    virtual ~Route_TargetPoint() = default;
};
class Route_SwapPinInfo : public virtual java::lang::Object {
public:
    interactive::Route* this$0 = nullptr;
    Route_SwapPinInfo(interactive::Route* p_this$0, board::Pin* p_pin);
    virtual int32_t compareTo(interactive::Route_SwapPinInfo* p_other);
    board::Pin* pin = nullptr;
    geometry::planar::FloatLine* incomplete = nullptr;
    Route_SwapPinInfo() = default;
    virtual ~Route_SwapPinInfo() = default;
};
}
