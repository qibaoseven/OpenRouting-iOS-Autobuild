#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class BigIntDirection : public geometry::planar::Direction {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777231LL;
    virtual bool is_orthogonal();
    virtual bool is_diagonal();
    virtual geometry::planar::Vector* get_vector();
    virtual geometry::planar::Direction* turn_45_degree(int32_t p_factor);
    virtual geometry::planar::Direction* opposite();
    java::math::BigInteger x{};
    java::math::BigInteger y{};
    BigIntDirection(java::math::BigInteger p_x, java::math::BigInteger p_y);
    BigIntDirection(geometry::planar::IntDirection* p_dir);
    virtual int32_t compareTo(geometry::planar::Direction* p_other_direction);
    virtual int32_t compareTo(geometry::planar::IntDirection* p_other);
    virtual int32_t compareTo(geometry::planar::BigIntDirection* p_other);
    using geometry::planar::Direction::is_diagonal;
    using geometry::planar::Direction::turn_45_degree;
    using geometry::planar::Direction::get_vector;
    using geometry::planar::Direction::compareTo;
    using geometry::planar::Direction::opposite;
    using geometry::planar::Direction::is_orthogonal;
    BigIntDirection() = default;
    virtual ~BigIntDirection() = default;
};
}}
