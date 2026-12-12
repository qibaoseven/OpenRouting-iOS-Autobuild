#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace library {
class Package : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    Package(QString p_name, int32_t p_no, java::Array<library::Package_Pin*> p_pin_arr, java::Array<geometry::planar::Shape*> p_outline, java::Array<library::Package_Keepout*> p_keepout_arr, java::Array<library::Package_Keepout*> p_via_keepout_arr, java::Array<library::Package_Keepout*> p_place_keepout_arr, bool p_is_front, library::Packages* p_package_list);
    virtual int32_t compareTo(library::Package* p_other);
    virtual library::Package_Pin* get_pin(int32_t p_no);
    virtual int32_t get_pin_no(QString p_name);
    virtual int32_t pin_count();
    QString toString() override;
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    int32_t no = 0;
    java::Array<library::Package_Pin*> pin_arr{};
    java::Array<geometry::planar::Shape*> outline{};
    java::Array<library::Package_Keepout*> keepout_arr{};
    java::Array<library::Package_Keepout*> via_keepout_arr{};
    java::Array<library::Package_Keepout*> place_keepout_arr{};
    bool is_front = false;
    library::Packages* package_list = nullptr;
    Package() = default;
    virtual ~Package() = default;
};
class Package_Pin : public virtual java::lang::Object {
public:
    Package_Pin(QString p_name, int32_t p_padstack_no, geometry::planar::Vector* p_relative_location, double p_rotation_in_degree);
    QString name{};
    int32_t padstack_no = 0;
    geometry::planar::Vector* relative_location = nullptr;
    double rotation_in_degree = 0;
    Package_Pin() = default;
    virtual ~Package_Pin() = default;
};
class Package_Keepout : public virtual java::lang::Object {
public:
    Package_Keepout(QString p_name, geometry::planar::Area* p_area, int32_t p_layer);
    QString name{};
    geometry::planar::Area* area = nullptr;
    int32_t layer = 0;
    Package_Keepout() = default;
    virtual ~Package_Keepout() = default;
};
}
