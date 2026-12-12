#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class Settings : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777201LL;
    Settings(board::RoutingBoard* p_board, interactive::Logfile* p_logfile);
    Settings(interactive::Settings* p_settings);
    virtual int32_t get_layer();
    virtual bool get_push_enabled();
    virtual bool get_is_stitch_route();
    virtual bool get_drag_components_enabled();
    virtual bool get_select_on_all_visible_layers();
    virtual bool get_manual_rule_selection();
    virtual bool get_via_snap_to_smd_center();
    virtual bool get_hilight_routing_obstacle();
    virtual bool get_automatic_neckdown();
    virtual bool get_zoom_with_wheel();
    virtual board::ItemSelectionFilter* get_item_selection_filter();
    virtual int32_t get_trace_pull_tight_region_width();
    virtual int32_t get_horizontal_component_grid();
    virtual int32_t get_vertical_component_grid();
    virtual int32_t get_manual_trace_clearance_class();
    virtual int32_t get_manual_via_rule_index();
    virtual int32_t get_trace_pull_tight_accuracy();
    virtual interactive::SnapShot_Attributes* get_snapshot_attributes();
    virtual int32_t get_manual_trace_half_width(int32_t p_layer_no);
    virtual void set_manual_via_rule_index(int32_t p_value);
    virtual void set_horizontal_component_grid(int32_t p_value);
    virtual void set_vertical_component_grid(int32_t p_value);
    virtual void set_hilight_routing_obstacle(bool p_value);
    virtual void set_automatic_neckdown(bool p_value);
    virtual void set_item_selection_filter(board::ItemSelectionFilter* p_value);
    virtual void set_push_enabled(bool p_value);
    virtual void set_drag_components_enabled(bool p_value);
    virtual void set_select_on_all_visible_layers(bool p_value);
    virtual void set_stitch_route(bool p_value);
    virtual void set_current_pull_tight_region_width(int32_t p_value);
    virtual void set_current_pull_tight_accuracy(int32_t p_value);
    virtual void set_via_snap_to_smd_center(bool p_value);
    virtual void set_manual_tracewidth_selection(bool p_value);
    virtual void set_manual_trace_half_width(int32_t p_layer_no, int32_t p_value);
    virtual void set_manual_trace_clearance_class(int32_t p_index);
    virtual void set_zoom_with_wheel(bool p_value);
    virtual void set_selectable(board::ItemSelectionFilter_SelectableChoices* p_item_type, bool p_value);
    virtual void set_read_only(java::lang::Boolean* p_value);
    virtual void set_logfile(interactive::Logfile* p_logfile);
    virtual void readObject(java::io::ObjectInputStream* p_stream);
    int32_t layer = 0;
    bool push_enabled = false;
    bool drag_components_enabled = false;
    bool select_on_all_visible_layers = false;
    bool is_stitch_route = false;
    int32_t trace_pull_tight_region_width = 0;
    int32_t trace_pull_tight_accuracy = 0;
    bool via_snap_to_smd_center = false;
    int32_t horizontal_component_grid = 0;
    int32_t vertical_component_grid = 0;
    bool automatic_neckdown = false;
    bool manual_rule_selection = false;
    bool hilight_routing_obstacle = false;
    int32_t manual_trace_clearance_class = 0;
    int32_t manual_via_rule_index = 0;
    bool zoom_with_wheel = false;
    java::Array<int32_t> manual_trace_half_width_arr{};
    interactive::AutorouteSettings* autoroute_settings = nullptr;
    board::ItemSelectionFilter* item_selection_filter = nullptr;
    interactive::SnapShot_Attributes* snapshot_attributes = nullptr;
    bool read_only = false;
    interactive::Logfile* logfile = nullptr;
    Settings();
    virtual ~Settings() = default;
};
}
