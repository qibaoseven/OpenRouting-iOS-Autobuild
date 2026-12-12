#include "geometry/planar/BigIntDirection.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
BigIntDirection::BigIntDirection(java::math::BigInteger p_x, java::math::BigInteger p_y) {
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
}

BigIntDirection::BigIntDirection(geometry::planar::IntDirection* p_dir) {
    (java::fr_assign(this->x, java::math::BigInteger::valueOf(p_dir->x)));
    (java::fr_assign(this->y, java::math::BigInteger::valueOf(p_dir->y)));
}

bool BigIntDirection::is_orthogonal() {
    return java::fr_num((java::fr_eq(x.signum(), 0) || java::fr_eq(y.signum(), 0)));
}

bool BigIntDirection::is_diagonal() {
    return java::fr_num(x.abs().equals(y.abs()));
}

geometry::planar::Vector* BigIntDirection::get_vector() {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(this->x, this->y, java::math::BigInteger::ONE));
}

geometry::planar::Direction* BigIntDirection::turn_45_degree(int32_t p_factor) {
    java::lang::System::out.println(QString::fromUtf8("\x42\x69\x67\x49\x6e\x74\x44\x69\x72\x65\x63\x74\x69\x6f\x6e\x3a\x20\x74\x75\x72\x6e\x5f\x34\x35\x5f\x64\x65\x67\x72\x65\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 51));
    return java::narrow<geometry::planar::Direction*>(this);
}

geometry::planar::Direction* BigIntDirection::opposite() {
    return java::narrow<geometry::planar::Direction*>(new geometry::planar::BigIntDirection(x.negate(), y.negate()));
}

int32_t BigIntDirection::compareTo(geometry::planar::Direction* p_other_direction) {
    return java::fr_num(-p_other_direction->compareTo(this));
}

int32_t BigIntDirection::compareTo(geometry::planar::IntDirection* p_other) {
    geometry::planar::BigIntDirection* other = java::narrow<geometry::planar::BigIntDirection*>(new geometry::planar::BigIntDirection(p_other));
    return java::fr_num(this->compareTo(other));
}

int32_t BigIntDirection::compareTo(geometry::planar::BigIntDirection* p_other) {
    int32_t x1 = java::fr_num(x.signum());
    int32_t y1 = java::fr_num(y.signum());
    int32_t x2 = java::fr_num(p_other->x.signum());
    int32_t y2 = java::fr_num(p_other->y.signum());
    if ((java::fr_cmp(y1, 0) > 0)) {
        if ((java::fr_cmp(y2, 0) < 0)) {
            return java::fr_num(-1);
        }
        if (java::fr_eq(y2, 0)) {
            if ((java::fr_cmp(x2, 0) > 0)) {
                return java::fr_num(1);
            }
            return java::fr_num(-1);
        }
    } else     if ((java::fr_cmp(y1, 0) < 0)) {
        if ((java::fr_cmp(y2, 0) >= 0)) {
            return java::fr_num(1);
        }
    } else {
        if ((java::fr_cmp(x1, 0) > 0)) {
            if (((!java::fr_eq(y2, 0)) || (java::fr_cmp(x2, 0) < 0))) {
                return java::fr_num(-1);
            }
            return java::fr_num(0);
        }
        if (((java::fr_cmp(y2, 0) > 0) || (java::fr_eq(y2, 0) && (java::fr_cmp(x2, 0) > 0)))) {
            return java::fr_num(1);
        }
        if ((java::fr_cmp(y2, 0) < 0)) {
            return java::fr_num(-1);
        }
        return java::fr_num(0);
    }
    java::math::BigInteger tmp_1 = y.multiply(p_other->x);
    java::math::BigInteger tmp_2 = x.multiply(p_other->y);
    java::math::BigInteger determinant = tmp_1.subtract(tmp_2);
    return java::fr_num(determinant.signum());
}
}}
