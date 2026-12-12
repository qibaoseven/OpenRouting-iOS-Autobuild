#include "geometry/planar/Line.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
void Line::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_ptr(mark, a);
    debugMemoryLeak_trace_ptr(mark, b);
    debugMemoryLeak_trace_ptr(mark, dir);
}
const char* Line::type_name() const { return "Line"; }
Line::Line(geometry::planar::Point* p_a, geometry::planar::Point* p_b) {
    (java::fr_assign(this->a, p_a));
    (java::fr_assign(this->b, p_b));
    (java::fr_assign(this->dir, nullptr));
    if (!((java::narrow<geometry::planar::IntPoint*>(this->a) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(this->b) != nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x28\x70\x5f\x61\x2c\x20\x70\x5f\x62\x29\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x73\x20\x74\x69\x6c\x6c\x20\x6e\x6f\x77", 54));
    }
}

Line::Line(int32_t p_a_x, int32_t p_a_y, int32_t p_b_x, int32_t p_b_y) {
    (java::fr_assign(this->a, new geometry::planar::IntPoint(p_a_x, p_a_y)));
    (java::fr_assign(this->b, new geometry::planar::IntPoint(p_b_x, p_b_y)));
    (java::fr_assign(this->dir, nullptr));
}

Line::Line(geometry::planar::Point* p_a, geometry::planar::Direction* p_dir) {
    (java::fr_assign(this->a, p_a));
    geometry::planar::Vector* v = p_dir->get_vector();
    (java::fr_assign(this->b, p_a->translate_by(v)));
    delete v;
    (java::fr_assign(this->dir, p_dir));
    if (!((java::narrow<geometry::planar::IntPoint*>(this->a) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(this->b) != nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x28\x70\x5f\x61\x2c\x20\x70\x5f\x64\x69\x72\x29\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x73\x20\x74\x69\x6c\x6c\x20\x6e\x6f\x77", 56));
    }
}

geometry::planar::Line* Line::get_instance(geometry::planar::Point* p_a, geometry::planar::Direction* p_dir) {
    geometry::planar::Vector* v = p_dir->get_vector();
    geometry::planar::Point* b = java::narrow<geometry::planar::Point*>(p_a->translate_by(v));
    delete v;
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_a, b));
}

bool Line::equals(java::lang::Object* p_ob) {
    if (java::fr_eq(this, p_ob)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_ob, nullptr)) {
        return java::fr_num(false);
    }
    if (!(java::narrow<geometry::planar::Line*>(p_ob) != nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Line* other = java::narrow<geometry::planar::Line*>(java::narrow<geometry::planar::Line*>(p_ob));
    if ((!java::fr_eq(this->side_of(other->a), geometry::planar::Side::COLLINEAR))) {
        return java::fr_num(false);
    }
    return java::fr_num(this->direction()->equals(java::narrow<geometry::planar::Direction*>(other->direction())));
}

bool Line::fast_equals(geometry::planar::Line* p_other) {
    geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntPoint* this_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b));
    geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
    double dx1 = java::fr_num((other_a->x - this_a->x));
    double dy1 = java::fr_num((other_a->y - this_a->y));
    double dx2 = java::fr_num((this_b->x - this_a->x));
    double dy2 = java::fr_num((this_b->y - this_a->y));
    double det = java::fr_num(((dx1 * dy2) - (dx2 * dy1)));
    if ((!java::fr_eq(det, 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(this->direction()->equals(java::narrow<geometry::planar::Direction*>(p_other->direction())));
}

geometry::planar::Direction* Line::direction() {
    if (java::fr_eq(this->dir, nullptr)) {
        geometry::planar::Vector* d = java::narrow<geometry::planar::Vector*>(b->difference_by(this->a));
        (java::fr_assign(this->dir, geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Vector*>(d))));
        if (d != geometry::planar::Vector::ZERO)
            delete d;
    }
    return java::narrow<geometry::planar::Direction*>(this->dir);
}

geometry::planar::Side* Line::side_of(geometry::planar::Point* p_point) {
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(p_point->side_of(java::narrow<geometry::planar::Line*>(this)));
    return java::narrow<geometry::planar::Side*>(result->negate());
}

geometry::planar::Side* Line::side_of(geometry::planar::FloatPoint* p_point, double p_tolerance) {
    geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntPoint* this_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b));
    double det = java::fr_num((((this_b->y - this_a->y) * (p_point->x - this_a->x)) - ((this_b->x - this_a->x) * (p_point->y - this_a->y))));
    geometry::planar::Side* result = nullptr;
    if ((java::fr_cmp((det - p_tolerance), 0) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp((det + p_tolerance), 0) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::Side* Line::side_of(geometry::planar::FloatPoint* p_point) {
    return java::narrow<geometry::planar::Side*>(this->side_of(java::narrow<geometry::planar::FloatPoint*>(p_point), java::fr_num(0)));
}

geometry::planar::Side* Line::side_of_intersection(geometry::planar::Line* p_1, geometry::planar::Line* p_2) {
    geometry::planar::FloatPoint* intersection_approx = java::narrow<geometry::planar::FloatPoint*>(p_1->intersection_approx(java::narrow<geometry::planar::Line*>(p_2)));
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(this->side_of(java::narrow<geometry::planar::FloatPoint*>(intersection_approx), java::fr_num(1.0)));
    delete intersection_approx;
    if (java::fr_eq(result, geometry::planar::Side::COLLINEAR)) {
        geometry::planar::Point* intersection = java::narrow<geometry::planar::Point*>(p_1->intersection(java::narrow<geometry::planar::Line*>(p_2)));
        (java::fr_assign(result, this->side_of(intersection)));
        delete intersection;
    }
    return java::narrow<geometry::planar::Side*>(result);
}

bool Line::is_on_the_left(geometry::planar::TileShape* p_tile) {
    for (int32_t i = 0; (java::fr_cmp(i, p_tile->border_line_count()) < 0); ++i) {
        if (java::fr_eq(this->side_of(p_tile->corner(java::fr_num(i))), geometry::planar::Side::ON_THE_RIGHT)) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool Line::is_on_the_right(geometry::planar::TileShape* p_tile) {
    for (int32_t i = 0; (java::fr_cmp(i, p_tile->border_line_count()) < 0); ++i) {
        if (java::fr_eq(this->side_of(p_tile->corner(java::fr_num(i))), geometry::planar::Side::ON_THE_LEFT)) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

double Line::signed_distance(geometry::planar::FloatPoint* p_point) {
    geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntPoint* this_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b));
    double dx = java::fr_num((this_b->x - this_a->x));
    double dy = java::fr_num((this_b->y - this_a->y));
    double det = java::fr_num(((dy * (p_point->x - this_a->x)) - (dx * (p_point->y - this_a->y))));
    double length = java::fr_num(java::lang::Math::sqrt(((dx * dx) + (dy * dy))));
    return java::fr_num((det / length));
}

bool Line::overlaps(geometry::planar::Line* p_other) {
    return java::fr_num((java::fr_eq(this->side_of(p_other->a), geometry::planar::Side::COLLINEAR) && java::fr_eq(this->side_of(p_other->b), geometry::planar::Side::COLLINEAR)));
}

geometry::planar::Line* Line::opposite() {
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(this->b, this->a));
}

geometry::planar::Point* Line::intersection(geometry::planar::Line* p_other) {
    geometry::planar::IntVector* delta_1 = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(b->difference_by(this->a)));
    geometry::planar::IntVector* delta_2 = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_other->b->difference_by(p_other->a)));
    struct DropDeltas {
        geometry::planar::Vector* d1;
        geometry::planar::Vector* d2;
        ~DropDeltas()
        {
            if (d1 != geometry::planar::Vector::ZERO) delete d1;
            if (d2 != geometry::planar::Vector::ZERO) delete d2;
        }
    } drop_deltas{delta_1, delta_2};
    if (java::fr_eq(delta_1->x, 0)) {
        if (java::fr_eq(delta_2->y, 0)) {
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->y));
        }
        if (java::fr_eq(delta_2->x, delta_2->y)) {
            int32_t this_x = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->x);
            geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(this_x, ((other_a->y + this_x) - other_a->x)));
        }
        if (java::fr_eq(delta_2->x, -delta_2->y)) {
            int32_t this_x = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->x);
            geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(this_x, ((other_a->y + other_a->x) - this_x)));
        }
    } else     if (java::fr_eq(delta_1->y, 0)) {
        if (java::fr_eq(delta_2->x, 0)) {
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->y));
        }
        if (java::fr_eq(delta_2->x, delta_2->y)) {
            int32_t this_y = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->y);
            geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(((other_a->x + this_y) - other_a->y), this_y));
        }
        if (java::fr_eq(delta_2->x, -delta_2->y)) {
            int32_t this_y = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a)))->y);
            geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(((other_a->x + other_a->y) - this_y), this_y));
        }
    } else     if (java::fr_eq(delta_1->x, delta_1->y)) {
        if (java::fr_eq(delta_2->x, 0)) {
            int32_t other_x = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->x);
            geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(other_x, ((this_a->y + other_x) - this_a->x)));
        }
        if (java::fr_eq(delta_2->y, 0)) {
            int32_t other_y = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->y);
            geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(((this_a->x + other_y) - this_a->y), other_y));
        }
    } else     if (java::fr_eq(delta_1->x, -delta_1->y)) {
        if (java::fr_eq(delta_2->x, 0)) {
            int32_t other_x = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->x);
            geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(other_x, ((this_a->y + this_a->x) - other_x)));
        }
        if (java::fr_eq(delta_2->y, 0)) {
            int32_t other_y = java::fr_num(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a)))->y);
            geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
            return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(((this_a->x + this_a->y) - other_y), other_y));
        }
    }
    java::math::BigInteger det_1 = java::math::BigInteger::valueOf(java::narrow<geometry::planar::IntPoint*>(this->a)->determinant(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b))));
    java::math::BigInteger det_2 = java::math::BigInteger::valueOf(java::narrow<geometry::planar::IntPoint*>(p_other->a)->determinant(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->b))));
    java::math::BigInteger det = java::math::BigInteger::valueOf(delta_2->determinant(java::narrow<geometry::planar::IntVector*>(delta_1)));
    java::math::BigInteger tmp_1 = det_1.multiply(java::math::BigInteger::valueOf(delta_2->x));
    java::math::BigInteger tmp_2 = det_2.multiply(java::math::BigInteger::valueOf(delta_1->x));
    java::math::BigInteger is_x = tmp_1.subtract(tmp_2);
    (java::fr_assign(tmp_1, det_1.multiply(java::math::BigInteger::valueOf(delta_2->y))));
    (java::fr_assign(tmp_2, det_2.multiply(java::math::BigInteger::valueOf(delta_1->y))));
    java::math::BigInteger is_y = tmp_1.subtract(tmp_2);
    int32_t signum = java::fr_num(det.signum());
    if ((!java::fr_eq(signum, 0))) {
        if ((java::fr_cmp(signum, 0) < 0)) {
            (java::fr_assign(det, det.negate()));
            (java::fr_assign(is_x, is_x.negate()));
            (java::fr_assign(is_y, is_y.negate()));
        }
        if ((java::fr_eq(is_x.mod(det).signum(), 0) && java::fr_eq(is_y.mod(det).signum(), 0))) {
            (java::fr_assign(is_x, is_x.divide(det)));
            (java::fr_assign(is_y, is_y.divide(det)));
            if (((java::fr_cmp(java::lang::Math::abs(is_x.doubleValue()), geometry::planar::Limits::CRIT_INT) <= 0) && (java::fr_cmp(java::lang::Math::abs(is_y.doubleValue()), geometry::planar::Limits::CRIT_INT) <= 0))) {
                return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(is_x.intValue(), is_y.intValue()));
            }
            (java::fr_assign(det, java::math::BigInteger::ONE));
        }
    }
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(is_x, is_y, det));
}

