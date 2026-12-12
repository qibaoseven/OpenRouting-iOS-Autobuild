#include "geometry/planar/FortyfiveDegreeBoundingDirections.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
geometry::planar::FortyfiveDegreeBoundingDirections* FortyfiveDegreeBoundingDirections::INSTANCE = new geometry::planar::FortyfiveDegreeBoundingDirections();

FortyfiveDegreeBoundingDirections::FortyfiveDegreeBoundingDirections() {

}

int32_t FortyfiveDegreeBoundingDirections::count() {
    return java::fr_num(8);
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::ConvexShape* p_shape) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_shape->bounding_shape(java::narrow<geometry::planar::ShapeBoundingDirections*>(this)));
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::IntBox* p_box) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_box->to_IntOctagon());
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::IntOctagon* p_oct) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_oct);
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::Simplex* p_simplex) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_simplex->bounding_octagon());
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::Circle* p_circle) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_circle->bounding_octagon());
}

geometry::planar::RegularTileShape* FortyfiveDegreeBoundingDirections::bounds(geometry::planar::PolygonShape* p_polygon) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_polygon->bounding_octagon());
}
}}
