#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace rules {
class NetClasses : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777189LL;
    virtual int32_t count();
    virtual rules::NetClass* get(int32_t p_index);
    virtual rules::NetClass* get(QString p_name);
    virtual rules::NetClass* append(QString p_name, board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix);
    virtual rules::NetClass* append(board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix, java::util::Locale p_locale);
    virtual rules::NetClass* find(int32_t p_trace_half_width, int32_t p_trace_clearance_class, rules::ViaRule* p_via_rule);
    virtual rules::NetClass* find(java::Array<int32_t> p_trace_half_width_arr, int32_t p_trace_clearance_class, rules::ViaRule* p_via_rule);
    virtual bool remove(rules::NetClass* p_net_class);
    java::util::Vector<rules::NetClass*>* class_arr = nullptr;
    NetClasses();
    virtual ~NetClasses() = default;
};
}