geometry::planar::FloatPoint* Line::intersection_approx(geometry::planar::Line* p_other) {
    geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntPoint* this_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b));
    geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
    geometry::planar::IntPoint* other_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->b));
    double d1x = java::fr_num((this_b->x - this_a->x));
    double d1y = java::fr_num((this_b->y - this_a->y));
    double d2x = java::fr_num((other_b->x - other_a->x));
    double d2y = java::fr_num((other_b->y - other_a->y));
    double det_1 = java::fr_num(((static_cast<double>(this_a->x) * this_b->y) - (static_cast<double>(this_a->y) * this_b->x)));
    double det_2 = java::fr_num(((static_cast<double>(other_a->x) * other_b->y) - (static_cast<double>(other_a->y) * other_b->x)));
    double det = java::fr_num(((d2x * d1y) - (d2y * d1x)));
    double is_x;
    double is_y;
    if (java::fr_eq(det, 0)) {
        (java::fr_assign(is_x, java::lang::Integer::MAX_VALUE));
        (java::fr_assign(is_y, java::lang::Integer::MAX_VALUE));
    } else {
        (java::fr_assign(is_x, (((d2x * det_1) - (d1x * det_2)) / det)));
        (java::fr_assign(is_y, (((d2y * det_1) - (d1y * det_2)) / det)));
    }
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(is_x, is_y));
}

