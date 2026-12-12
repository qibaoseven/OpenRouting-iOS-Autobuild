#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class PartLibrary : public designformats::specctra::ScopeKeyword {
public:
    PartLibrary();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    virtual designformats::specctra::PartLibrary_LogicalPartMapping* read_logical_part_mapping(designformats::specctra::Scanner* p_scanner);
    virtual designformats::specctra::PartLibrary_LogicalPart* read_logical_part(designformats::specctra::Scanner* p_scanner);
    virtual designformats::specctra::PartLibrary_PartPin* read_part_pin(designformats::specctra::Scanner* p_scanner);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~PartLibrary() = default;
};
class PartLibrary_LogicalPartMapping : public virtual java::lang::Object {
public:
    PartLibrary_LogicalPartMapping(QString p_name, java::util::TreeSet<QString>* p_components);
    QString name{};
    java::util::TreeSet<QString>* components = nullptr;
    PartLibrary_LogicalPartMapping() = default;
    virtual ~PartLibrary_LogicalPartMapping() = default;
};
class PartLibrary_PartPin : public virtual java::lang::Object {
public:
    PartLibrary_PartPin(QString p_pin_name, QString p_gate_name, int32_t p_gate_swap_code, QString p_gate_pin_name, int32_t p_gate_pin_swap_code);
    QString pin_name{};
    QString gate_name{};
    int32_t gate_swap_code = 0;
    QString gate_pin_name{};
    int32_t gate_pin_swap_code = 0;
    PartLibrary_PartPin() = default;
    virtual ~PartLibrary_PartPin() = default;
};
class PartLibrary_LogicalPart : public virtual java::lang::Object {
public:
    PartLibrary_LogicalPart(QString p_name, java::util::Collection<designformats::specctra::PartLibrary_PartPin*>* p_part_pins);
    QString name{};
    java::util::Collection<designformats::specctra::PartLibrary_PartPin*>* part_pins = nullptr;
    PartLibrary_LogicalPart() = default;
    virtual ~PartLibrary_LogicalPart() = default;
};
}}
