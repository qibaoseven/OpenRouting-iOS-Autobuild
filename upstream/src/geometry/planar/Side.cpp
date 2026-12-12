#include "geometry/planar/Side.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
geometry::planar::Side* Side::ON_THE_LEFT = new geometry::planar::Side(QString::fromUtf8("\x6f\x6e\x5f\x74\x68\x65\x5f\x6c\x65\x66\x74", 11));

geometry::planar::Side* Side::ON_THE_RIGHT = new geometry::planar::Side(QString::fromUtf8("\x6f\x6e\x5f\x74\x68\x65\x5f\x72\x69\x67\x68\x74", 12));

geometry::planar::Side* Side::COLLINEAR = new geometry::planar::Side(QString::fromUtf8("\x63\x6f\x6c\x6c\x69\x6e\x65\x61\x72", 9));

Side::Side(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

QString Side::to_string() {
    return this->name;
}

geometry::planar::Side* Side::negate() {
    geometry::planar::Side* result = nullptr;
    if (java::fr_eq(this, this->ON_THE_LEFT)) {
        (java::fr_assign(result, this->ON_THE_RIGHT));
    } else     if (java::fr_eq(this, this->ON_THE_RIGHT)) {
        (java::fr_assign(result, this->ON_THE_LEFT));
    } else {
        (java::fr_assign(result, this));
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::Side* Side::of(double p_value) {
    geometry::planar::Side* result = nullptr;
    if ((java::fr_cmp(p_value, 0) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(p_value, 0) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
    return java::narrow<geometry::planar::Side*>(result);
}
}}
