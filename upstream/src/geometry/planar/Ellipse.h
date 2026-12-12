#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Ellipse : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777229LL;
    Ellipse(geometry::planar::FloatPoint* p_center, double p_rotation, double p_radius_1, double p_radius_2);
    geometry::planar::FloatPoint* center = nullptr;
    double rotation = 0;
    double bigger_radius = 0;
    double smaller_radius = 0;
    Ellipse() = default;
    virtual ~Ellipse() = default;
};
}}
