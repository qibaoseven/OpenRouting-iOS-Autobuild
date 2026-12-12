#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Shape.h"
namespace geometry { namespace planar {
class ConvexShape : public virtual java::lang::Object, public virtual geometry::planar::Shape {
public:
    virtual geometry::planar::ConvexShape* offset(double p_distance) = 0;
    virtual geometry::planar::ConvexShape* shrink(double p_offset) = 0;
    virtual double max_width() = 0;
    virtual double min_width() = 0;
    virtual ~ConvexShape() = default;
};
}}
