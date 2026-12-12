#include "library/Packages.h"
#include "library/fr_package.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Shape.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
Packages::Packages(library::Padstacks* p_padstack_list) {
    this->package_arr = new java::util::Vector<library::Package*>();
    (java::fr_assign(this->padstack_list, p_padstack_list));
}

Packages::Packages() {
    this->package_arr = new java::util::Vector<library::Package*>();
}

library::Package* Packages::get(QString p_name, bool p_is_front) {
    java::util::Iterator<library::Package*>* it = java::narrow<java::util::Iterator<library::Package*>*>(package_arr->iterator());
    library::Package* other_side_package = nullptr;
    while (it->hasNext()) {
            library::Package* curr_package = java::narrow<library::Package*>(java::narrow<library::Package*>(it->next()));
            if (((!java::fr_eq(curr_package, nullptr)) && java::fr_eq(curr_package->name.compare(p_name, Qt::CaseInsensitive), 0))) {
                if (java::fr_eq(curr_package->is_front, p_is_front)) {
                    return java::narrow<library::Package*>(curr_package);
                }
                (java::fr_assign(other_side_package, curr_package));
            }
        }
    return java::narrow<library::Package*>(other_side_package);
}

library::Package* Packages::get(int32_t p_package_no) {
    library::Package* result = java::narrow<library::Package*>(package_arr->elementAt((p_package_no - 1)));
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(result->no, p_package_no)))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x64\x73\x74\x61\x63\x6b\x73\x2e\x67\x65\x74\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x75\x6d\x62\x65\x72", 43));
    }
    return java::narrow<library::Package*>(result);
}

int32_t Packages::count() {
    return java::fr_num(package_arr->size());
}

library::Package* Packages::add(QString p_name, java::Array<library::Package_Pin*> p_pin_arr, java::Array<geometry::planar::Shape*> p_outline, java::Array<library::Package_Keepout*> p_keepout_arr, java::Array<library::Package_Keepout*> p_via_keepout_arr, java::Array<library::Package_Keepout*> p_place_keepout_arr, bool p_is_front) {
    library::Package* new_package = java::narrow<library::Package*>(new library::Package(p_name, (package_arr->size() + 1), p_pin_arr, p_outline, p_keepout_arr, p_via_keepout_arr, p_place_keepout_arr, p_is_front, this));
    package_arr->add(new_package);
    return java::narrow<library::Package*>(new_package);
}

library::Package* Packages::add(java::Array<library::Package_Pin*> p_pin_arr) {
    QString package_name = (QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x23", 8) + java::lang::Integer::valueOf((package_arr->size() + 1))->toString());
    return java::narrow<library::Package*>(this->add(package_name, p_pin_arr, nullptr, java::Array<library::Package_Keepout*>(0), java::Array<library::Package_Keepout*>(0), java::Array<library::Package_Keepout*>(0), java::fr_num(true)));
}
}
