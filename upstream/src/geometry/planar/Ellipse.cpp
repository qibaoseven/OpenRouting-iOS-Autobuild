#include "geometry/planar/Ellipse.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
Ellipse::Ellipse(geometry::planar::FloatPoint* p_center, double p_rotation, double p_radius_1, double p_radius_2) {
    (java::fr_assign(this->center, p_center));
    double curr_rotation;
    if ((java::fr_cmp(p_radius_1, p_radius_2) >= 0)) {
        (java::fr_assign(this->bigger_radius, p_radius_1));
        (java::fr_assign(this->smaller_radius, p_radius_2));
        (java::fr_assign(curr_rotation, p_rotation));
    } else {
        (java::fr_assign(this->bigger_radius, p_radius_2));
        (java::fr_assign(this->smaller_radius, p_radius_1));
        (java::fr_assign(curr_rotation, (p_rotation + (0.5 * java::lang::Math::PI))));
    }
    while ((java::fr_cmp(curr_rotation, java::lang::Math::PI) >= 0)) {
            (curr_rotation -= java::lang::Math::PI);
        }
    while ((java::fr_cmp(curr_rotation, 0) < 0)) {
            (curr_rotation += java::lang::Math::PI);
        }
    (java::fr_assign(this->rotation, curr_rotation));
}
}}
