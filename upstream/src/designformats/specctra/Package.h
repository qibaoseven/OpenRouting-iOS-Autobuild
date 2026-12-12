#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Package : public virtual java::lang::Object {
public:
    Package(QString p_name, java::Array<designformats::specctra::Package_PinInfo*> p_pin_info_arr, java::util::Collection<designformats::specctra::Shape*>* p_outline, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_keepouts, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_via_keepouts, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_place_keepouts, bool p_is_front);
    static designformats::specctra::Package* read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par, library::Package* p_package);
    static void write_package_keepout(library::Package_Keepout* p_keepout, designformats::specctra::WriteScopeParameter* p_par, bool p_is_via_keepout);
    static designformats::specctra::Package_PinInfo* read_pin_info(designformats::specctra::Scanner* p_scanner);
    static double read_rotation(designformats::specctra::Scanner* p_scanner);
    static void write_placement_scope(designformats::specctra::WriteScopeParameter* p_par, library::Package* p_package);
    static bool read_placement_side(designformats::specctra::Scanner* p_scanner);
    QString name{};
    java::Array<designformats::specctra::Package_PinInfo*> pin_info_arr{};
    java::util::Collection<designformats::specctra::Shape*>* outline = nullptr;
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* keepouts = nullptr;
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* via_keepouts = nullptr;
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* place_keepouts = nullptr;
    bool is_front = false;
    Package() = default;
    virtual ~Package() = default;
};
class Package_PinInfo : public virtual java::lang::Object {
public:
    Package_PinInfo(QString p_padstack_name, QString p_pin_name, java::Array<double> p_rel_coor, double p_rotation);
    QString padstack_name{};
    QString pin_name{};
    java::Array<double> rel_coor{};
    double rotation = 0;
    Package_PinInfo() = default;
    virtual ~Package_PinInfo() = default;
};
}}
