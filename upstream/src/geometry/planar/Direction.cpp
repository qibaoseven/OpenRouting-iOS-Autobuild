#include <memory>
#include "geometry/planar/Direction.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"

namespace geometry { namespace planar {
geometry::planar::IntDirection* Direction::NULL_ = new geometry::planar::IntDirection(0, 0);

geometry::planar::IntDirection* Direction::RIGHT = new geometry::planar::IntDirection(1, 0);

geometry::planar::IntDirection* Direction::RIGHT45 = new geometry::planar::IntDirection(1, 1);

geometry::planar::IntDirection* Direction::UP = new geometry::planar::IntDirection(0, 1);

geometry::planar::IntDirection* Direction::UP45 = new geometry::planar::IntDirection(-1, 1);

geometry::planar::IntDirection* Direction::LEFT = new geometry::planar::IntDirection(-1, 0);

geometry::planar::IntDirection* Direction::LEFT45 = new geometry::planar::IntDirection(-1, -1);

geometry::planar::IntDirection* Direction::DOWN = new geometry::planar::IntDirection(0, -1);

geometry::planar::IntDirection* Direction::DOWN45 = new geometry::planar::IntDirection(1, -1);

geometry::planar::Direction* Direction::get_instance(geometry::planar::Vector* p_vector) {
    return java::narrow<geometry::planar::Direction*>(p_vector->to_normalized_direction());
}

geometry::planar::Direction* Direction::get_instance(geometry::planar::Point* p_from, geometry::planar::Point* p_to) {
    if (p_from->equals(p_to)) {
        return nullptr;
    }
    geometry::planar::Vector* diff = p_to->difference_by(p_from);
    geometry::planar::Direction* result = Direction::get_instance(diff);
    if (diff != geometry::planar::Vector::ZERO)
        delete diff;
    return result;
}

geometry::planar::Direction* Direction::get_instance_approx(double p_angle) {
    double scale_factor = java::fr_num(10000);
    int32_t x = java::fr_num(static_cast<int32_t>(java::lang::Math::round((java::lang::Math::cos(p_angle) * scale_factor))));
    int32_t y = java::fr_num(static_cast<int32_t>(java::lang::Math::round((java::lang::Math::sin(p_angle) * scale_factor))));
    return java::narrow<geometry::planar::Direction*>(Direction::get_instance(java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(x, y))));
}

bool Direction::is_multiple_of_45_degree() {
    return java::fr_num((this->is_orthogonal() || this->is_diagonal()));
}

bool Direction::equals(geometry::planar::Direction* p_other) {
    if (java::fr_eq(this, p_other)) {
        return java::fr_num(true);
    }
    if (java::fr_eq(p_other, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->side_of(java::narrow<geometry::planar::Direction*>(p_other)), geometry::planar::Side::COLLINEAR))) {
        return java::fr_num(false);
    }
    std::unique_ptr<geometry::planar::Vector> this_vector(this->get_vector());
    std::unique_ptr<geometry::planar::Vector> other_vector(p_other->get_vector());
    return java::fr_num(java::fr_eq(this_vector->projection(other_vector.get()), datastructures::Signum::POSITIVE));
}

geometry::planar::Side* Direction::side_of(geometry::planar::Direction* p_other) {
    geometry::planar::Vector* v1 = this->get_vector();
    geometry::planar::Vector* v2 = p_other->get_vector();
    geometry::planar::Side* result = v1->side_of(v2);
    delete v1;
    delete v2;
    return result;
}

datastructures::Signum* Direction::projection(geometry::planar::Direction* p_other) {
    geometry::planar::Vector* v1 = this->get_vector();
    geometry::planar::Vector* v2 = p_other->get_vector();
    datastructures::Signum* result = v1->projection(v2);
    delete v1;
    delete v2;
    return result;
}

geometry::planar::Direction* Direction::middle_approx(geometry::planar::Direction* p_other) {
    geometry::planar::FloatPoint* v1 = java::narrow<geometry::planar::FloatPoint*>(this->get_vector()->to_float());
    geometry::planar::FloatPoint* v2 = java::narrow<geometry::planar::FloatPoint*>(p_other->get_vector()->to_float());
    double length1 = java::fr_num(v1->size());
    double length2 = java::fr_num(v2->size());
    double x = java::fr_num(((v1->x / length1) + (v2->x / length2)));
    double y = java::fr_num(((v1->y / length1) + (v2->y / length2)));
    double scale_factor = java::fr_num(1000);
    geometry::planar::Vector* vm = java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(static_cast<int32_t>(java::lang::Math::round((x * scale_factor))), static_cast<int32_t>(java::lang::Math::round((y * scale_factor)))));
    return java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Vector*>(vm)));
}

int32_t Direction::compare_from(geometry::planar::Direction* p_1, geometry::planar::Direction* p_2) {
    int32_t result;
    if ((java::fr_cmp(p_1->compareTo(this), 0) >= 0)) {
        if ((java::fr_cmp(p_2->compareTo(this), 0) >= 0)) {
            (java::fr_assign(result, p_1->compareTo(p_2)));
        } else {
            (java::fr_assign(result, -1));
        }
    } else {
        if ((java::fr_cmp(p_2->compareTo(this), 0) >= 0)) {
            (java::fr_assign(result, 1));
        } else {
            (java::fr_assign(result, p_1->compareTo(p_2)));
        }
    }
    return java::fr_num(result);
}

double Direction::angle_approx() {
    return java::fr_num(this->get_vector()->angle_approx());
}
}}
