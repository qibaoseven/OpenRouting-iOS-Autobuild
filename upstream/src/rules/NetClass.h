#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class NetClass : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777190LL;
    NetClass(QString p_name, board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix);
    QString toString() override;
    virtual void set_name(QString p_name);
    virtual QString get_name();
    virtual void set_trace_half_width(int32_t p_value);
    virtual void set_trace_half_width_on_inner(int32_t p_value);
    virtual void set_trace_half_width(int32_t p_layer, int32_t p_value);
    virtual int32_t layer_count();
    virtual int32_t get_trace_half_width(int32_t p_layer);
    virtual void set_trace_clearance_class(int32_t p_clearance_class_no);
    virtual int32_t get_trace_clearance_class();
    virtual void set_via_rule(rules::ViaRule* p_via_rule);
    virtual rules::ViaRule* get_via_rule();
    virtual void set_shove_fixed(bool p_value);
    virtual bool is_shove_fixed();
    virtual void set_pull_tight(bool p_value);
    virtual bool get_pull_tight();
    virtual void set_ignore_cycles_with_areas(bool p_value);
    virtual bool get_ignore_cycles_with_areas();
    virtual double get_minimum_trace_length();
    virtual void set_minimum_trace_length(double p_value);
    virtual double get_maximum_trace_length();
    virtual void set_maximum_trace_length(double p_value);
    virtual bool is_active_routing_layer(int32_t p_layer_no);
    virtual void set_active_routing_layer(int32_t p_layer_no, bool p_active);
    virtual void set_all_layers_active(bool p_value);
    virtual void set_all_inner_layers_active(bool p_value);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool trace_width_is_layer_dependent();
    virtual bool trace_width_is_inner_layer_dependent();
    QString name{};
    rules::ViaRule* via_rule = nullptr;
    int32_t trace_clearance_class = 0;
    java::Array<int32_t> trace_half_width_arr{};
    java::Array<int8_t> active_routing_layer_arr{};
    bool shove_fixed = false;
    bool pull_tight = false;
    bool ignore_cycles_with_areas = false;
    double minimum_trace_length = 0;
    double maximum_trace_length = 0;
    rules::ClearanceMatrix* clearance_matrix = nullptr;
    board::LayerStructure* board_layer_structure = nullptr;
    rules::DefaultItemClearanceClasses* default_item_clearance_classes = nullptr;
    NetClass();
    virtual ~NetClass() = default;
};
}
