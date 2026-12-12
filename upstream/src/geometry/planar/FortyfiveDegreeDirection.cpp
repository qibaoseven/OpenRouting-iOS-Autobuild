#include "geometry/planar/FortyfiveDegreeDirection.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
FortyfiveDegreeDirection::FortyfiveDegreeDirection(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::RIGHT = new FortyfiveDegreeDirection(QString::fromUtf8("RIGHT"), 0);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::RIGHT45 = new FortyfiveDegreeDirection(QString::fromUtf8("RIGHT45"), 1);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::UP = new FortyfiveDegreeDirection(QString::fromUtf8("UP"), 2);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::UP45 = new FortyfiveDegreeDirection(QString::fromUtf8("UP45"), 3);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::LEFT = new FortyfiveDegreeDirection(QString::fromUtf8("LEFT"), 4);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::LEFT45 = new FortyfiveDegreeDirection(QString::fromUtf8("LEFT45"), 5);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::DOWN = new FortyfiveDegreeDirection(QString::fromUtf8("DOWN"), 6);

geometry::planar::FortyfiveDegreeDirection* FortyfiveDegreeDirection::DOWN45 = new FortyfiveDegreeDirection(QString::fromUtf8("DOWN45"), 7);

geometry::planar::IntDirection* FortyfiveDegreeDirection::get_direction() {
    if (false) { ; }
    else if (((this) == (FortyfiveDegreeDirection::RIGHT))) {
    return geometry::planar::Direction::RIGHT;
    }
    else if (((this) == (FortyfiveDegreeDirection::RIGHT45))) {
    return geometry::planar::Direction::RIGHT45;
    }
    else if (((this) == (FortyfiveDegreeDirection::UP))) {
    return geometry::planar::Direction::UP;
    }
    else if (((this) == (FortyfiveDegreeDirection::UP45))) {
    return geometry::planar::Direction::UP45;
    }
    else if (((this) == (FortyfiveDegreeDirection::LEFT))) {
    return geometry::planar::Direction::LEFT;
    }
    else if (((this) == (FortyfiveDegreeDirection::LEFT45))) {
    return geometry::planar::Direction::LEFT45;
    }
    else if (((this) == (FortyfiveDegreeDirection::DOWN))) {
    return geometry::planar::Direction::DOWN;
    }
    else if (((this) == (FortyfiveDegreeDirection::DOWN45))) {
    return geometry::planar::Direction::DOWN45;
    }
    return nullptr;
}

java::Array<geometry::planar::FortyfiveDegreeDirection*> FortyfiveDegreeDirection::values() {
    java::Array<geometry::planar::FortyfiveDegreeDirection*> a(8);
    a[0] = RIGHT;
    a[1] = RIGHT45;
    a[2] = UP;
    a[3] = UP45;
    a[4] = LEFT;
    a[5] = LEFT45;
    a[6] = DOWN;
    a[7] = DOWN45;
    return a;
}
}}
