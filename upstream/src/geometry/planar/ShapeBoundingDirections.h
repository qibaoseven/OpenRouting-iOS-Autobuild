#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class ShapeBoundingDirections : public virtual java::lang::Object {
public:
    virtual int32_t count() = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::ConvexShape* p_shape) = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::IntBox* p_box) = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::IntOctagon* p_oct) = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::Simplex* p_simplex) = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::Circle* p_circle) = 0;
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::PolygonShape* p_polygon) = 0;
    virtual ~ShapeBoundingDirections() = default;
};
}}
