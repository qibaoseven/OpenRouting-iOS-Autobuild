#include "board/CoordinateTransform.h"
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineShape.h"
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
CoordinateTransform::CoordinateTransform(double p_user_unit_factor, board::Unit* p_user_unit, double p_board_unit_factor, board::Unit* p_board_unit) {
    (java::fr_assign(this->user_unit, p_user_unit));
    (java::fr_assign(this->board_unit, p_board_unit));
    (java::fr_assign(this->user_unit_factor, p_user_unit_factor));
    (java::fr_assign(this->board_unit_factor, p_board_unit_factor));
    (java::fr_assign(this->scale_factor, (this->board_unit_factor / this->user_unit_factor)));
}

double CoordinateTransform::board_to_user(double p_value) {
    return java::fr_num(board::Unit::scale(java::fr_num((p_value * this->scale_factor)), java::narrow<board::Unit*>(this->board_unit), java::narrow<board::Unit*>(this->user_unit)));
}

double CoordinateTransform::user_to_board(double p_value) {
    return java::fr_num(board::Unit::scale(java::fr_num((p_value / this->scale_factor)), java::narrow<board::Unit*>(this->user_unit), java::narrow<board::Unit*>(this->board_unit)));
}

geometry::planar::FloatPoint* CoordinateTransform::board_to_user(geometry::planar::FloatPoint* p_point) {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(this->board_to_user(p_point->x), this->board_to_user(p_point->y)));
}

geometry::planar::FloatPoint* CoordinateTransform::user_to_board(geometry::planar::FloatPoint* p_point) {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(this->user_to_board(p_point->x), this->user_to_board(p_point->y)));
}

board::PrintableShape* CoordinateTransform::board_to_user(geometry::planar::Shape* p_shape, java::util::Locale p_locale) {
    board::PrintableShape* result = nullptr;
    if ((java::narrow<geometry::planar::Circle*>(p_shape) != nullptr)) {
        (java::fr_assign(result, this->board_to_user(java::narrow<geometry::planar::Circle*>(p_shape), java::fr_deref(p_locale))));
    } else     if ((java::narrow<geometry::planar::IntBox*>(p_shape) != nullptr)) {
        (java::fr_assign(result, this->board_to_user(java::narrow<geometry::planar::IntBox*>(p_shape), java::fr_deref(p_locale))));
    } else     if ((java::narrow<geometry::planar::PolylineShape*>(p_shape) != nullptr)) {
        (java::fr_assign(result, this->board_to_user(java::narrow<geometry::planar::PolylineShape*>(p_shape), java::fr_deref(p_locale))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6f\x72\x64\x69\x6e\x61\x74\x65\x54\x72\x61\x6e\x73\x66\x6f\x72\x6d\x2e\x62\x6f\x61\x72\x64\x5f\x74\x6f\x5f\x75\x73\x65\x72\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x70\x5f\x73\x68\x61\x70\x65", 65));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<board::PrintableShape*>(result);
}

board::PrintableShape_Circle* CoordinateTransform::board_to_user(geometry::planar::Circle* p_circle, java::util::Locale p_locale) {
    return java::narrow<board::PrintableShape_Circle*>(new board::PrintableShape_Circle(this->board_to_user(p_circle->center->to_float()), this->board_to_user(p_circle->radius), p_locale));
}

board::PrintableShape_Rectangle* CoordinateTransform::board_to_user(geometry::planar::IntBox* p_box, java::util::Locale p_locale) {
    return java::narrow<board::PrintableShape_Rectangle*>(new board::PrintableShape_Rectangle(this->board_to_user(p_box->ll->to_float()), this->board_to_user(p_box->ur->to_float()), p_locale));
}

board::PrintableShape_Polygon* CoordinateTransform::board_to_user(geometry::planar::PolylineShape* p_shape, java::util::Locale p_locale) {
    java::Array<geometry::planar::FloatPoint*> corners = p_shape->corner_approx_arr();
    java::Array<geometry::planar::FloatPoint*> transformed_corners = java::Array<geometry::planar::FloatPoint*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(transformed_corners[i], this->board_to_user(corners[i])));
    }
    return java::narrow<board::PrintableShape_Polygon*>(new board::PrintableShape_Polygon(transformed_corners, p_locale));
}
}