geometry::planar::Point* Line::perpendicular_projection(geometry::planar::Point* p_point) {
    return java::narrow<geometry::planar::Point*>(p_point->perpendicular_projection(java::narrow<geometry::planar::Line*>(this)));
}

geometry::planar::Line* Line::translate(double p_dist) {
    geometry::planar::IntPoint* ai = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntVector* v = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(this->direction()->get_vector()));
    double vxvx = java::fr_num((static_cast<double>(v->x) * v->x));
    double vyvy = java::fr_num((static_cast<double>(v->y) * v->y));
    double lenght = java::fr_num(java::lang::Math::sqrt((vxvx + vyvy)));
    geometry::planar::IntPoint* new_a = nullptr;
    if ((java::fr_cmp(vxvx, vyvy) <= 0)) {
        int32_t rel_x = java::fr_num(static_cast<int32_t>(java::lang::Math::round(((p_dist * lenght) / v->y))));
        (java::fr_assign(new_a, new geometry::planar::IntPoint((ai->x - rel_x), ai->y)));
    } else {
        int32_t rel_y = java::fr_num(static_cast<int32_t>(java::lang::Math::round(((p_dist * lenght) / v->x))));
        (java::fr_assign(new_a, new geometry::planar::IntPoint(ai->x, (ai->y + rel_y))));
    }
    delete v;
    return java::narrow<geometry::planar::Line*>(geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(new_a), java::narrow<geometry::planar::Direction*>(this->direction())));
}

