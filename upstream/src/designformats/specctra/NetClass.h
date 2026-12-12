#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class NetClass : public virtual java::lang::Object {
public:
    static designformats::specctra::NetClass* read_scope(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::NetClass_ClassClass* read_class_class_scope(designformats::specctra::Scanner* p_scanner);
    NetClass(QString p_name, QString p_trace_clearance_class, java::util::Collection<QString>* p_net_list, java::util::Collection<designformats::specctra::Rule*>* p_rules, java::util::Collection<designformats::specctra::Rule_LayerRule*>* p_layer_rules, java::util::Collection<QString>* p_use_via, java::util::Collection<QString>* p_use_layer, QString p_via_rule, bool p_shove_fixed, bool p_pull_tight, double p_min_trace_length, double p_max_trace_length);
    QString name{};
    QString trace_clearance_class{};
    java::util::Collection<QString>* net_list = nullptr;
    java::util::Collection<designformats::specctra::Rule*>* rules = nullptr;
    java::util::Collection<designformats::specctra::Rule_LayerRule*>* layer_rules = nullptr;
    java::util::Collection<QString>* use_via = nullptr;
    java::util::Collection<QString>* use_layer = nullptr;
    QString via_rule{};
    bool shove_fixed = false;
    bool pull_tight = false;
    double min_trace_length = 0;
    double max_trace_length = 0;
    NetClass() = default;
    virtual ~NetClass() = default;
};
class NetClass_ClassClass : public virtual java::lang::Object {
public:
    NetClass_ClassClass(java::util::Collection<QString>* p_class_names, java::util::Collection<designformats::specctra::Rule*>* p_rules, java::util::Collection<designformats::specctra::Rule_LayerRule*>* p_layer_rules);
    java::util::Collection<QString>* class_names = nullptr;
    java::util::Collection<designformats::specctra::Rule*>* rules = nullptr;
    java::util::Collection<designformats::specctra::Rule_LayerRule*>* layer_rules = nullptr;
    NetClass_ClassClass() = default;
    virtual ~NetClass_ClassClass() = default;
};
}}
