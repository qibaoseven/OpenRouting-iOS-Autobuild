#include "geometry/planar/IntPoint.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
IntPoint::IntPoint(int32_t p_x, int32_t p_y) {
    if (((java::fr_cmp(java::lang::Math::abs(p_x), geometry::planar::Limits::CRIT_INT) > 0) || (java::fr_cmp(java::lang::Math::abs(p_y), geometry::planar::Limits::CRIT_INT) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x61\x72\x6e\x69\x6e\x67\x20\x69\x6e\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x3a\x20\x70\x5f\x78\x20\x6f\x72\x20\x70\x5f\x79\x20\x74\x6f\x20\x62\x69\x67", 38));
    }
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
}

bool IntPoint::equals(java::lang::Object* p_ob) {
    if (java::fr_eq(this, p_ob)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_ob, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->getClass(), p_ob->getClass()))) {
        return java::fr_num(false);
    }
    geometry::planar::IntPoint* other = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_ob));
    return java::fr_num((java::fr_eq(this->x, other->x) && java::fr_eq(this->y, other->y)));
}

bool IntPoint::is_infinite() {
    return java::fr_num(false);
}

geometry::planar::IntBox* IntPoint::surrounding_box() {
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(this, this));
}

geometry::planar::IntOctagon* IntPoint::surrounding_octagon() {
    int32_t tmp_1 = java::fr_num((this->x - this->y));
    int32_t tmp_2 = java::fr_num((this->x + this->y));
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(this->x, this->y, this->x, this->y, tmp_1, tmp_1, tmp_2, tmp_2));
}

bool IntPoint::is_contained_in(geometry::planar::IntBox* p_box) {
    return java::fr_num(((((java::fr_cmp(this->x, p_box->ll->x) >= 0) && (java::fr_cmp(this->y, p_box->ll->y) >= 0)) && (java::fr_cmp(this->x, p_box->ur->x) <= 0)) && (java::fr_cmp(this->y, p_box->ur->y) <= 0)));
}

geometry::planar::Point* IntPoint::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Point*>(this);
    }
    return java::narrow<geometry::planar::Point*>(p_vector->add_to(this));
}

geometry::planar::Point* IntPoint::translate_by(geometry::planar::IntVector* p_vector) {
    return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint((this->x + p_vector->x), (this->y + p_vector->y)));
}

geometry::planar::Point* IntPoint::translate_by(geometry::planar::RationalVector* p_vector) {
    return java::narrow<geometry::planar::Point*>(p_vector->add_to(this));
}

geometry::planar::Vector* IntPoint::difference_by(geometry::planar::Point* p_other) {
    geometry::planar::Vector* tmp = java::narrow<geometry::planar::Vector*>(p_other->difference_by(this));
    geometry::planar::Vector* result = tmp->negate();
    if (result != tmp && tmp != geometry::planar::Vector::ZERO)
        delete tmp;
    return result;
}

geometry::planar::Vector* IntPoint::difference_by(geometry::planar::RationalPoint* p_other) {
    geometry::planar::Vector* tmp = java::narrow<geometry::planar::Vector*>(p_other->difference_by(this));
    geometry::planar::Vector* result = tmp->negate();
    if (result != tmp && tmp != geometry::planar::Vector::ZERO)
        delete tmp;
    return result;
}

geometry::planar::Vector* IntPoint::difference_by(geometry::planar::IntPoint* p_other) {
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector((this->x - p_other->x), (this->y - p_other->y)));
}

geometry::planar::Side* IntPoint::side_of(geometry::planar::Line* p_line) {
    geometry::planar::Vector* v1 = java::narrow<geometry::planar::Vector*>(this->difference_by(p_line->a));
    geometry::planar::Vector* v2 = java::narrow<geometry::planar::Vector*>(p_line->b->difference_by(p_line->a));
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(v1->side_of(v2));
    delete v1;
    delete v2;
    return result;
}

geometry::planar::FloatPoint* IntPoint::to_float() {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(this->x, this->y));
}

int64_t IntPoint::determinant(geometry::planar::IntPoint* p_other) {
    return java::fr_num(((static_cast<int64_t>(this->x) * p_other->y) - (static_cast<int64_t>(this->y) * p_other->x)));
}

