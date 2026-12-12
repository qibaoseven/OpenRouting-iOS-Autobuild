#include "geometry/planar/OrthogonalBoundingDirections.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
geometry::planar::OrthogonalBoundingDirections* OrthogonalBoundingDirections::INSTANCE = new geometry::planar::OrthogonalBoundingDirections();

OrthogonalBoundingDirections::OrthogonalBoundingDirections() {

}

int32_t OrthogonalBoundingDirections::count() {
    return java::fr_num(4);
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::ConvexShape* p_shape) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_shape->bounding_shape(java::narrow<geometry::planar::ShapeBoundingDirections*>(this)));
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::IntBox* p_box) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_box);
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::IntOctagon* p_oct) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_oct->bounding_box());
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::Simplex* p_simplex) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_simplex->bounding_box());
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::Circle* p_circle) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_circle->bounding_box());
}

geometry::planar::RegularTileShape* OrthogonalBoundingDirections::bounds(geometry::planar::PolygonShape* p_polygon) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_polygon->bounding_box());
}
}}
