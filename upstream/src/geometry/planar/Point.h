#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Point : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777148LL;
    virtual geometry::planar::Point* translate_by(geometry::planar::Vector* p_vector) = 0;
    virtual geometry::planar::Vector* difference_by(geometry::planar::Point* p_other) = 0;
    virtual geometry::planar::FloatPoint* to_float() = 0;
    virtual bool is_infinite() = 0;
    virtual geometry::planar::IntBox* surrounding_box() = 0;
    virtual geometry::planar::IntOctagon* surrounding_octagon() = 0;
    virtual bool is_contained_in(geometry::planar::IntBox* p_box) = 0;
    virtual geometry::planar::Side* side_of(geometry::planar::Line* p_line) = 0;
    virtual geometry::planar::Point* perpendicular_projection(geometry::planar::Line* p_line) = 0;
    static geometry::planar::IntPoint* ZERO;
    static geometry::planar::Point* get_instance(int32_t p_x, int32_t p_y);
    static geometry::planar::Point* get_instance(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z);
    virtual geometry::planar::Side* side_of(geometry::planar::Point* p_1, geometry::planar::Point* p_2);
    virtual geometry::planar::Direction* perpendicular_direction(geometry::planar::Line* p_line);
    virtual int32_t compare_x(geometry::planar::Point* p_other) = 0;
    virtual int32_t compare_y(geometry::planar::Point* p_other) = 0;
    virtual int32_t compare_x_y(geometry::planar::Point* p_other);
    virtual geometry::planar::Point* turn_90_degree(int32_t p_factor, geometry::planar::Point* p_pole);
    virtual geometry::planar::Point* mirror_vertical(geometry::planar::Point* p_pole);
    virtual geometry::planar::Point* mirror_horizontal(geometry::planar::Point* p_pole);
    virtual geometry::planar::Point* translate_by(geometry::planar::IntVector* p_vector) = 0;
    virtual geometry::planar::Point* translate_by(geometry::planar::RationalVector* p_vector) = 0;
    virtual geometry::planar::Vector* difference_by(geometry::planar::IntPoint* p_other) = 0;
    virtual geometry::planar::Vector* difference_by(geometry::planar::RationalPoint* p_other) = 0;
    virtual int32_t compare_x(geometry::planar::IntPoint* p_other) = 0;
    virtual int32_t compare_x(geometry::planar::RationalPoint* p_other) = 0;
    virtual int32_t compare_y(geometry::planar::IntPoint* p_other) = 0;
    virtual int32_t compare_y(geometry::planar::RationalPoint* p_other) = 0;
    Point() = default;
    virtual ~Point() = default;
};
}}
#include "geometry/planar/IntPoint.h"