geometry::planar::Point* IntPoint::perpendicular_projection(geometry::planar::Line* p_line) {
    geometry::planar::IntVector* v = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_line->b->difference_by(p_line->a)));
    java::math::BigInteger vxvx = java::math::BigInteger::valueOf((static_cast<int64_t>(v->x) * v->x));
    java::math::BigInteger vyvy = java::math::BigInteger::valueOf((static_cast<int64_t>(v->y) * v->y));
    java::math::BigInteger vxvy = java::math::BigInteger::valueOf((static_cast<int64_t>(v->x) * v->y));
    java::math::BigInteger denominator = vxvx.add(vyvy);
    java::math::BigInteger det = java::math::BigInteger::valueOf(java::narrow<geometry::planar::IntPoint*>(p_line->a)->determinant(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_line->b))));
    java::math::BigInteger point_x = java::math::BigInteger::valueOf(this->x);
    java::math::BigInteger point_y = java::math::BigInteger::valueOf(this->y);
    java::math::BigInteger tmp1 = vxvx.multiply(point_x);
    java::math::BigInteger tmp2 = vxvy.multiply(point_y);
    (java::fr_assign(tmp1, tmp1.add(tmp2)));
    (java::fr_assign(tmp2, det.multiply(java::math::BigInteger::valueOf(v->y))));
    java::math::BigInteger proj_x = tmp1.add(tmp2);
    (java::fr_assign(tmp1, vxvy.multiply(point_x)));
    (java::fr_assign(tmp2, vyvy.multiply(point_y)));
    (java::fr_assign(tmp1, tmp1.add(tmp2)));
    (java::fr_assign(tmp2, det.multiply(java::math::BigInteger::valueOf(v->x))));
    delete v;
    java::math::BigInteger proj_y = tmp1.subtract(tmp2);
    int32_t signum = java::fr_num(denominator.signum());
    if ((!java::fr_eq(signum, 0))) {
        if ((java::fr_cmp(signum, 0) < 0)) {
            (java::fr_assign(denominator, denominator.negate()));
            (java::fr_assign(proj_x, proj_x.negate()));
            (java::fr_assign(proj_y, proj_y.negate()));
        }
        if ((java::fr_eq(proj_x.mod(denominator).signum(), 0) && java::fr_eq(proj_y.mod(denominator).signum(), 0))) {
            (java::fr_assign(proj_x, proj_x.divide(denominator)));
            (java::fr_assign(proj_y, proj_y.divide(denominator)));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(proj_x.intValue(), proj_y.intValue()));
        }
    }
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(proj_x, proj_y, denominator));
}

double IntPoint::signed_area(geometry::planar::IntPoint* p_1, geometry::planar::IntPoint* p_2) {
    geometry::planar::IntVector* d21 = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_2->difference_by(p_1)));
    geometry::planar::IntVector* d01 = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(this->difference_by(p_1)));
    double result = d21->determinant(d01);
    delete d21;
    delete d01;
    return result;
}

double IntPoint::distance_square(geometry::planar::IntPoint* p_to_point) {
    double dx = java::fr_num((p_to_point->x - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x));
    double dy = java::fr_num((p_to_point->y - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y));
    return java::fr_num(((dx * dx) + (dy * dy)));
}

double IntPoint::distance(geometry::planar::IntPoint* p_to_point) {
    return java::fr_num(java::lang::Math::sqrt(this->distance_square(java::narrow<geometry::planar::IntPoint*>(p_to_point))));
}

geometry::planar::IntPoint* IntPoint::orthogonal_projection(geometry::planar::IntPoint* p_other) {
    geometry::planar::IntPoint* result = nullptr;
    int32_t horizontal_distance = java::fr_num(java::lang::Math::abs((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x - p_other->x)));
    int32_t vertical_distance = java::fr_num(java::lang::Math::abs((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y - p_other->y)));
    if ((java::fr_cmp(horizontal_distance, vertical_distance) <= 0)) {
        (java::fr_assign(result, new geometry::planar::IntPoint(p_other->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
    } else {
        (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_other->y)));
    }
    return java::narrow<geometry::planar::IntPoint*>(result);
}

geometry::planar::IntPoint* IntPoint::fortyfive_degree_projection(geometry::planar::IntPoint* p_other) {
    int32_t dx = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x - p_other->x));
    int32_t dy = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y - p_other->y));
    java::Array<double> dist_arr = java::Array<double>(4);
    (java::fr_assign(dist_arr[0], java::lang::Math::abs(dx)));
    (java::fr_assign(dist_arr[1], java::lang::Math::abs(dy)));
    double diagonal_1 = java::fr_num(((static_cast<double>(dy) - static_cast<double>(dx)) / 2));
    double diagonal_2 = java::fr_num(((static_cast<double>(dy) + static_cast<double>(dx)) / 2));
    (java::fr_assign(dist_arr[2], java::lang::Math::abs(diagonal_1)));
    (java::fr_assign(dist_arr[3], java::lang::Math::abs(diagonal_2)));
    double min_dist = java::fr_num(dist_arr[0]);
    for (int32_t i = 1; (java::fr_cmp(i, 4) < 0); ++i) {
        if ((java::fr_cmp(dist_arr[i], min_dist) < 0)) {
            (java::fr_assign(min_dist, dist_arr[i]));
        }
    }
    geometry::planar::IntPoint* result = nullptr;
    if (java::fr_eq(min_dist, dist_arr[0])) {
        (java::fr_assign(result, new geometry::planar::IntPoint(p_other->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
    } else     if (java::fr_eq(min_dist, dist_arr[1])) {
        (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_other->y)));
    } else     if (java::fr_eq(min_dist, dist_arr[2])) {
        int32_t diagonal_value = java::fr_num(static_cast<int32_t>(diagonal_2));
        (java::fr_assign(result, new geometry::planar::IntPoint((p_other->x + diagonal_value), (p_other->y + diagonal_value))));
    } else {
        int32_t diagonal_value = java::fr_num(static_cast<int32_t>(diagonal_1));
        (java::fr_assign(result, new geometry::planar::IntPoint((p_other->x - diagonal_value), (p_other->y + diagonal_value))));
    }
    return java::narrow<geometry::planar::IntPoint*>(result);
}

