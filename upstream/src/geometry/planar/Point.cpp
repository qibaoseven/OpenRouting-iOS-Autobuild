#include "geometry/planar/Point.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
geometry::planar::IntPoint* Point::ZERO = new geometry::planar::IntPoint(0, 0);

geometry::planar::Point* Point::get_instance(int32_t p_x, int32_t p_y) {
    geometry::planar::IntPoint* result = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(p_x, p_y));
    if (((java::fr_cmp(java::lang::Math::abs(p_x), geometry::planar::Limits::CRIT_INT) > 0) || (java::fr_cmp(java::lang::Math::abs(p_y), geometry::planar::Limits::CRIT_INT) > 0))) {
        return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(result));
    }
    return java::narrow<geometry::planar::Point*>(result);
}

geometry::planar::Point* Point::get_instance(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z) {
    if ((java::fr_cmp(p_z.signum(), 0) < 0)) {
        (java::fr_assign(p_x, p_x.negate()));
        (java::fr_assign(p_y, p_y.negate()));
        (java::fr_assign(p_z, p_z.negate()));
    }
    if ((java::fr_eq(p_x.mod(p_z).signum(), 0) && java::fr_eq(p_y.mod(p_z).signum(), 0))) {
        (java::fr_assign(p_x, p_x.divide(p_z)));
        (java::fr_assign(p_y, p_y.divide(p_z)));
        (java::fr_assign(p_z, java::math::BigInteger::ONE));
    }
    if (p_z.equals(java::math::BigInteger::ONE)) {
        if (((java::fr_cmp(p_x.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0) && (java::fr_cmp(p_y.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0))) {
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(p_x.intValue(), p_y.intValue()));
        }
    }
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(p_x, p_y, p_z));
}

geometry::planar::Side* Point::side_of(geometry::planar::Point* p_1, geometry::planar::Point* p_2) {
    geometry::planar::Vector* v1 = java::narrow<geometry::planar::Vector*>(this->difference_by(p_1));
    geometry::planar::Vector* v2 = java::narrow<geometry::planar::Vector*>(p_2->difference_by(p_1));
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(v1->side_of(v2));
    if (v1 != geometry::planar::Vector::ZERO)
        delete v1;
    if (v2 != geometry::planar::Vector::ZERO)
        delete v2;
    return result;
}

geometry::planar::Direction* Point::perpendicular_direction(geometry::planar::Line* p_line) {
    geometry::planar::Side* side = java::narrow<geometry::planar::Side*>(this->side_of(java::narrow<geometry::planar::Line*>(p_line)));
    if (java::fr_eq(side, geometry::planar::Side::COLLINEAR)) {
        return java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::NULL_);
    }
    geometry::planar::Direction* result = nullptr;
    if (java::fr_eq(side, geometry::planar::Side::ON_THE_RIGHT)) {
        (java::fr_assign(result, p_line->direction()->turn_45_degree(java::fr_num(2))));
    } else {
        (java::fr_assign(result, p_line->direction()->turn_45_degree(java::fr_num(6))));
    }
    return java::narrow<geometry::planar::Direction*>(result);
}

int32_t Point::compare_x_y(geometry::planar::Point* p_other) {
    int32_t result = java::fr_num(this->compare_x(p_other));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, this->compare_y(p_other)));
    }
    return java::fr_num(result);
}

geometry::planar::Point* Point::turn_90_degree(int32_t p_factor, geometry::planar::Point* p_pole) {
    geometry::planar::Vector* v = java::narrow<geometry::planar::Vector*>(this->difference_by(p_pole));
    (java::fr_assign(v, v->turn_90_degree(java::fr_num(p_factor))));
    return java::narrow<geometry::planar::Point*>(p_pole->translate_by(v));
}

geometry::planar::Point* Point::mirror_vertical(geometry::planar::Point* p_pole) {
    geometry::planar::Vector* v = java::narrow<geometry::planar::Vector*>(this->difference_by(p_pole));
    (java::fr_assign(v, v->mirror_at_y_axis()));
    return java::narrow<geometry::planar::Point*>(p_pole->translate_by(v));
}

geometry::planar::Point* Point::mirror_horizontal(geometry::planar::Point* p_pole) {
    geometry::planar::Vector* v = java::narrow<geometry::planar::Vector*>(this->difference_by(p_pole));
    (java::fr_assign(v, v->mirror_at_x_axis()));
    return java::narrow<geometry::planar::Point*>(p_pole->translate_by(v));
}
}}
