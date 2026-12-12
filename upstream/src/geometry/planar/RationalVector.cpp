#include "geometry/planar/RationalVector.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/BigIntAux.h"
#include "datastructures/Signum.h"
#include "datastructures/BigIntAux.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
RationalVector::RationalVector(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z) {
    if ((java::fr_cmp(p_z.signum(), 0) >= 0)) {
        (java::fr_assign(this->x, p_x));
        (java::fr_assign(this->y, p_y));
        (java::fr_assign(this->z, p_z));
    } else {
        (java::fr_assign(this->x, p_x.negate()));
        (java::fr_assign(this->y, p_y.negate()));
        (java::fr_assign(this->z, p_z.negate()));
    }
}

RationalVector::RationalVector(geometry::planar::IntVector* p_vector) {
    (java::fr_assign(this->x, java::math::BigInteger::valueOf(p_vector->x)));
    (java::fr_assign(this->y, java::math::BigInteger::valueOf(p_vector->y)));
    (java::fr_assign(this->z, java::math::BigInteger::ONE));
}

bool RationalVector::is_zero() {
    return java::fr_num((java::fr_eq(x.signum(), 0) && java::fr_eq(y.signum(), 0)));
}

bool RationalVector::equals(java::lang::Object* p_ob) {
    if (java::fr_eq(this, p_ob)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_ob, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->getClass(), p_ob->getClass()))) {
        return java::fr_num(false);
    }
    geometry::planar::RationalVector* other = java::narrow<geometry::planar::RationalVector*>(p_ob);
    java::math::BigInteger det = datastructures::BigIntAux::determinant(this->x, other->x, this->z, other->z);
    if ((!java::fr_eq(det.signum(), 0))) {
        return java::fr_num(false);
    }
    (java::fr_assign(det, datastructures::BigIntAux::determinant(this->y, other->y, this->z, other->z)));
    return java::fr_num(java::fr_eq(det.signum(), 0));
}

geometry::planar::Vector* RationalVector::negate() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(x.negate(), y.negate(), this->z));
}

geometry::planar::Vector* RationalVector::add(geometry::planar::Vector* p_other) {
    return java::narrow<geometry::planar::Vector*>(p_other->add(this));
}

geometry::planar::Side* RationalVector::side_of(geometry::planar::Vector* p_other) {
    geometry::planar::Side* tmp = java::narrow<geometry::planar::Side*>(p_other->side_of(this));
    return java::narrow<geometry::planar::Side*>(tmp->negate());
}

bool RationalVector::is_orthogonal() {
    return java::fr_num((java::fr_eq(x.signum(), 0) || java::fr_eq(y.signum(), 0)));
}

bool RationalVector::is_diagonal() {
    return java::fr_num(x.abs().equals(y.abs()));
}

datastructures::Signum* RationalVector::projection(geometry::planar::Vector* p_other) {
    return java::narrow<datastructures::Signum*>(p_other->projection(this));
}

double RationalVector::scalar_product(geometry::planar::Vector* p_other) {
    return java::fr_num(p_other->scalar_product(this));
}

geometry::planar::FloatPoint* RationalVector::to_float() {
    double xd = java::fr_num(x.doubleValue());
    double yd = java::fr_num(y.doubleValue());
    double zd = java::fr_num(z.doubleValue());
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((xd / zd), (yd / zd)));
}

geometry::planar::Vector* RationalVector::change_length_approx(double p_lenght) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x61\x74\x69\x6f\x6e\x61\x6c\x56\x65\x63\x74\x6f\x72\x3a\x20\x63\x68\x61\x6e\x67\x65\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x61\x70\x70\x72\x6f\x78\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 56));
    return java::narrow<geometry::planar::Vector*>(this);
}

geometry::planar::Vector* RationalVector::turn_90_degree(int32_t p_factor) {
    int32_t n = java::fr_num(p_factor);
    while ((java::fr_cmp(n, 0) < 0)) {
            (n += 4);
        }
    while ((java::fr_cmp(n, 4) >= 0)) {
            (n -= 4);
        }
    java::math::BigInteger new_x;
    java::math::BigInteger new_y;
    {
      auto __fr_sw = (n);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(new_x, this->x));
    (java::fr_assign(new_y, this->y));
            }
        break;
      case 1: {
    (java::fr_assign(new_x, y.negate()));
    (java::fr_assign(new_y, this->x));
            }
        break;
      case 2: {
    (java::fr_assign(new_x, x.negate()));
    (java::fr_assign(new_y, y.negate()));
            }
        break;
      case 3: {
    (java::fr_assign(new_x, this->y));
    (java::fr_assign(new_y, x.negate()));
            }
        break;
      default: {
    return java::narrow<geometry::planar::Vector*>(this);
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(new_x, new_y, this->z));
}

geometry::planar::Vector* RationalVector::mirror_at_y_axis() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(this->x.negate(), this->y, this->z));
}