geometry::planar::IntPoint* IntPoint::fortyfive_degree_corner(geometry::planar::IntPoint* p_to_point, bool p_left_turn) {
    int32_t dx = java::fr_num((p_to_point->x - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x));
    int32_t dy = java::fr_num((p_to_point->y - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y));
    geometry::planar::IntPoint* result = nullptr;
    if (((java::fr_cmp(dy, 0) > 0) && (java::fr_cmp(dy, dx) < 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint((p_to_point->x - dy), java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x + dy), p_to_point->y)));
        }
    } else     if (((java::fr_cmp(dx, 0) > 0) && (java::fr_cmp(dy, dx) > 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y + dx))));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, (p_to_point->y - dx))));
        }
    } else     if (((java::fr_cmp(dx, 0) < 0) && (java::fr_cmp(dy, -dx) > 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, (p_to_point->y + dx))));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y - dx))));
        }
    } else     if (((java::fr_cmp(dy, 0) > 0) && (java::fr_cmp(dy, -dx) < 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x - dy), p_to_point->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint((p_to_point->x + dy), java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        }
    } else     if (((java::fr_cmp(dy, 0) < 0) && (java::fr_cmp(dy, dx) > 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint((p_to_point->x - dy), java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x + dy), p_to_point->y)));
        }
    } else     if (((java::fr_cmp(dx, 0) < 0) && (java::fr_cmp(dy, dx) < 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y + dx))));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, (p_to_point->y - dx))));
        }
    } else     if (((java::fr_cmp(dx, 0) > 0) && (java::fr_cmp(dy, -dx) < 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, (p_to_point->y + dx))));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y - dx))));
        }
    } else     if (((java::fr_cmp(dy, 0) < 0) && (java::fr_cmp(dy, -dx) > 0))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x - dy), p_to_point->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint((p_to_point->x + dy), java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        }
    } else {
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<geometry::planar::IntPoint*>(result);
}

geometry::planar::IntPoint* IntPoint::ninety_degree_corner(geometry::planar::IntPoint* p_to_point, bool p_left_turn) {
    int32_t dx = java::fr_num((p_to_point->x - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x));
    int32_t dy = java::fr_num((p_to_point->y - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y));
    geometry::planar::IntPoint* result = nullptr;
    if ((((java::fr_cmp(dx, 0) > 0) && (java::fr_cmp(dy, 0) > 0)) || ((java::fr_cmp(dx, 0) < 0) && (java::fr_cmp(dy, 0) < 0)))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_to_point->y)));
        }
    } else     if ((((java::fr_cmp(dx, 0) < 0) && (java::fr_cmp(dy, 0) > 0)) || ((java::fr_cmp(dx, 0) > 0) && (java::fr_cmp(dy, 0) < 0)))) {
        if (p_left_turn) {
            (java::fr_assign(result, new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_to_point->y)));
        } else {
            (java::fr_assign(result, new geometry::planar::IntPoint(p_to_point->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y)));
        }
    } else {
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<geometry::planar::IntPoint*>(result);
}

int32_t IntPoint::compare_x(geometry::planar::Point* p_other) {
    return java::fr_num(-p_other->compare_x(this));
}

int32_t IntPoint::compare_y(geometry::planar::Point* p_other) {
    return java::fr_num(-p_other->compare_y(this));
}

int32_t IntPoint::compare_x(geometry::planar::IntPoint* p_other) {
    int32_t result;
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_other->x) > 0)) {
        (java::fr_assign(result, 1));
    } else     if (java::fr_eq(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->x, p_other->x)) {
        (java::fr_assign(result, 0));
    } else {
        (java::fr_assign(result, -1));
    }
    return java::fr_num(result);
}

int32_t IntPoint::compare_y(geometry::planar::IntPoint* p_other) {
    int32_t result;
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y, p_other->y) > 0)) {
        (java::fr_assign(result, 1));
    } else     if (java::fr_eq(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this))->y, p_other->y)) {
        (java::fr_assign(result, 0));
    } else {
        (java::fr_assign(result, -1));
    }
    return java::fr_num(result);
}

int32_t IntPoint::compare_x(geometry::planar::RationalPoint* p_other) {
    return java::fr_num(-p_other->compare_x(this));
}

int32_t IntPoint::compare_y(geometry::planar::RationalPoint* p_other) {
    return java::fr_num(-p_other->compare_y(this));
}
}}
