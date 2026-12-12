#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Rule.h"
namespace designformats { namespace specctra {
class Rule : public virtual java::lang::Object {
public:
    static java::util::Collection<designformats::specctra::Rule*>* read_scope(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::Rule_LayerRule* read_layer_rule_scope(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::Rule_WidthRule* read_width_rule(designformats::specctra::Scanner* p_scanner);
    static void write_scope(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par);
    static void write_layer_rule(rules::NetClass* p_net_class, int32_t p_layer_no, designformats::specctra::WriteScopeParameter* p_par);
    static void write_default_rule(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer);
    static void write_clearance_rules(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer, int32_t p_cl_class, int32_t p_max_cl_class, int32_t p_default_clearance);
    static designformats::specctra::Rule_ClearanceRule* read_clearance_rule(designformats::specctra::Scanner* p_scanner);
    static void write_item_clearance_class(QString p_name, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    Rule() = default;
    virtual ~Rule() = default;
};
class Rule_WidthRule : public designformats::specctra::Rule {
public:
    Rule_WidthRule(double p_value);
    double value = 0;
    Rule_WidthRule() = default;
    virtual ~Rule_WidthRule() = default;
};
class Rule_ClearanceRule : public designformats::specctra::Rule {
public:
    Rule_ClearanceRule(double p_value, java::util::Collection<QString>* p_class_pairs);
    double value = 0;
    java::util::Collection<QString>* clearance_class_pairs = nullptr;
    Rule_ClearanceRule() = default;
    virtual ~Rule_ClearanceRule() = default;
};
class Rule_LayerRule : public virtual java::lang::Object {
public:
    Rule_LayerRule(java::util::Collection<QString>* p_layer_names, java::util::Collection<designformats::specctra::Rule*>* p_rules);
    java::util::Collection<QString>* layer_names = nullptr;
    java::util::Collection<designformats::specctra::Rule*>* rules = nullptr;
    Rule_LayerRule() = default;
    virtual ~Rule_LayerRule() = default;
};
}}
