#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Area : public virtual java::lang::Object {
public:
    virtual bool is_empty() = 0;
    virtual bool is_bounded() = 0;
    virtual int32_t dimension() = 0;
    virtual bool is_contained_in(geometry::planar::IntBox* p_box) = 0;
    virtual geometry::planar::Shape* get_border() = 0;
    virtual java::Array<geometry::planar::Shape*> get_holes() = 0;
    virtual geometry::planar::IntBox* bounding_box() = 0;
    virtual geometry::planar::IntOctagon* bounding_octagon() = 0;
    virtual bool contains(geometry::planar::FloatPoint* p_point) = 0;
    virtual bool contains(geometry::planar::Point* p_point) = 0;
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_ftom_point) = 0;
    virtual geometry::planar::Area* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::Area* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) = 0;
    virtual geometry::planar::Area* translate_by(geometry::planar::Vector* p_vector) = 0;
    virtual geometry::planar::Area* mirror_horizontal(geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::Area* mirror_vertical(geometry::planar::IntPoint* p_pole) = 0;
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr() = 0;
    virtual java::Array<geometry::planar::TileShape*> split_to_convex() = 0;
    virtual ~Area() = default;
};
}}
