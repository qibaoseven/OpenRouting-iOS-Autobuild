#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/ShapeBoundingDirections.h"
namespace geometry { namespace planar {
class FortyfiveDegreeBoundingDirections : public virtual java::lang::Object, public virtual geometry::planar::ShapeBoundingDirections {
public:
    static geometry::planar::FortyfiveDegreeBoundingDirections* INSTANCE;
    virtual int32_t count();
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::ConvexShape* p_shape);
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::IntBox* p_box);
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::IntOctagon* p_oct);
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::Simplex* p_simplex);
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::Circle* p_circle);
    virtual geometry::planar::RegularTileShape* bounds(geometry::planar::PolygonShape* p_polygon);
    FortyfiveDegreeBoundingDirections();
    using geometry::planar::ShapeBoundingDirections::bounds;
    using geometry::planar::ShapeBoundingDirections::count;
    virtual ~FortyfiveDegreeBoundingDirections() = default;
};
}}
