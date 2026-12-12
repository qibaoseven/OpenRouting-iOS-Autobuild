#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class NetList : public virtual java::lang::Object {
public:
    virtual bool contains(designformats::specctra::Net_Id* p_net_id);
    virtual designformats::specctra::Net* add_net(designformats::specctra::Net_Id* p_net_id);
    virtual designformats::specctra::Net* get_net(designformats::specctra::Net_Id* p_net_id);
    virtual java::util::Collection<designformats::specctra::Net*>* get_nets(QString p_component_name, QString p_pin_name);
    java::util::TreeMap<designformats::specctra::Net_Id*, designformats::specctra::Net*>* nets = nullptr;
    NetList();
    virtual ~NetList() = default;
};
}}
