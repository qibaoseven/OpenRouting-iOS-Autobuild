#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class ComponentPlacement : public virtual java::lang::Object {
public:
    ComponentPlacement(QString p_lib_name);
    QString lib_name{};
    java::util::Collection<designformats::specctra::ComponentPlacement_ComponentLocation*>* locations = nullptr;
    ComponentPlacement() = default;
    virtual ~ComponentPlacement() = default;
};
class ComponentPlacement_ComponentLocation : public virtual java::lang::Object {
public:
    ComponentPlacement_ComponentLocation(QString p_name, java::Array<double> p_coor, bool p_is_front, double p_rotation, bool p_position_fixed, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_pin_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_keepout_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_via_keepout_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_place_keepout_infos);
    QString name{};
    java::Array<double> coor{};
    bool is_front = false;
    double rotation = 0;
    bool position_fixed = false;
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* pin_infos = nullptr;
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* keepout_infos = nullptr;
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* via_keepout_infos = nullptr;
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* place_keepout_infos = nullptr;
    ComponentPlacement_ComponentLocation() = default;
    virtual ~ComponentPlacement_ComponentLocation() = default;
};
class ComponentPlacement_ItemClearanceInfo : public virtual java::lang::Object {
public:
    ComponentPlacement_ItemClearanceInfo(QString p_name, QString p_clearance_class);
    QString name{};
    QString clearance_class{};
    ComponentPlacement_ItemClearanceInfo() = default;
    virtual ~ComponentPlacement_ItemClearanceInfo() = default;
};
}}
