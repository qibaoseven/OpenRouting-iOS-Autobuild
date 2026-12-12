#include "library/Padstack.h"
#include "library/fr_package.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/ConvexShape.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
Padstack::Padstack(QString p_name, int32_t p_no, java::Array<geometry::planar::ConvexShape*> p_shapes, bool p_is_drilllable, bool p_placed_absolute, library::Padstacks* p_padstack_list) {
    (java::fr_assign(this->shapes, p_shapes));
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->attach_allowed, p_is_drilllable));
    (java::fr_assign(this->placed_absolute, p_placed_absolute));
    (java::fr_assign(this->padstack_list, p_padstack_list));
}

int32_t Padstack::compareTo(library::Padstack* p_other) {
    return java::fr_num(this->name.compare(p_other->name, Qt::CaseInsensitive));
}

geometry::planar::ConvexShape* Padstack::get_shape(int32_t p_layer) {
    if (((java::fr_cmp(p_layer, 0) < 0) || (java::fr_cmp(p_layer, shapes.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x64\x73\x74\x61\x63\x6b\x2e\x67\x65\x74\x5f\x6c\x61\x79\x65\x72\x20\x70\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 39));
        return nullptr;
    }
    return java::narrow<geometry::planar::ConvexShape*>(this->shapes[p_layer]);
}

int32_t Padstack::from_layer() {
    int32_t result = java::fr_num(0);
    while (((java::fr_cmp(result, shapes.length) < 0) && java::fr_eq(this->shapes[result], nullptr))) {
            ++result;
        }
    return java::fr_num(result);
}

int32_t Padstack::to_layer() {
    int32_t result = java::fr_num((shapes.length - 1));
    while (((java::fr_cmp(result, 0) >= 0) && java::fr_eq(this->shapes[result], nullptr))) {
            --result;
        }
    return java::fr_num(result);
}

int32_t Padstack::board_layer_count() {
    return java::fr_num(shapes.length);
}

QString Padstack::toString() {
    return this->name;
}

java::util::Collection<geometry::planar::Direction*>* Padstack::get_trace_exit_directions(int32_t p_layer, double p_factor) {
    java::util::Collection<geometry::planar::Direction*>* result = java::narrow<java::util::Collection<geometry::planar::Direction*>*>(new java::util::LinkedList<geometry::planar::Direction*>());
    if (((java::fr_cmp(p_layer, 0) < 0) || (java::fr_cmp(p_layer, shapes.length) >= 0))) {
        return java::narrow<java::util::Collection<geometry::planar::Direction*>*>(result);
    }
    geometry::planar::ConvexShape* curr_shape = java::narrow<geometry::planar::ConvexShape*>(this->shapes[p_layer]);
    if (java::fr_eq(curr_shape, nullptr)) {
        return java::narrow<java::util::Collection<geometry::planar::Direction*>*>(result);
    }
    if (!((java::narrow<geometry::planar::IntBox*>(curr_shape) != nullptr) || (java::narrow<geometry::planar::IntOctagon*>(curr_shape) != nullptr))) {
        return java::narrow<java::util::Collection<geometry::planar::Direction*>*>(result);
    }
    geometry::planar::IntBox* curr_box = java::narrow<geometry::planar::IntBox*>(curr_shape->bounding_box());
    bool all_dirs = java::fr_num(false);
    if ((java::fr_cmp(java::lang::Math::max(curr_box->width(), curr_box->height()), (p_factor * java::lang::Math::min(curr_box->width(), curr_box->height()))) < 0)) {
        (java::fr_assign(all_dirs, true));
    }
    if ((all_dirs || (java::fr_cmp(curr_box->width(), curr_box->height()) >= 0))) {
        result->add(geometry::planar::Direction::RIGHT);
        result->add(geometry::planar::Direction::LEFT);
    }
    if ((all_dirs || (java::fr_cmp(curr_box->width(), curr_box->height()) <= 0))) {
        result->add(geometry::planar::Direction::UP);
        result->add(geometry::planar::Direction::DOWN);
    }
    return java::narrow<java::util::Collection<geometry::planar::Direction*>*>(result);
}

void Padstack::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    for (int32_t i = 0; (java::fr_cmp(i, shapes.length) < 0); ++i) {
        if ((!java::fr_eq(this->shapes[i], nullptr))) {
            p_window->newline();
            p_window->indent();
            p_window->append(java::narrow<geometry::planar::Shape*>(this->shapes[i]), java::fr_deref(p_locale));
            p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)));
            p_window->append(this->padstack_list->board_layer_structure->arr[i]->name);
        }
    }
    p_window->newline();
}
}
