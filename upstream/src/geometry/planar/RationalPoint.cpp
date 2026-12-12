#include "geometry/planar/RationalPoint.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/BigIntAux.h"
#include "datastructures/BigIntAux.h"

namespace geometry { namespace planar {
RationalPoint::RationalPoint(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z) {
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
    (java::fr_assign(this->z, p_z));
    if ((java::fr_cmp(p_z.signum(), 0) < 0)) {
        throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x52\x61\x74\x69\x6f\x6e\x61\x6c\x50\x6f\x69\x6e\x74\x3a\x20\x70\x5f\x7a\x20\x69\x73\x20\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x20\x62\x65\x20\x3e\x3d\x20\x30", 41));
    }
}

RationalPoint::RationalPoint(geometry::planar::IntPoint* p_point) {
    (java::fr_assign(this->x, java::math::BigInteger::valueOf(p_point->x)));
    (java::fr_assign(this->y, java::math::BigInteger::valueOf(p_point->y)));
    (java::fr_assign(this->z, java::math::BigInteger::ONE));
}

geometry::planar::FloatPoint* RationalPoint::to_float() {
    double xd = java::fr_num(x.doubleValue());
    double yd = java::fr_num(y.doubleValue());
    double zd = java::fr_num(z.doubleValue());
    if (java::fr_eq(zd, 0)) {
        (java::fr_assign(xd, java::lang::Float::MAX_VALUE));
        (java::fr_assign(yd, java::lang::Float::MAX_VALUE));
    } else {
        (xd /= zd);
        (yd /= zd);
    }
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(xd, yd));
}

bool RationalPoint::equals(java::lang::Object* p_ob) {
    if (java::fr_eq(this, p_ob)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_ob, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->getClass(), p_ob->getClass()))) {
        return java::fr_num(false);
    }
    geometry::planar::RationalPoint* other = java::narrow<geometry::planar::RationalPoint*>(java::narrow<geometry::planar::RationalPoint*>(p_ob));
    java::math::BigInteger det = datastructures::BigIntAux::determinant(this->x, other->x, this->z, other->z);
    if ((!java::fr_eq(det.signum(), 0))) {
        return java::fr_num(false);
    }
    (java::fr_assign(det, datastructures::BigIntAux::determinant(this->y, other->y, this->z, other->z)));
    return java::fr_num(java::fr_eq(det.signum(), 0));
}

bool RationalPoint::is_infinite() {
    return java::fr_num(java::fr_eq(z.signum(), 0));
}

geometry::planar::IntBox* RationalPoint::surrounding_box() {
    geometry::planar::FloatPoint* fp = java::narrow<geometry::planar::FloatPoint*>(this->to_float());
    int32_t llx = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(fp->x)));
    int32_t lly = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(fp->y)));
    int32_t urx = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(fp->x)));
    int32_t ury = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(fp->y)));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

geometry::planar::IntOctagon* RationalPoint::surrounding_octagon() {
    geometry::planar::FloatPoint* fp = java::narrow<geometry::planar::FloatPoint*>(this->to_float());
    int32_t lx = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(fp->x)));
    int32_t ly = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(fp->y)));
    int32_t rx = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(fp->x)));
    int32_t uy = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(fp->y)));
    double tmp = java::fr_num((fp->x - fp->y));
    int32_t ulx = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(tmp)));
    int32_t lrx = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(tmp)));
    (java::fr_assign(tmp, (fp->x + fp->y)));
    int32_t llx = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(tmp)));
    int32_t urx = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(tmp)));
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(lx, ly, rx, uy, ulx, lrx, llx, urx));
}