geometry::planar::Vector* RationalVector::mirror_at_x_axis() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(this->x, this->y.negate(), this->z));
}

geometry::planar::Direction* RationalVector::to_normalized_direction() {
    java::math::BigInteger dx = this->x;
    java::math::BigInteger dy = this->y;
    java::math::BigInteger gcd = dx.gcd(this->y);
    (java::fr_assign(dx, dx.divide(gcd)));
    (java::fr_assign(dy, dy.divide(gcd)));
    if (((java::fr_cmp(dx.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0) && (java::fr_cmp(dy.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0))) {
        return java::narrow<geometry::planar::Direction*>(new geometry::planar::IntDirection(dx.intValue(), dy.intValue()));
    }
    return java::narrow<geometry::planar::Direction*>(new geometry::planar::BigIntDirection(dx, dy));
}

double RationalVector::scalar_product(geometry::planar::IntVector* p_other) {
    geometry::planar::Vector* other = java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(p_other));
    return java::fr_num(other->scalar_product(this));
}

double RationalVector::scalar_product(geometry::planar::RationalVector* p_other) {
    geometry::planar::FloatPoint* v1 = java::narrow<geometry::planar::FloatPoint*>(this->to_float());
    geometry::planar::FloatPoint* v2 = java::narrow<geometry::planar::FloatPoint*>(p_other->to_float());
    return java::fr_num(((v1->x * v2->x) + (v1->y * v2->y)));
}

datastructures::Signum* RationalVector::projection(geometry::planar::IntVector* p_other) {
    geometry::planar::Vector* other = java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(p_other));
    return java::narrow<datastructures::Signum*>(other->projection(this));
}

datastructures::Signum* RationalVector::projection(geometry::planar::RationalVector* p_other) {
    java::math::BigInteger tmp1 = x.multiply(p_other->x);
    java::math::BigInteger tmp2 = y.multiply(p_other->y);
    java::math::BigInteger tmp3 = tmp1.add(tmp2);
    int32_t result = java::fr_num(tmp3.signum());
    return java::narrow<datastructures::Signum*>(datastructures::Signum::of(java::fr_num(result)));
}

geometry::planar::Vector* RationalVector::add(geometry::planar::IntVector* p_other) {
    geometry::planar::RationalVector* other = java::narrow<geometry::planar::RationalVector*>(new geometry::planar::RationalVector(p_other));
    return java::narrow<geometry::planar::Vector*>(this->add(other));
}

geometry::planar::Vector* RationalVector::add(geometry::planar::RationalVector* p_other) {
    java::Array<java::math::BigInteger> v1 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v1[0], this->x));
    (java::fr_assign(v1[1], this->y));
    (java::fr_assign(v1[2], this->z));
    java::Array<java::math::BigInteger> v2 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v2[0], p_other->x));
    (java::fr_assign(v2[1], p_other->y));
    (java::fr_assign(v2[2], p_other->z));
    java::Array<java::math::BigInteger> result = datastructures::BigIntAux::add_rational_coordinates(v1, v2);
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(result[0], result[1], result[2]));
}

geometry::planar::Point* RationalVector::add_to(geometry::planar::IntPoint* p_point) {
    java::math::BigInteger new_x = z.multiply(java::math::BigInteger::valueOf(p_point->x));
    (java::fr_assign(new_x, new_x.add(this->x)));
    java::math::BigInteger new_y = z.multiply(java::math::BigInteger::valueOf(p_point->y));
    (java::fr_assign(new_y, new_y.add(this->y)));
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(new_x, new_y, this->z));
}

geometry::planar::Point* RationalVector::add_to(geometry::planar::RationalPoint* p_point) {
    java::Array<java::math::BigInteger> v1 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v1[0], this->x));
    (java::fr_assign(v1[1], this->y));
    (java::fr_assign(v1[2], this->z));
    java::Array<java::math::BigInteger> v2 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v2[0], p_point->x));
    (java::fr_assign(v2[1], p_point->y));
    (java::fr_assign(v2[2], p_point->z));
    java::Array<java::math::BigInteger> result = datastructures::BigIntAux::add_rational_coordinates(v1, v2);
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(result[0], result[1], result[2]));
}

geometry::planar::Side* RationalVector::side_of(geometry::planar::IntVector* p_other) {
    geometry::planar::RationalVector other(p_other);
    return java::narrow<geometry::planar::Side*>(this->side_of(&other));
}

geometry::planar::Side* RationalVector::side_of(geometry::planar::RationalVector* p_other) {
    java::math::BigInteger tmp_1 = y.multiply(p_other->x);
    java::math::BigInteger tmp_2 = x.multiply(p_other->y);
    java::math::BigInteger determinant = tmp_1.subtract(tmp_2);
    int32_t signum = java::fr_num(determinant.signum());
    return java::narrow<geometry::planar::Side*>(geometry::planar::Side::of(java::fr_num(signum)));
}
}}
