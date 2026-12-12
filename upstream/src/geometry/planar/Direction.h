#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Direction : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777150LL;
    static geometry::planar::IntDirection* NULL_;
    static geometry::planar::IntDirection* RIGHT;
    static geometry::planar::IntDirection* RIGHT45;
    static geometry::planar::IntDirection* UP;
    static geometry::planar::IntDirection* UP45;
    static geometry::planar::IntDirection* LEFT;
    static geometry::planar::IntDirection* LEFT45;
    static geometry::planar::IntDirection* DOWN;
    static geometry::planar::IntDirection* DOWN45;
    static geometry::planar::Direction* get_instance(geometry::planar::Vector* p_vector);
    static geometry::planar::Direction* get_instance(geometry::planar::Point* p_from, geometry::planar::Point* p_to);
    static geometry::planar::Direction* get_instance_approx(double p_angle);
    virtual geometry::planar::Vector* get_vector() = 0;
    virtual bool is_orthogonal() = 0;
    virtual bool is_diagonal() = 0;
    virtual bool is_multiple_of_45_degree();
    virtual geometry::planar::Direction* turn_45_degree(int32_t p_factor) = 0;
    virtual geometry::planar::Direction* opposite() = 0;
    virtual bool equals(geometry::planar::Direction* p_other);
    virtual geometry::planar::Side* side_of(geometry::planar::Direction* p_other);
    virtual datastructures::Signum* projection(geometry::planar::Direction* p_other);
    virtual geometry::planar::Direction* middle_approx(geometry::planar::Direction* p_other);
    virtual int32_t compare_from(geometry::planar::Direction* p_1, geometry::planar::Direction* p_2);
    virtual double angle_approx();
    virtual int32_t compareTo(geometry::planar::IntDirection* p_other) = 0;
    virtual int32_t compareTo(geometry::planar::BigIntDirection* p_other) = 0;
    virtual int32_t compareTo(geometry::planar::Direction* p_other) = 0;
    Direction() = default;
    virtual ~Direction() = default;
};
}}
#include "geometry/planar/IntDirection.h"