bool RationalPoint::is_contained_in(geometry::planar::IntBox* p_box) {
    java::math::BigInteger tmp = java::math::BigInteger::valueOf(p_box->ll->x).multiply(this->z);
    if ((java::fr_cmp(x.compareTo(tmp), 0) < 0)) {
        return java::fr_num(false);
    }
    (java::fr_assign(tmp, java::math::BigInteger::valueOf(p_box->ll->y).multiply(this->z)));
    if ((java::fr_cmp(y.compareTo(tmp), 0) < 0)) {
        return java::fr_num(false);
    }
    (java::fr_assign(tmp, java::math::BigInteger::valueOf(p_box->ur->x).multiply(this->z)));
    if ((java::fr_cmp(x.compareTo(tmp), 0) > 0)) {
        return java::fr_num(false);
    }
    (java::fr_assign(tmp, java::math::BigInteger::valueOf(p_box->ur->y).multiply(this->z)));
    if ((java::fr_cmp(y.compareTo(tmp), 0) > 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::Point* RationalPoint::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Point*>(this);
    }
    return java::narrow<geometry::planar::Point*>(p_vector->add_to(this));
}

geometry::planar::Point* RationalPoint::translate_by(geometry::planar::IntVector* p_vector) {
    geometry::planar::RationalVector* vector = java::narrow<geometry::planar::RationalVector*>(new geometry::planar::RationalVector(p_vector));
    return java::narrow<geometry::planar::Point*>(this->translate_by(vector));
}

geometry::planar::Point* RationalPoint::translate_by(geometry::planar::RationalVector* p_vector) {
    java::Array<java::math::BigInteger> v1 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v1[0], this->x));
    (java::fr_assign(v1[1], this->y));
    (java::fr_assign(v1[2], this->z));
    java::Array<java::math::BigInteger> v2 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v2[0], p_vector->x));
    (java::fr_assign(v2[1], p_vector->y));
    (java::fr_assign(v2[2], p_vector->z));
    java::Array<java::math::BigInteger> result = datastructures::BigIntAux::add_rational_coordinates(v1, v2);
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(result[0], result[1], result[2]));
}

geometry::planar::Vector* RationalPoint::difference_by(geometry::planar::Point* p_other) {
    geometry::planar::Vector* tmp = java::narrow<geometry::planar::Vector*>(p_other->difference_by(this));
    geometry::planar::Vector* result = tmp->negate();
    if (result != tmp && tmp != geometry::planar::Vector::ZERO)
        delete tmp;
    return result;
}

geometry::planar::Vector* RationalPoint::difference_by(geometry::planar::IntPoint* p_other) {
    geometry::planar::RationalPoint other(p_other);
    return java::narrow<geometry::planar::Vector*>(this->difference_by(&other));
}

geometry::planar::Vector* RationalPoint::difference_by(geometry::planar::RationalPoint* p_other) {
    java::Array<java::math::BigInteger> v1 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v1[0], this->x));
    (java::fr_assign(v1[1], this->y));
    (java::fr_assign(v1[2], this->z));
    java::Array<java::math::BigInteger> v2 = java::Array<java::math::BigInteger>(3);
    (java::fr_assign(v2[0], p_other->x.negate()));
    (java::fr_assign(v2[1], p_other->y.negate()));
    (java::fr_assign(v2[2], p_other->z));
    java::Array<java::math::BigInteger> result = datastructures::BigIntAux::add_rational_coordinates(v1, v2);
    return java::narrow<geometry::planar::Vector*>(new geometry::planar::RationalVector(result[0], result[1], result[2]));
}

geometry::planar::Side* RationalPoint::side_of(geometry::planar::Point* p_1, geometry::planar::Point* p_2) {
    geometry::planar::Vector* v1 = java::narrow<geometry::planar::Vector*>(this->difference_by(p_1));
    geometry::planar::Vector* v2 = java::narrow<geometry::planar::Vector*>(p_2->difference_by(p_1));
    geometry::planar::Side* result = v1->side_of(v2);
    if (v1 != geometry::planar::Vector::ZERO)
        delete v1;
    if (v2 != geometry::planar::Vector::ZERO)
        delete v2;
    return result;
}

