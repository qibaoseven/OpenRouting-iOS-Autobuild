#include "geometry/planar/IntVector.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/BigIntAux.h"
#include "datastructures/Signum.h"
#include "datastructures/BigIntAux.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
IntVector::IntVector(int32_t p_x, int32_t p_y) {
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
}

bool IntVector::equals(java::lang::Object* p_ob) {
    if (java::fr_eq(this, p_ob)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_ob, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->getClass(), p_ob->getClass()))) {
        return java::fr_num(false);
    }
    geometry::planar::IntVector* other = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_ob));
    return java::fr_num((java::fr_eq(this->x, other->x) && java::fr_eq(this->y, other->y)));
}

bool IntVector::is_zero() {
    return java::fr_num((java::fr_eq(this->x, 0) && java::fr_eq(this->y, 0)));
}

geometry::planar::Vector* IntVector::negate() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(-this->x, -this->y));
}

bool IntVector::is_orthogonal() {
    return java::fr_num((java::fr_eq(this->x, 0) || java::fr_eq(this->y, 0)));
}

bool IntVector::is_diagonal() {
    return java::fr_num(java::fr_eq(java::lang::Math::abs(this->x), java::lang::Math::abs(this->y)));
}

int64_t IntVector::determinant(geometry::planar::IntVector* p_other) {
    return java::fr_num(((static_cast<int64_t>(this->x) * p_other->y) - (static_cast<int64_t>(this->y) * p_other->x)));
}

geometry::planar::Vector* IntVector::turn_90_degree(int32_t p_factor) {
    int32_t n = java::fr_num(p_factor);
    while ((java::fr_cmp(n, 0) < 0)) {
            (n += 4);
        }
    while ((java::fr_cmp(n, 4) >= 0)) {
            (n -= 4);
        }
    int32_t new_x;
    int32_t new_y;
    {
      auto __fr_sw = (n);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(new_x, this->x));
    (java::fr_assign(new_y, this->y));
            }
        break;
      case 1: {
    (java::fr_assign(new_x, -this->y));
    (java::fr_assign(new_y, this->x));
            }
        break;
      case 2: {
    (java::fr_assign(new_x, -this->x));
    (java::fr_assign(new_y, -this->y));
            }
        break;
      case 3: {
    (java::fr_assign(new_x, this->y));
    (java::fr_assign(new_y, -this->x));
            }
        break;
      default: {
    (java::fr_assign(new_x, 0));
    (java::fr_assign(new_y, 0));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(new_x, new_y));
}

geometry::planar::Vector* IntVector::mirror_at_y_axis() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(-this->x, this->y));
}

geometry::planar::Vector* IntVector::mirror_at_x_axis() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(this->x, -this->y));
}

geometry::planar::Vector* IntVector::add(geometry::planar::Vector* p_other) {
    return java::narrow<geometry::planar::Vector*>(p_other->add(this));
}

geometry::planar::Vector* IntVector::add(geometry::planar::IntVector* p_other) {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector((this->x + p_other->x), (this->y + p_other->y)));
}

geometry::planar::Vector* IntVector::add(geometry::planar::RationalVector* p_other) {
    return java::narrow<geometry::planar::Vector*>(p_other->add(this));
}

geometry::planar::Point* IntVector::add_to(geometry::planar::IntPoint* p_point) {
    return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint((p_point->x + this->x), (p_point->y + this->y)));
}

geometry::planar::Point* IntVector::add_to(geometry::planar::RationalPoint* p_point) {
    return java::narrow<geometry::planar::Point*>(p_point->translate_by(this));
}

geometry::planar::Side* IntVector::side_of(geometry::planar::Vector* p_other) {
    geometry::planar::Side* tmp = java::narrow<geometry::planar::Side*>(p_other->side_of(this));
    return java::narrow<geometry::planar::Side*>(tmp->negate());
}

geometry::planar::Side* IntVector::side_of(geometry::planar::IntVector* p_other) {
    double determinant = java::fr_num(((static_cast<double>(p_other->x) * this->y) - (static_cast<double>(p_other->y) * this->x)));
    return java::narrow<geometry::planar::Side*>(geometry::planar::Side::of(java::fr_num(determinant)));
}

geometry::planar::Side* IntVector::side_of(geometry::planar::RationalVector* p_other) {
    geometry::planar::Side* tmp = java::narrow<geometry::planar::Side*>(p_other->side_of(this));
    return java::narrow<geometry::planar::Side*>(tmp->negate());
}

datastructures::Signum* IntVector::projection(geometry::planar::Vector* p_other) {
    return java::narrow<datastructures::Signum*>(p_other->projection(this));
}

double IntVector::scalar_product(geometry::planar::Vector* p_other) {
    return java::fr_num(p_other->scalar_product(this));
}

geometry::planar::FloatPoint* IntVector::to_float() {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(this->x, this->y));
}

geometry::planar::Vector* IntVector::change_length_approx(double p_length) {
    geometry::planar::FloatPoint* new_point = java::narrow<geometry::planar::FloatPoint*>(this->to_float()->change_size(java::fr_num(p_length)));
    return java::narrow<geometry::planar::Vector*>(new_point->round()->difference_by(geometry::planar::Point::ZERO));
}

geometry::planar::Direction* IntVector::to_normalized_direction() {
    int32_t dx = java::fr_num(this->x);
    int32_t dy = java::fr_num(this->y);
    int32_t gcd = java::fr_num(datastructures::BigIntAux::binaryGcd(java::fr_num(java::lang::Math::abs(dx)), java::fr_num(java::lang::Math::abs(dy))));
    if ((java::fr_cmp(gcd, 1) > 0)) {
        (dx /= gcd);
        (dy /= gcd);
    }
    return java::narrow<geometry::planar::Direction*>(new geometry::planar::IntDirection(dx, dy));
}

datastructures::Signum* IntVector::projection(geometry::planar::IntVector* p_other) {
    double tmp = java::fr_num(((static_cast<double>(this->x) * p_other->x) + (static_cast<double>(this->y) * p_other->y)));
    return java::narrow<datastructures::Signum*>(datastructures::Signum::of(java::fr_num(tmp)));
}

double IntVector::scalar_product(geometry::planar::IntVector* p_other) {
    return java::fr_num(((static_cast<double>(this->x) * p_other->x) + (static_cast<double>(this->y) * p_other->y)));
}

double IntVector::scalar_product(geometry::planar::RationalVector* p_other) {
    return java::fr_num(p_other->scalar_product(this));
}

datastructures::Signum* IntVector::projection(geometry::planar::RationalVector* p_other) {
    return java::narrow<datastructures::Signum*>(p_other->projection(this));
}
}}
