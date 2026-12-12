#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class Vector : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777167LL;
    virtual bool is_zero() = 0;
    virtual geometry::planar::Vector* negate() = 0;
    virtual geometry::planar::Vector* add(geometry::planar::Vector* p_other) = 0;
    virtual geometry::planar::Side* side_of(geometry::planar::Vector* p_other) = 0;
    virtual bool is_orthogonal() = 0;
    virtual bool is_diagonal() = 0;
    virtual bool is_multiple_of_45_degree();
    virtual datastructures::Signum* projection(geometry::planar::Vector* p_other) = 0;
    virtual double scalar_product(geometry::planar::Vector* p_other) = 0;
    virtual geometry::planar::FloatPoint* to_float() = 0;
    virtual geometry::planar::Vector* turn_90_degree(int32_t p_factor) = 0;
    virtual geometry::planar::Vector* mirror_at_x_axis() = 0;
    virtual geometry::planar::Vector* mirror_at_y_axis() = 0;
    static geometry::planar::IntVector* ZERO;
    static geometry::planar::Vector* get_instance(int32_t p_x, int32_t p_y);
    static geometry::planar::Vector* get_instance(java::math::BigInteger p_x, java::math::BigInteger p_y, java::math::BigInteger p_z);
    virtual double length_approx();
    virtual double cos_angle(geometry::planar::Vector* p_other);
    virtual double angle_approx(geometry::planar::Vector* p_other);
    virtual double angle_approx();
    virtual geometry::planar::Vector* change_length_approx(double p_lenght) = 0;
    virtual geometry::planar::Direction* to_normalized_direction() = 0;
    virtual geometry::planar::Vector* add(geometry::planar::IntVector* p_other) = 0;
    virtual geometry::planar::Vector* add(geometry::planar::RationalVector* p_other) = 0;
    virtual geometry::planar::Point* add_to(geometry::planar::IntPoint* p_point) = 0;
    virtual geometry::planar::Point* add_to(geometry::planar::RationalPoint* p_point) = 0;
    virtual geometry::planar::Side* side_of(geometry::planar::IntVector* p_other) = 0;
    virtual geometry::planar::Side* side_of(geometry::planar::RationalVector* p_other) = 0;
    virtual datastructures::Signum* projection(geometry::planar::IntVector* p_other) = 0;
    virtual datastructures::Signum* projection(geometry::planar::RationalVector* p_other) = 0;
    virtual double scalar_product(geometry::planar::IntVector* p_other) = 0;
    virtual double scalar_product(geometry::planar::RationalVector* p_other) = 0;
    Vector() = default;
    virtual ~Vector() = default;
};
}}
#include "geometry/planar/IntVector.h"