geometry::planar::Side* RationalPoint::side_of(geometry::planar::Line* p_line) {
    return java::narrow<geometry::planar::Side*>(this->side_of(java::narrow<geometry::planar::Point*>(p_line->a), java::narrow<geometry::planar::Point*>(p_line->b)));
}

geometry::planar::Point* RationalPoint::perpendicular_projection(geometry::planar::Line* p_line) {
    geometry::planar::IntVector* v = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_line->b->difference_by(p_line->a)));
    java::math::BigInteger vxvx = java::math::BigInteger::valueOf((static_cast<int64_t>(v->x) * v->x));
    java::math::BigInteger vyvy = java::math::BigInteger::valueOf((static_cast<int64_t>(v->y) * v->y));
    java::math::BigInteger vxvy = java::math::BigInteger::valueOf((static_cast<int64_t>(v->x) * v->y));
    java::math::BigInteger denominator = vxvx.add(vyvy);
    java::math::BigInteger det = java::math::BigInteger::valueOf(java::narrow<geometry::planar::IntPoint*>(p_line->a)->determinant(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(p_line->b))));
    java::math::BigInteger tmp1 = vxvx.multiply(this->x);
    java::math::BigInteger tmp2 = vxvy.multiply(this->y);
    (java::fr_assign(tmp1, tmp1.add(tmp2)));
    (java::fr_assign(tmp2, det.multiply(java::math::BigInteger::valueOf(v->y))));
    (java::fr_assign(tmp2, tmp2.multiply(this->z)));
    java::math::BigInteger proj_x = tmp1.add(tmp2);
    (java::fr_assign(tmp1, vxvy.multiply(this->x)));
    (java::fr_assign(tmp2, vyvy.multiply(this->y)));
    (java::fr_assign(tmp1, tmp1.add(tmp2)));
    (java::fr_assign(tmp2, det.multiply(java::math::BigInteger::valueOf(v->x))));
    delete v;
    (java::fr_assign(tmp2, tmp2.multiply(this->z)));
    java::math::BigInteger proj_y = tmp1.add(tmp2);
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
            if (((java::fr_cmp(proj_x.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0) && (java::fr_cmp(proj_y.abs().compareTo(geometry::planar::Limits::CRIT_INT_BIG), 0) <= 0))) {
                return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(proj_x.intValue(), proj_y.intValue()));
            }
            (java::fr_assign(denominator, java::math::BigInteger::ONE));
        }
    }
    return java::narrow<geometry::planar::Point*>(new geometry::planar::RationalPoint(proj_x, proj_y, denominator));
}

int32_t RationalPoint::compare_x(geometry::planar::Point* p_other) {
    return java::fr_num(-p_other->compare_x(this));
}

int32_t RationalPoint::compare_y(geometry::planar::Point* p_other) {
    return java::fr_num(-p_other->compare_y(this));
}

int32_t RationalPoint::compare_x(geometry::planar::RationalPoint* p_other) {
    java::math::BigInteger tmp1 = this->x.multiply(p_other->z);
    java::math::BigInteger tmp2 = p_other->x.multiply(this->z);
    return java::fr_num(tmp1.compareTo(tmp2));
}

int32_t RationalPoint::compare_y(geometry::planar::RationalPoint* p_other) {
    java::math::BigInteger tmp1 = this->y.multiply(p_other->z);
    java::math::BigInteger tmp2 = p_other->y.multiply(this->z);
    return java::fr_num(tmp1.compareTo(tmp2));
}

int32_t RationalPoint::compare_x(geometry::planar::IntPoint* p_other) {
    java::math::BigInteger tmp1 = this->z.multiply(java::math::BigInteger::valueOf(p_other->x));
    return java::fr_num(this->x.compareTo(tmp1));
}

int32_t RationalPoint::compare_y(geometry::planar::IntPoint* p_other) {
    java::math::BigInteger tmp1 = this->z.multiply(java::math::BigInteger::valueOf(p_other->y));
    return java::fr_num(this->y.compareTo(tmp1));
}
}}