geometry::planar::Line* Line::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Line*>(this);
    }
    geometry::planar::Point* new_a = java::narrow<geometry::planar::Point*>(a->translate_by(p_vector));
    geometry::planar::Point* new_b = java::narrow<geometry::planar::Point*>(b->translate_by(p_vector));
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(new_a, new_b));
}

bool Line::is_orthogonal() {
    return java::fr_num(this->direction()->is_orthogonal());
}

bool Line::is_diagonal() {
    return java::fr_num(this->direction()->is_diagonal());
}

bool Line::is_multiple_of_45_degree() {
    return java::fr_num(this->direction()->is_multiple_of_45_degree());
}

bool Line::is_parallel(geometry::planar::Line* p_other) {
    return java::fr_num(java::fr_eq(this->direction()->side_of(java::narrow<geometry::planar::Direction*>(p_other->direction())), geometry::planar::Side::COLLINEAR));
}

bool Line::is_perpendicular(geometry::planar::Line* p_other) {
    geometry::planar::Vector* v1 = java::narrow<geometry::planar::Vector*>(this->direction()->get_vector());
    geometry::planar::Vector* v2 = java::narrow<geometry::planar::Vector*>(p_other->direction()->get_vector());
    return java::fr_num(java::fr_eq(v1->projection(v2), datastructures::Signum::ZERO));
}

