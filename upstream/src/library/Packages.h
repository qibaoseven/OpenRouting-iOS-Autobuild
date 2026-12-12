#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace library {
class Packages : public virtual java::lang::Object {
public:
    Packages(library::Padstacks* p_padstack_list);
    virtual library::Package* get(QString p_name, bool p_is_front);
    virtual library::Package* get(int32_t p_package_no);
    virtual int32_t count();
    virtual library::Package* add(QString p_name, java::Array<library::Package_Pin*> p_pin_arr, java::Array<geometry::planar::Shape*> p_outline, java::Array<library::Package_Keepout*> p_keepout_arr, java::Array<library::Package_Keepout*> p_via_keepout_arr, java::Array<library::Package_Keepout*> p_place_keepout_arr, bool p_is_front);
    virtual library::Package* add(java::Array<library::Package_Pin*> p_pin_arr);
    java::util::Vector<library::Package*>* package_arr = nullptr;
    library::Padstacks* padstack_list = nullptr;
    Packages();
    virtual ~Packages() = default;
};
}
