#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
namespace geometry { namespace planar {
class Limits : public virtual java::lang::Object {
public:
    static constexpr int32_t CRIT_INT = 33554432;
    static constexpr double CRIT_DOUBLE = 9007199254740992.0;
    static java::math::BigInteger CRIT_INT_BIG;
    static double sqrt2;
    Limits();
    virtual ~Limits() = default;
};
}}
