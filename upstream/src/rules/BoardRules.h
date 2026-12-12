#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace rules {
class BoardRules : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777164LL;
    BoardRules(board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix);
    virtual int32_t get_trace_half_width(int32_t p_net_no, int32_t p_layer);
    virtual bool trace_widths_are_layer_dependent(int32_t p_net_no);
    virtual int32_t get_min_trace_half_width();
    virtual int32_t get_max_trace_half_width();
    virtual void set_default_trace_half_width(int32_t p_layer, int32_t p_value);
    virtual int32_t get_default_trace_half_width(int32_t p_layer);
    virtual void set_default_trace_half_widths(int32_t p_value);
    virtual rules::NetClass* get_default_net_class();
    static int32_t default_clearance_class();
    static int32_t clearance_class_none();
    virtual rules::NetClass* get_new_net_class(java::util::Locale p_locale);
    virtual rules::NetClass* get_new_net_class(QString p_name);
    virtual void create_default_via_rule(rules::NetClass* p_net_class, QString p_name);
    virtual void create_default_net_class();
    virtual rules::NetClass* append_net_class(java::util::Locale p_locale);
    virtual rules::NetClass* append_net_class(QString p_name);
    virtual rules::ViaRule* get_default_via_rule();
    virtual rules::ViaRule* get_via_rule(QString p_name);
    virtual void change_clearance_class_no(int32_t p_from_no, int32_t p_to_no, java::util::Collection<board::Item*>* p_board_items);
    virtual bool remove_clearance_class(int32_t p_index, java::util::Collection<board::Item*>* p_board_items);
    virtual double get_pin_edge_to_turn_dist();
    virtual void set_pin_edge_to_turn_dist(double p_value);
    virtual void set_ignore_conduction(bool p_value);
    virtual bool get_ignore_conduction();
    virtual board::AngleRestriction* get_trace_angle_restriction();
    virtual void set_trace_angle_restriction(board::AngleRestriction* p_angle_restriction);
    virtual void set_slow_autoroute_algorithm(bool p_value);
    virtual bool get_slow_autoroute_algorithm();
    virtual double get_default_via_diameter();
    virtual void writeObject(java::io::ObjectOutputStream* p_stream);
    virtual void readObject(java::io::ObjectInputStream* p_stream);
    rules::ClearanceMatrix* clearance_matrix = nullptr;
    rules::Nets* nets = nullptr;
    board::AngleRestriction* trace_angle_restriction = nullptr;
    bool ignore_conduction = false;
    board::LayerStructure* layer_structure = nullptr;
    rules::ViaInfos* via_infos = nullptr;
    java::util::Vector<rules::ViaRule*>* via_rules = nullptr;
    rules::NetClasses* net_classes = nullptr;
    int32_t min_trace_half_width = 0;
    int32_t max_trace_half_width = 0;
    double pin_edge_to_turn_dist = 0;
    bool slow_autoroute_algorithm = false;
    BoardRules();
    virtual ~BoardRules() = default;
};
}
