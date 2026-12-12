#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Side : public virtual java::lang::Object {
public:
    static geometry::planar::Side* ON_THE_LEFT;
    static geometry::planar::Side* ON_THE_RIGHT;
    static geometry::planar::Side* COLLINEAR;
    virtual QString to_string();
    virtual geometry::planar::Side* negate();
    static geometry::planar::Side* of(double p_value);
    Side(QString p_name);
    QString name{};
    Side() = default;
    virtual ~Side() = default;
};
}}