bool Line::is_equal_or_opposite(geometry::planar::Line* p_other) {
    return java::fr_num((java::fr_eq(this->side_of(p_other->a), geometry::planar::Side::COLLINEAR) && java::fr_eq(this->side_of(p_other->b), geometry::planar::Side::COLLINEAR)));
}

double Line::cos_angle(geometry::planar::Line* p_other) {
    geometry::planar::Vector* v1 = java::narrow<geometry::planar::Vector*>(b->difference_by(this->a));
    geometry::planar::Vector* v2 = java::narrow<geometry::planar::Vector*>(p_other->b->difference_by(p_other->a));
    return java::fr_num(v1->cos_angle(java::narrow<geometry::planar::Vector*>(v2)));
}

int32_t Line::compareTo(geometry::planar::Line* p_other) {
    geometry::planar::IntPoint* this_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->a));
    geometry::planar::IntPoint* this_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->b));
    geometry::planar::IntPoint* other_a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->a));
    geometry::planar::IntPoint* other_b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_other->b));
    int32_t dx1 = java::fr_num((this_b->x - this_a->x));
    int32_t dy1 = java::fr_num((this_b->y - this_a->y));
    int32_t dx2 = java::fr_num((other_b->x - other_a->x));
    int32_t dy2 = java::fr_num((other_b->y - other_a->y));
    if ((java::fr_cmp(dy1, 0) > 0)) {
        if ((java::fr_cmp(dy2, 0) < 0)) {
            return java::fr_num(-1);
        }
        if (java::fr_eq(dy2, 0)) {
            if ((java::fr_cmp(dx2, 0) > 0)) {
                return java::fr_num(1);
            }
            return java::fr_num(-1);
        }
    } else     if ((java::fr_cmp(dy1, 0) < 0)) {
        if ((java::fr_cmp(dy2, 0) >= 0)) {
            return java::fr_num(1);
        }
    } else {
        if ((java::fr_cmp(dx1, 0) > 0)) {
            if (((!java::fr_eq(dy2, 0)) || (java::fr_cmp(dx2, 0) < 0))) {
                return java::fr_num(-1);
            }
            return java::fr_num(0);
        }
        if (((java::fr_cmp(dy2, 0) > 0) || (java::fr_eq(dy2, 0) && (java::fr_cmp(dx2, 0) > 0)))) {
            return java::fr_num(1);
        }
        if ((java::fr_cmp(dy2, 0) < 0)) {
            return java::fr_num(-1);
        }
        return java::fr_num(0);
    }
    double determinant = java::fr_num(((static_cast<double>(dx2) * dy1) - (static_cast<double>(dy2) * dx1)));
    return java::fr_num(datastructures::Signum::as_int(java::fr_num(determinant)));
}

