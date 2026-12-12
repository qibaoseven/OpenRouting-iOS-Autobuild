#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Point.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class IntPoint : public geometry::planar::Point, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777149LL;
    IntPoint(int32_t p_x, int32_t p_y);
    virtual bool equals(java::lang::Object* p_ob);
    virtual bool is_infinite();
    virtual geometry::planar::IntBox* surrounding_box();
    virtual geometry::planar::IntOctagon* surrounding_octagon();
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual geometry::planar::Point* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::Point* translate_by(geometry::planar::IntVector* p_vector);
    virtual geometry::planar::Point* translate_by(geometry::planar::RationalVector* p_vector);
    virtual geometry::planar::Vector* difference_by(geometry::planar::Point* p_other);
    virtual geometry::planar::Vector* difference_by(geometry::planar::RationalPoint* p_other);
    virtual geometry::planar::Vector* difference_by(geometry::planar::IntPoint* p_other);
    virtual geometry::planar::Side* side_of(geometry::planar::Line* p_line);
    virtual geometry::planar::FloatPoint* to_float();
    virtual int64_t determinant(geometry::planar::IntPoint* p_other);
    virtual geometry::planar::Point* perpendicular_projection(geometry::planar::Line* p_line);
    virtual double signed_area(geometry::planar::IntPoint* p_1, geometry::planar::IntPoint* p_2);
    virtual double distance_square(geometry::planar::IntPoint* p_to_point);
    virtual double distance(geometry::planar::IntPoint* p_to_point);
    virtual geometry::planar::IntPoint* orthogonal_projection(geometry::planar::IntPoint* p_other);
    virtual geometry::planar::IntPoint* fortyfive_degree_projection(geometry::planar::IntPoint* p_other);
    virtual geometry::planar::IntPoint* fortyfive_degree_corner(geometry::planar::IntPoint* p_to_point, bool p_left_turn);
    virtual geometry::planar::IntPoint* ninety_degree_corner(geometry::planar::IntPoint* p_to_point, bool p_left_turn);
    virtual int32_t compare_x(geometry::planar::Point* p_other);
    virtual int32_t compare_y(geometry::planar::Point* p_other);
    virtual int32_t compare_x(geometry::planar::IntPoint* p_other);
    virtual int32_t compare_y(geometry::planar::IntPoint* p_other);
    virtual int32_t compare_x(geometry::planar::RationalPoint* p_other);
    virtual int32_t compare_y(geometry::planar::RationalPoint* p_other);
    int32_t x = 0;
    int32_t y = 0;
    using geometry::planar::Point::surrounding_box;
    using geometry::planar::Point::surrounding_octagon;
    using geometry::planar::Point::translate_by;
    using geometry::planar::Point::side_of;
    using geometry::planar::Point::compare_y;
    using geometry::planar::Point::to_float;
    using geometry::planar::Point::compare_x;
    using geometry::planar::Point::is_contained_in;
    using geometry::planar::Point::perpendicular_projection;
    using geometry::planar::Point::difference_by;
    using geometry::planar::Point::is_infinite;
    IntPoint() = default;
    virtual ~IntPoint() = default;
    const char* type_name() const override { return "IntPoint"; }
};
}}
