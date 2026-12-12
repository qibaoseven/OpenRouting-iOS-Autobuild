#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/Area.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Shape : public virtual java::lang::Object, public virtual geometry::planar::Area {
public:
    virtual double circumference() = 0;
    virtual double area() = 0;
    virtual geometry::planar::FloatPoint* centre_of_gravity() = 0;
    virtual bool is_outside(geometry::planar::Point* p_point) = 0;
    virtual bool contains_inside(geometry::planar::Point* p_point) = 0;
    virtual bool contains_on_border(geometry::planar::Point* p_point) = 0;
    virtual double distance(geometry::planar::FloatPoint* p_point) = 0;
    virtual geometry::planar::TileShape* bounding_tile() = 0;
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) = 0;
    virtual double border_distance(geometry::planar::FloatPoint* p_point) = 0;
    virtual double smallest_radius() = 0;
    virtual geometry::planar::Shape* enlarge(double p_offset) = 0;
    virtual bool intersects(geometry::planar::Shape* p_other) = 0;
    virtual java::Array<geometry::planar::Polyline*> cutout(geometry::planar::Polyline* p_polyline) = 0;
    virtual bool intersects(geometry::planar::IntBox* p_other) = 0;
    virtual bool intersects(geometry::planar::IntOctagon* p_other) = 0;
    virtual bool intersects(geometry::planar::Simplex* p_other) = 0;
    virtual bool intersects(geometry::planar::Circle* p_other) = 0;
    virtual ~Shape() = default;
};
}}
