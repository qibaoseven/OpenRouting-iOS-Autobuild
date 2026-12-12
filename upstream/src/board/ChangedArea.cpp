#include "board/ChangedArea.h"
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
ChangedArea::ChangedArea(int32_t p_layer_count) {
    (java::fr_assign(this->layer_count, p_layer_count));
    (java::fr_assign(this->arr, java::Array<board::ChangedArea_MutableOctagon*>(this->layer_count)));
    for (int32_t i = 0; (java::fr_cmp(i, this->layer_count) < 0); ++i) {
        (java::fr_assign(this->arr[i], new board::ChangedArea_MutableOctagon()));
        this->arr[i]->set_empty();
    }
}

void ChangedArea::join(geometry::planar::FloatPoint* p_point, int32_t p_layer) {
    board::ChangedArea_MutableOctagon* curr = java::narrow<board::ChangedArea_MutableOctagon*>(this->arr[p_layer]);
    (java::fr_assign(curr->lx, java::lang::Math::min(p_point->x, curr->lx)));
    (java::fr_assign(curr->ly, java::lang::Math::min(p_point->y, curr->ly)));
    (java::fr_assign(curr->rx, java::lang::Math::max(curr->rx, p_point->x)));
    (java::fr_assign(curr->uy, java::lang::Math::max(curr->uy, p_point->y)));
    double tmp = java::fr_num((p_point->x - p_point->y));
    (java::fr_assign(curr->ulx, java::lang::Math::min(curr->ulx, tmp)));
    (java::fr_assign(curr->lrx, java::lang::Math::max(curr->lrx, tmp)));
    (java::fr_assign(tmp, (p_point->x + p_point->y)));
    (java::fr_assign(curr->llx, java::lang::Math::min(curr->llx, tmp)));
    (java::fr_assign(curr->urx, java::lang::Math::max(curr->urx, tmp)));
}

void ChangedArea::join(geometry::planar::TileShape* p_shape, int32_t p_layer) {
    if (java::fr_eq(p_shape, nullptr)) {
        return;
    }
    int32_t corner_count = java::fr_num(p_shape->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        this->join(p_shape->corner_approx(i), java::fr_num(p_layer));
    }
}

geometry::planar::IntOctagon* ChangedArea::get_area(int32_t p_layer) {
    return java::narrow<geometry::planar::IntOctagon*>(this->arr[p_layer]->to_int());
}

geometry::planar::IntBox* ChangedArea::surrounding_box() {
    int32_t llx = java::fr_num(java::lang::Integer::MAX_VALUE);
    int32_t lly = java::fr_num(java::lang::Integer::MAX_VALUE);
    int32_t urx = java::fr_num(java::lang::Integer::MIN_VALUE);
    int32_t ury = java::fr_num(java::lang::Integer::MIN_VALUE);
    for (int32_t i = 0; (java::fr_cmp(i, this->layer_count) < 0); ++i) {
        board::ChangedArea_MutableOctagon* curr = java::narrow<board::ChangedArea_MutableOctagon*>(this->arr[i]);
        (java::fr_assign(llx, java::lang::Math::min(llx, static_cast<int32_t>(java::lang::Math::floor(curr->lx)))));
        (java::fr_assign(lly, java::lang::Math::min(lly, static_cast<int32_t>(java::lang::Math::floor(curr->ly)))));
        (java::fr_assign(urx, java::lang::Math::max(urx, static_cast<int32_t>(java::lang::Math::ceil(curr->rx)))));
        (java::fr_assign(ury, java::lang::Math::max(ury, static_cast<int32_t>(java::lang::Math::ceil(curr->uy)))));
    }
    if (((java::fr_cmp(llx, urx) > 0) || (java::fr_cmp(lly, ury) > 0))) {
        return java::narrow<geometry::planar::IntBox*>(geometry::planar::IntBox::EMPTY);
    }
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

void ChangedArea::set_empty(int32_t p_layer) {
    this->arr[p_layer]->set_empty();
}

void ChangedArea_MutableOctagon::set_empty() {
    (java::fr_assign(this->lx, java::lang::Integer::MAX_VALUE));
    (java::fr_assign(this->ly, java::lang::Integer::MAX_VALUE));
    (java::fr_assign(this->rx, java::lang::Integer::MIN_VALUE));
    (java::fr_assign(this->uy, java::lang::Integer::MIN_VALUE));
    (java::fr_assign(this->ulx, java::lang::Integer::MAX_VALUE));
    (java::fr_assign(this->lrx, java::lang::Integer::MIN_VALUE));
    (java::fr_assign(this->llx, java::lang::Integer::MAX_VALUE));
    (java::fr_assign(this->urx, java::lang::Integer::MIN_VALUE));
}

geometry::planar::IntOctagon* ChangedArea_MutableOctagon::to_int() {
    if (((((java::fr_cmp(this->rx, this->lx) < 0) || (java::fr_cmp(this->uy, this->ly) < 0)) || (java::fr_cmp(this->lrx, this->ulx) < 0)) || (java::fr_cmp(this->urx, this->llx) < 0))) {
        return java::narrow<geometry::planar::IntOctagon*>(geometry::planar::IntOctagon::EMPTY);
    }
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(static_cast<int32_t>(java::lang::Math::floor(this->lx)), static_cast<int32_t>(java::lang::Math::floor(this->ly)), static_cast<int32_t>(java::lang::Math::ceil(this->rx)), static_cast<int32_t>(java::lang::Math::ceil(this->uy)), static_cast<int32_t>(java::lang::Math::floor(this->ulx)), static_cast<int32_t>(java::lang::Math::ceil(this->lrx)), static_cast<int32_t>(java::lang::Math::floor(this->llx)), static_cast<int32_t>(java::lang::Math::ceil(this->urx))));
}
}
