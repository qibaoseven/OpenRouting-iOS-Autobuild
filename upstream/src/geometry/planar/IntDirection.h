#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/Direction.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class IntDirection : public geometry::planar::Direction {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777226LL;
    virtual bool is_orthogonal();
    virtual bool is_diagonal();
    virtual geometry::planar::Vector* get_vector();
    IntDirection(int32_t p_x, int32_t p_y);
    IntDirection(geometry::planar::IntVector* p_vector);
    virtual int32_t compareTo(geometry::planar::IntDirection* p_other);
    virtual geometry::planar::Direction* opposite();
    virtual geometry::planar::Direction* turn_45_degree(int32_t p_factor);
    virtual int32_t compareTo(geometry::planar::Direction* p_other_direction);
    virtual int32_t compareTo(geometry::planar::BigIntDirection* p_other);
    virtual double determinant(geometry::planar::IntDirection* p_other);
    int32_t x = 0;
    int32_t y = 0;
    using geometry::planar::Direction::is_diagonal;
    using geometry::planar::Direction::turn_45_degree;
    using geometry::planar::Direction::get_vector;
    using geometry::planar::Direction::compareTo;
    using geometry::planar::Direction::opposite;
    using geometry::planar::Direction::is_orthogonal;
    IntDirection() = default;
    virtual ~IntDirection() = default;
};
}}
