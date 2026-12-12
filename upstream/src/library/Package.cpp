#include "library/Package.h"
#include "library/fr_package.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Area.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Area.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
Package::Package(QString p_name, int32_t p_no, java::Array<library::Package_Pin*> p_pin_arr, java::Array<geometry::planar::Shape*> p_outline, java::Array<library::Package_Keepout*> p_keepout_arr, java::Array<library::Package_Keepout*> p_via_keepout_arr, java::Array<library::Package_Keepout*> p_place_keepout_arr, bool p_is_front, library::Packages* p_package_list) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->pin_arr, p_pin_arr));
    (java::fr_assign(this->outline, p_outline));
    (java::fr_assign(this->keepout_arr, p_keepout_arr));
    (java::fr_assign(this->via_keepout_arr, p_via_keepout_arr));
    (java::fr_assign(this->place_keepout_arr, p_place_keepout_arr));
    (java::fr_assign(this->is_front, p_is_front));
    (java::fr_assign(this->package_list, p_package_list));
}

int32_t Package::compareTo(library::Package* p_other) {
    return java::fr_num(this->name.compare(p_other->name, Qt::CaseInsensitive));
}

library::Package_Pin* Package::get_pin(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, pin_arr.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x67\x65\x74\x5f\x70\x69\x6e\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 34));
        return nullptr;
    }
    return java::narrow<library::Package_Pin*>(this->pin_arr[p_no]);
}

int32_t Package::get_pin_no(QString p_name) {
    for (int32_t i = 0; (java::fr_cmp(i, pin_arr.length) < 0); ++i) {
        if (((this->pin_arr[i]->name) == (p_name))) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

int32_t Package::pin_count() {
    return java::fr_num(pin_arr.length);
}

QString Package::toString() {
    return this->name;
}

void Package::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x70\x61\x63\x6b\x61\x67\x65", 7)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    for (int32_t i = 0; (java::fr_cmp(i, this->pin_arr.length) < 0); ++i) {
        library::Package_Pin* curr_pin = java::narrow<library::Package_Pin*>(this->pin_arr[i]);
        p_window->newline();
        p_window->indent();
        p_window->append((resources.getString(QString::fromUtf8("\x70\x69\x6e", 3)) + QString::fromUtf8("\x20", 1)));
        p_window->append(curr_pin->name);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8))) + QString::fromUtf8("\x20", 1)));
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(this->package_list->padstack_list->get(curr_pin->padstack_no));
        p_window->append(curr_padstack->name, resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x69\x6e\x66\x6f", 13)), java::narrow<board::ObjectInfoPanel_Printable*>(curr_padstack));
        p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)));
        p_window->append(curr_pin->relative_location->to_float());
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x72\x6f\x74\x61\x74\x69\x6f\x6e", 8))) + QString::fromUtf8("\x20", 1)));
        p_window->append_without_transforming(java::fr_num(curr_pin->rotation_in_degree));
    }
    p_window->newline();
}

Package_Pin::Package_Pin(QString p_name, int32_t p_padstack_no, geometry::planar::Vector* p_relative_location, double p_rotation_in_degree) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->padstack_no, p_padstack_no));
    (java::fr_assign(this->relative_location, p_relative_location));
    (java::fr_assign(this->rotation_in_degree, p_rotation_in_degree));
}

Package_Keepout::Package_Keepout(QString p_name, geometry::planar::Area* p_area, int32_t p_layer) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->area, p_area));
    (java::fr_assign(this->layer, p_layer));
}
}
