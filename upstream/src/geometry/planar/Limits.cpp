#include "geometry/planar/Limits.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
java::math::BigInteger Limits::CRIT_INT_BIG = java::math::BigInteger::valueOf(Limits::CRIT_INT);

double Limits::sqrt2 = java::lang::Math::sqrt(2);

Limits::Limits() {

}
}}
