#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class AutorouteSettings : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777202LL;
    AutorouteSettings(int32_t p_layer_count);
    AutorouteSettings(board::RoutingBoard* p_board);
    AutorouteSettings(interactive::AutorouteSettings* p_settings);
    virtual void set_start_ripup_costs(int32_t p_value);
    virtual int32_t get_start_ripup_costs();
    virtual void set_pass_no(int32_t p_value);
    virtual int32_t get_pass_no();
    virtual void increment_pass_no();
    virtual void set_with_fanout(bool p_value);
    virtual bool get_with_fanout();
    virtual void set_with_autoroute(bool p_value);
    virtual bool get_with_autoroute();
    virtual void set_with_postroute(bool p_value);
    virtual bool get_with_postroute();
    virtual void set_vias_allowed(bool p_value);
    virtual bool get_vias_allowed();
    virtual void set_via_costs(int32_t p_value);
    virtual int32_t get_via_costs();
    virtual void set_plane_via_costs(int32_t p_value);
    virtual int32_t get_plane_via_costs();
    virtual void set_layer_active(int32_t p_layer, bool p_value);
    virtual bool get_layer_active(int32_t p_layer);
    virtual void set_preferred_direction_is_horizontal(int32_t p_layer, bool p_value);
    virtual bool get_preferred_direction_is_horizontal(int32_t p_layer);
    virtual void set_preferred_direction_trace_costs(int32_t p_layer, double p_value);
    virtual double get_preferred_direction_trace_costs(int32_t p_layer);
    virtual double get_against_preferred_direction_trace_costs(int32_t p_layer);
    virtual double get_horizontal_trace_costs(int32_t p_layer);
    virtual void set_against_preferred_direction_trace_costs(int32_t p_layer, double p_value);
    virtual double get_vertical_trace_costs(int32_t p_layer);
    virtual java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> get_trace_cost_arr();
    bool with_fanout = false;
    bool with_autoroute = false;
    bool with_postroute = false;
    bool vias_allowed = false;
    int32_t via_costs = 0;
    int32_t plane_via_costs = 0;
    int32_t start_ripup_costs = 0;
    int32_t start_pass_no = 0;
    java::Array<int8_t> layer_active_arr{};
    java::Array<int8_t> preferred_direction_is_horizontal_arr{};
    java::Array<double> preferred_direction_trace_cost_arr{};
    java::Array<double> against_preferred_direction_trace_cost_arr{};
    AutorouteSettings() = default;
    virtual ~AutorouteSettings() = default;
};
}
