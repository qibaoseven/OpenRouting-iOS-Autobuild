#include "geometry/planar/IntDirection.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
IntDirection::IntDirection(int32_t p_x, int32_t p_y) {
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
}

IntDirection::IntDirection(geometry::planar::IntVector* p_vector) {
    (java::fr_assign(this->x, p_vector->x));
    (java::fr_assign(this->y, p_vector->y));
}

bool IntDirection::is_orthogonal() {
    return java::fr_num((java::fr_eq(this->x, 0) || java::fr_eq(this->y, 0)));
}

bool IntDirection::is_diagonal() {
    return java::fr_num(java::fr_eq(java::lang::Math::abs(this->x), java::lang::Math::abs(this->y)));
}

geometry::planar::Vector* IntDirection::get_vector() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(this->x, this->y));
}

int32_t IntDirection::compareTo(geometry::planar::IntDirection* p_other) {
    if ((java::fr_cmp(this->y, 0) > 0)) {
        if ((java::fr_cmp(p_other->y, 0) < 0)) {
            return java::fr_num(-1);
        }
        if (java::fr_eq(p_other->y, 0)) {
            if ((java::fr_cmp(p_other->x, 0) > 0)) {
                return java::fr_num(1);
            }
            return java::fr_num(-1);
        }
    } else     if ((java::fr_cmp(this->y, 0) < 0)) {
        if ((java::fr_cmp(p_other->y, 0) >= 0)) {
            return java::fr_num(1);
        }
    } else {
        if ((java::fr_cmp(this->x, 0) > 0)) {
            if (((!java::fr_eq(p_other->y, 0)) || (java::fr_cmp(p_other->x, 0) < 0))) {
                return java::fr_num(-1);
            }
            return java::fr_num(0);
        }
        if (((java::fr_cmp(p_other->y, 0) > 0) || (java::fr_eq(p_other->y, 0) && (java::fr_cmp(p_other->x, 0) > 0)))) {
            return java::fr_num(1);
        }
        if ((java::fr_cmp(p_other->y, 0) < 0)) {
            return java::fr_num(-1);
        }
        return java::fr_num(0);
    }
    double determinant = java::fr_num(((static_cast<double>(p_other->x) * this->y) - (static_cast<double>(p_other->y) * this->x)));
    return java::fr_num(datastructures::Signum::as_int(java::fr_num(determinant)));
}

geometry::planar::Direction* IntDirection::opposite() {
    return java::narrow<geometry::planar::Direction*>(new geometry::planar::IntDirection(-this->x, -this->y));
}

geometry::planar::Direction* IntDirection::turn_45_degree(int32_t p_factor) {
    int32_t n = java::fr_num(java::fr_mod(p_factor, 8));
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
    (java::fr_assign(new_x, (this->x - this->y)));
    (java::fr_assign(new_y, (this->x + this->y)));
            }
        break;
      case 2: {
    (java::fr_assign(new_x, -this->y));
    (java::fr_assign(new_y, this->x));
            }
        break;
      case 3: {
    (java::fr_assign(new_x, (-this->x - this->y)));
    (java::fr_assign(new_y, (this->x - this->y)));
            }
        break;
      case 4: {
    (java::fr_assign(new_x, -this->x));
    (java::fr_assign(new_y, -this->y));
            }
        break;
      case 5: {
    (java::fr_assign(new_x, (this->y - this->x)));
    (java::fr_assign(new_y, (-this->x - this->y)));
            }
        break;
      case 6: {
    (java::fr_assign(new_x, this->y));
    (java::fr_assign(new_y, -this->x));
            }
        break;
      case 7: {
    (java::fr_assign(new_x, (this->x + this->y)));
    (java::fr_assign(new_y, (this->y - this->x)));
            }
        break;
      default: {
    (java::fr_assign(new_x, 0));
    (java::fr_assign(new_y, 0));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Direction*>(new geometry::planar::IntDirection(new_x, new_y));
}

int32_t IntDirection::compareTo(geometry::planar::Direction* p_other_direction) {
    return java::fr_num(-p_other_direction->compareTo(this));
}

int32_t IntDirection::compareTo(geometry::planar::BigIntDirection* p_other) {
    return java::fr_num(-p_other->compareTo(this));
}

double IntDirection::determinant(geometry::planar::IntDirection* p_other) {
    return java::fr_num(((static_cast<double>(this->x) * p_other->y) - (static_cast<double>(this->y) * p_other->x)));
}
}}
