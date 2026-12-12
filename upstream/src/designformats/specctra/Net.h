#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Net : public virtual java::lang::Object {
public:
    Net(designformats::specctra::Net_Id* p_net_id);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par, rules::Net* p_net, java::util::Collection<board::Pin*>* p_pin_list);
    static void write_net_id(rules::Net* p_net, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    static void write_pin(designformats::specctra::WriteScopeParameter* p_par, board::Pin* p_pin);
    virtual void set_pins(java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list);
    virtual java::util::TreeSet<designformats::specctra::Net_Pin*>* get_pins();
    designformats::specctra::Net_Id* id = nullptr;
    java::util::TreeSet<designformats::specctra::Net_Pin*>* pin_list = nullptr;
    Net();
    virtual ~Net() = default;
};
class Net_Id : public virtual java::lang::Object {
public:
    Net_Id(QString p_name, int32_t p_subnet_number);
    virtual int32_t compareTo(designformats::specctra::Net_Id* p_other);
    QString name{};
    int32_t subnet_number = 0;
    Net_Id() = default;
    virtual ~Net_Id() = default;
};
class Net_Pin : public virtual java::lang::Object {
public:
    Net_Pin(QString p_component_name, QString p_pin_name);
    virtual int32_t compareTo(designformats::specctra::Net_Pin* p_other);
    QString component_name{};
    QString pin_name{};
    Net_Pin() = default;
    virtual ~Net_Pin() = default;
};
}}
