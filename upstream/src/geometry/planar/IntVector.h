#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Vector.h"
namespace geometry { namespace planar {
class IntVector : public geometry::planar::Vector {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777169LL;
    IntVector(int32_t p_x, int32_t p_y);
    virtual bool equals(java::lang::Object* p_ob);
    virtual bool is_zero();
    virtual geometry::planar::Vector* negate();
    virtual bool is_orthogonal();
    virtual bool is_diagonal();
    virtual int64_t determinant(geometry::planar::IntVector* p_other);
    virtual geometry::planar::Vector* turn_90_degree(int32_t p_factor);
    virtual geometry::planar::Vector* mirror_at_y_axis();
    virtual geometry::planar::Vector* mirror_at_x_axis();
    virtual geometry::planar::Vector* add(geometry::planar::Vector* p_other);
    virtual geometry::planar::Vector* add(geometry::planar::IntVector* p_other);
    virtual geometry::planar::Vector* add(geometry::planar::RationalVector* p_other);
    virtual geometry::planar::Point* add_to(geometry::planar::IntPoint* p_point);
    virtual geometry::planar::Point* add_to(geometry::planar::RationalPoint* p_point);
    virtual geometry::planar::Side* side_of(geometry::planar::Vector* p_other);
    virtual geometry::planar::Side* side_of(geometry::planar::IntVector* p_other);
    virtual geometry::planar::Side* side_of(geometry::planar::RationalVector* p_other);
    virtual datastructures::Signum* projection(geometry::planar::Vector* p_other);
    virtual double scalar_product(geometry::planar::Vector* p_other);
    virtual geometry::planar::FloatPoint* to_float();
    virtual geometry::planar::Vector* change_length_approx(double p_length);
    virtual geometry::planar::Direction* to_normalized_direction();
    virtual datastructures::Signum* projection(geometry::planar::IntVector* p_other);
    virtual double scalar_product(geometry::planar::IntVector* p_other);
    virtual double scalar_product(geometry::planar::RationalVector* p_other);
    virtual datastructures::Signum* projection(geometry::planar::RationalVector* p_other);
    int32_t x = 0;
    int32_t y = 0;
    using geometry::planar::Vector::mirror_at_y_axis;
    using geometry::planar::Vector::is_zero;
    using geometry::planar::Vector::mirror_at_x_axis;
    using geometry::planar::Vector::projection;
    using geometry::planar::Vector::to_float;
    using geometry::planar::Vector::change_length_approx;
    using geometry::planar::Vector::to_normalized_direction;
    using geometry::planar::Vector::negate;
    using geometry::planar::Vector::is_diagonal;
    using geometry::planar::Vector::add_to;
    using geometry::planar::Vector::side_of;
    using geometry::planar::Vector::add;
    using geometry::planar::Vector::scalar_product;
    using geometry::planar::Vector::is_orthogonal;
    using geometry::planar::Vector::turn_90_degree;
    IntVector() = default;
    virtual ~IntVector() = default;
};
}}
