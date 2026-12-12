#include "library/Padstacks.h"
#include "library/fr_package.h"
#include "geometry/planar/ConvexShape.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "geometry/planar/ConvexShape.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
Padstacks::Padstacks(board::LayerStructure* p_layer_structure) {
    (java::fr_assign(this->board_layer_structure, p_layer_structure));
    (java::fr_assign(this->padstack_arr, new java::util::Vector<library::Padstack*>()));
}

library::Padstack* Padstacks::get(QString p_name) {
    java::util::Iterator<library::Padstack*>* it = java::narrow<java::util::Iterator<library::Padstack*>*>(padstack_arr->iterator());
    while (it->hasNext()) {
            library::Padstack* curr_padstack = java::narrow<library::Padstack*>(java::narrow<library::Padstack*>(it->next()));
            if (((!java::fr_eq(curr_padstack, nullptr)) && java::fr_eq(curr_padstack->name.compare(p_name, Qt::CaseInsensitive), 0))) {
                return java::narrow<library::Padstack*>(curr_padstack);
            }
        }
    return nullptr;
}

int32_t Padstacks::count() {
    return java::fr_num(padstack_arr->size());
}

library::Padstack* Padstacks::get(int32_t p_padstack_no) {
    if (((java::fr_cmp(p_padstack_no, 0) <= 0) || (java::fr_cmp(p_padstack_no, padstack_arr->size()) > 0))) {
        java::lang::Integer* padstack_count = java::lang::Integer::valueOf(java::fr_num(padstack_arr->size()));
        java::lang::System::out.println(((QString::fromUtf8("\x50\x61\x64\x73\x74\x61\x63\x6b\x73\x2e\x67\x65\x74\x3a\x20\x31\x20\x3c\x3d\x20\x70\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x6e\x6f\x20\x3c\x3d\x20", 37) + padstack_count->toString()) + QString::fromUtf8("\x20\x65\x78\x70\x65\x63\x74\x65\x64", 9)));
        return nullptr;
    }
    library::Padstack* result = java::narrow<library::Padstack*>(padstack_arr->elementAt((p_padstack_no - 1)));
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(result->no, p_padstack_no)))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x64\x73\x74\x61\x63\x6b\x73\x2e\x67\x65\x74\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x75\x6d\x62\x65\x72", 43));
    }
    return java::narrow<library::Padstack*>(result);
}

library::Padstack* Padstacks::add(QString p_name, java::Array<geometry::planar::ConvexShape*> p_shapes, bool p_drill_allowed, bool p_placed_absolute) {
    library::Padstack* new_padstack = java::narrow<library::Padstack*>(new library::Padstack(p_name, (padstack_arr->size() + 1), p_shapes, p_drill_allowed, p_placed_absolute, this));
    padstack_arr->add(new_padstack);
    return java::narrow<library::Padstack*>(new_padstack);
}

library::Padstack* Padstacks::add(java::Array<geometry::planar::ConvexShape*> p_shapes) {
    QString new_name = (QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x23", 9) + java::lang::Integer::valueOf((padstack_arr->size() + 1)));
    return java::narrow<library::Padstack*>(this->add(new_name, p_shapes, java::fr_num(false), java::fr_num(false)));
}

library::Padstack* Padstacks::add(geometry::planar::ConvexShape* p_shape, int32_t p_from_layer, int32_t p_to_layer) {
    java::Array<geometry::planar::ConvexShape*> shape_arr = java::Array<geometry::planar::ConvexShape*>(this->board_layer_structure->arr.length);
    int32_t from_layer = java::fr_num(java::lang::Math::max(p_from_layer, 0));
    int32_t to_layer = java::fr_num(java::lang::Math::min(p_to_layer, (this->board_layer_structure->arr.length - 1)));
    for (int32_t i = from_layer; (java::fr_cmp(i, to_layer) <= 0); ++i) {
        (java::fr_assign(shape_arr[i], p_shape));
    }
    return java::narrow<library::Padstack*>(this->add(shape_arr));
}
}
