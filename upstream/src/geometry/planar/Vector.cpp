#include "geometry/planar/Vector.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
geometry::planar::IntVector* Vector::ZERO = new geometry::planar::IntVector(0, 0);

bool Vector::is_multiple_of_45_degree() {
    return java::fr_num((this->is_orthogonal() || this->is_diagonal()));
}

geometry::planar::Vector* Vector::get_instance(int32_t p_x, int32_t p_y) {
    geometry::planar::IntVector* result = java::narrow<geometry::planar::IntVector*>(new geometry::planar::IntVector(p_x, p_y));
    if (((java::fr_cmp(java::lang::Math::abs(p_x), geometry::planar::Limits::CRIT_INT) > 0) || (java::fr_cmp(java::lang::Math::abs(p_y), geometry::planar::Limits::CRIT_INT) > 0))) {
        return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(result));
    }
    return java::narrow<geometry::planar::Vector*>(result);
}

geometry::planar::Vector* Vector::get_instance(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z) {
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
            return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(p_x.intValue(), p_y.intValue()));
        }
    }
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(p_x, p_y, p_z));
}

double Vector::length_approx() {
    geometry::planar::FloatPoint* mine = this->to_float();
    double result = java::fr_num(mine->size());
    delete mine;
    return result;
}

double Vector::cos_angle(geometry::planar::Vector* p_other) {
    double result = java::fr_num(this->scalar_product(p_other));
    geometry::planar::FloatPoint* mine = this->to_float();
    geometry::planar::FloatPoint* other = p_other->to_float();
    (result /= (mine->size() * other->size()));
    delete mine;
    delete other;
    return java::fr_num(result);
}

double Vector::angle_approx(geometry::planar::Vector* p_other) {
    double result = java::fr_num(java::lang::Math::acos(this->cos_angle(java::narrow<geometry::planar::Vector*>(p_other))));
    if (java::fr_eq(this->side_of(p_other), geometry::planar::Side::ON_THE_LEFT)) {
        (java::fr_assign(result, -result));
    }
    return java::fr_num(result);
}

double Vector::angle_approx() {
    geometry::planar::Vector* other = java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(1, 0));
    double result = java::fr_num(other->angle_approx(java::narrow<geometry::planar::Vector*>(this)));
    delete other;
    return result;
}
}}