double Line::function_value_approx(double p_x) {
    geometry::planar::FloatPoint* p1 = java::narrow<geometry::planar::FloatPoint*>(a->to_float());
    geometry::planar::FloatPoint* p2 = java::narrow<geometry::planar::FloatPoint*>(b->to_float());
    double dx = java::fr_num((p2->x - p1->x));
    if (java::fr_eq(dx, 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x66\x75\x6e\x63\x74\x69\x6f\x6e\x5f\x76\x61\x6c\x75\x65\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x6c\x69\x6e\x65\x20\x69\x73\x20\x76\x65\x72\x74\x69\x63\x61\x6c", 39));
        return java::fr_num(0);
    }
    double dy = java::fr_num((p2->y - p1->y));
    double det = java::fr_num(((p1->x * p2->y) - (p2->x * p1->y)));
    double result = java::fr_num((((dy * p_x) - det) / dx));
    return java::fr_num(result);
}

double Line::function_in_y_value_approx(double p_y) {
    geometry::planar::FloatPoint* p1 = java::narrow<geometry::planar::FloatPoint*>(a->to_float());
    geometry::planar::FloatPoint* p2 = java::narrow<geometry::planar::FloatPoint*>(b->to_float());
    double dy = java::fr_num((p2->y - p1->y));
    if (java::fr_eq(dy, 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x66\x75\x6e\x63\x74\x69\x6f\x6e\x5f\x69\x6e\x5f\x79\x5f\x76\x61\x6c\x75\x65\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x6c\x69\x6e\x65\x20\x69\x73\x20\x68\x6f\x72\x69\x7a\x6f\x6e\x74\x61\x6c", 46));
        return java::fr_num(0);
    }
    double dx = java::fr_num((p2->x - p1->x));
    double det = java::fr_num(((p1->x * p2->y) - (p2->x * p1->y)));
    double result = java::fr_num((((dx * p_y) + det) / dy));
    return java::fr_num(result);
}

geometry::planar::Direction* Line::perpendicular_direction(geometry::planar::Point* p_from_point) {
    geometry::planar::Side* line_side = java::narrow<geometry::planar::Side*>(this->side_of(p_from_point));
    if (java::fr_eq(line_side, geometry::planar::Side::COLLINEAR)) {
        return nullptr;
    }
    geometry::planar::Direction* dir1 = java::narrow<geometry::planar::Direction*>(this->direction()->turn_45_degree(java::fr_num(2)));
    geometry::planar::Direction* dir2 = java::narrow<geometry::planar::Direction*>(this->direction()->turn_45_degree(java::fr_num(6)));
    geometry::planar::Point* check_point_1 = java::narrow<geometry::planar::Point*>(p_from_point->translate_by(dir1->get_vector()));
    if ((!java::fr_eq(this->side_of(check_point_1), line_side))) {
        return java::narrow<geometry::planar::Direction*>(dir1);
    }
    geometry::planar::Point* check_point_2 = java::narrow<geometry::planar::Point*>(p_from_point->translate_by(dir2->get_vector()));
    if ((!java::fr_eq(this->side_of(check_point_2), line_side))) {
        return java::narrow<geometry::planar::Direction*>(dir2);
    }
    geometry::planar::FloatPoint* nearest_line_point = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float()->projection_approx(java::narrow<geometry::planar::Line*>(this)));
    geometry::planar::Direction* result = nullptr;
    if ((java::fr_cmp(nearest_line_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(check_point_1->to_float())), nearest_line_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(check_point_2->to_float()))) <= 0)) {
        (java::fr_assign(result, dir1));
    } else {
        (java::fr_assign(result, dir2));
    }
    return java::narrow<geometry::planar::Direction*>(result);
}

geometry::planar::Line* Line::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    geometry::planar::Point* new_a = java::narrow<geometry::planar::Point*>(a->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole)));
    geometry::planar::Point* new_b = java::narrow<geometry::planar::Point*>(b->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole)));
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(new_a, new_b));
}

geometry::planar::Line* Line::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    geometry::planar::Point* new_a = java::narrow<geometry::planar::Point*>(b->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole)));
    geometry::planar::Point* new_b = java::narrow<geometry::planar::Point*>(a->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole)));
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(new_a, new_b));
}

geometry::planar::Line* Line::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    geometry::planar::Point* new_a = java::narrow<geometry::planar::Point*>(b->mirror_horizontal(java::narrow<geometry::planar::Point*>(p_pole)));
    geometry::planar::Point* new_b = java::narrow<geometry::planar::Point*>(a->mirror_horizontal(java::narrow<geometry::planar::Point*>(p_pole)));
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(new_a, new_b));
}
}}
