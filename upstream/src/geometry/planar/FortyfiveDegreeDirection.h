#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class FortyfiveDegreeDirection : public java::lang::Enum {
public:
    static geometry::planar::FortyfiveDegreeDirection* RIGHT;
    static geometry::planar::FortyfiveDegreeDirection* RIGHT45;
    static geometry::planar::FortyfiveDegreeDirection* UP;
    static geometry::planar::FortyfiveDegreeDirection* UP45;
    static geometry::planar::FortyfiveDegreeDirection* LEFT;
    static geometry::planar::FortyfiveDegreeDirection* LEFT45;
    static geometry::planar::FortyfiveDegreeDirection* DOWN;
    static geometry::planar::FortyfiveDegreeDirection* DOWN45;
    static java::Array<geometry::planar::FortyfiveDegreeDirection*> values();
    FortyfiveDegreeDirection(QString p_name, int32_t p_ord = 0);
    virtual geometry::planar::IntDirection* get_direction();
    virtual ~FortyfiveDegreeDirection() = default;
};
}}
