#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Point.h"
namespace geometry { namespace planar {
class RationalPoint : public geometry::planar::Point {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777171LL;
    virtual geometry::planar::FloatPoint* to_float();
    virtual bool equals(java::lang::Object* p_ob);
    virtual bool is_infinite();
    virtual geometry::planar::IntBox* surrounding_box();
    virtual geometry::planar::IntOctagon* surrounding_octagon();
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual geometry::planar::Point* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::Point* translate_by(geometry::planar::IntVector* p_vector);
    virtual geometry::planar::Point* translate_by(geometry::planar::RationalVector* p_vector);
    virtual geometry::planar::Vector* difference_by(geometry::planar::Point* p_other);
    virtual geometry::planar::Vector* difference_by(geometry::planar::IntPoint* p_other);
    virtual geometry::planar::Vector* difference_by(geometry::planar::RationalPoint* p_other);
    virtual geometry::planar::Side* side_of(geometry::planar::Point* p_1, geometry::planar::Point* p_2);
    virtual geometry::planar::Side* side_of(geometry::planar::Line* p_line);
    virtual geometry::planar::Point* perpendicular_projection(geometry::planar::Line* p_line);
    virtual int32_t compare_x(geometry::planar::Point* p_other);
    virtual int32_t compare_y(geometry::planar::Point* p_other);
    virtual int32_t compare_x(geometry::planar::RationalPoint* p_other);
    virtual int32_t compare_y(geometry::planar::RationalPoint* p_other);
    virtual int32_t compare_x(geometry::planar::IntPoint* p_other);
    virtual int32_t compare_y(geometry::planar::IntPoint* p_other);
    RationalPoint(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z);
    RationalPoint(geometry::planar::IntPoint* p_point);
    java::math::BigInteger x{};
    java::math::BigInteger y{};
    java::math::BigInteger z{};
    using geometry::planar::Point::compare_x;
    using geometry::planar::Point::to_float;
    using geometry::planar::Point::difference_by;
    using geometry::planar::Point::surrounding_box;
    using geometry::planar::Point::surrounding_octagon;
    using geometry::planar::Point::is_infinite;
    using geometry::planar::Point::is_contained_in;
    using geometry::planar::Point::translate_by;
    using geometry::planar::Point::side_of;
    using geometry::planar::Point::perpendicular_projection;
    using geometry::planar::Point::compare_y;
    RationalPoint() = default;
    virtual ~RationalPoint() = default;
};
}}
