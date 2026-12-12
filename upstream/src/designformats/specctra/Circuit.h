#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Circuit : public virtual java::lang::Object {
public:
    static designformats::specctra::Circuit_ReadScopeResult* read_scope(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::Circuit_LengthMatchingRule* read_length_scope(designformats::specctra::Scanner* p_scanner);
    Circuit() = default;
    virtual ~Circuit() = default;
};
class Circuit_ReadScopeResult : public virtual java::lang::Object {
public:
    Circuit_ReadScopeResult(double p_max_length, double p_min_length, java::util::Collection<QString>* p_use_via, java::util::Collection<QString>* p_use_layer);
    double max_length = 0;
    double min_length = 0;
    java::util::Collection<QString>* use_via = nullptr;
    java::util::Collection<QString>* use_layer = nullptr;
    Circuit_ReadScopeResult() = default;
    virtual ~Circuit_ReadScopeResult() = default;
};
class Circuit_LengthMatchingRule : public virtual java::lang::Object {
public:
    Circuit_LengthMatchingRule(double p_max_length, double p_min_length);
    double max_length = 0;
    double min_length = 0;
    Circuit_LengthMatchingRule() = default;
    virtual ~Circuit_LengthMatchingRule() = default;
};
}}
