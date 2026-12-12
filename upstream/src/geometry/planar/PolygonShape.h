#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/PolylineShape.h"
namespace geometry { namespace planar {
class PolygonShape : public geometry::planar::PolylineShape {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777222LL;
    PolygonShape(geometry::planar::Polygon* p_polygon);
    PolygonShape(java::Array<geometry::planar::Point*> p_corner_arr);
    virtual geometry::planar::Point* corner(int32_t p_no);
    virtual int32_t border_line_count();
    virtual bool corner_is_bounded(int32_t p_no);
    virtual bool intersects(geometry::planar::Shape* p_shape);
    virtual bool intersects(geometry::planar::Circle* p_circle);
    virtual bool intersects(geometry::planar::Simplex* p_simplex);
    virtual bool intersects(geometry::planar::IntOctagon* p_oct);
    virtual bool intersects(geometry::planar::IntBox* p_box);
    virtual java::Array<geometry::planar::Polyline*> cutout(geometry::planar::Polyline* p_polyline);
    virtual geometry::planar::Shape* enlarge(double p_offset);
    virtual double border_distance(geometry::planar::FloatPoint* p_point);
    virtual double smallest_radius();
    virtual bool contains(geometry::planar::FloatPoint* p_point);
    virtual bool contains_inside(geometry::planar::Point* p_point);
    virtual bool is_outside(geometry::planar::Point* p_point);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual bool contains_on_border(geometry::planar::Point* p_point);
    virtual double distance(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::Area* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual bool is_comvex();
    virtual geometry::planar::PolygonShape* convex_hull();
    virtual geometry::planar::TileShape* bounding_tile();
    virtual double area();
    virtual int32_t dimension();
    virtual bool is_bounded();
    virtual bool is_empty();
    virtual geometry::planar::Line* border_line(int32_t p_no);
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::Area* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::Area* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    virtual java::Array<geometry::planar::TileShape*> split_to_convex();
    virtual java::util::Collection<geometry::planar::PolygonShape*>* split_to_convex_recu();
    java::Array<geometry::planar::Point*> corners{};
    geometry::planar::IntBox* precalculated_bounding_box = nullptr;
    geometry::planar::IntOctagon* precalculated_bounding_octagon = nullptr;
    java::Array<geometry::planar::TileShape*> precalculated_convex_pieces{};
    static int32_t seed;
    static java::util::Random* random_generator;
    using geometry::planar::PolylineShape::intersects;
    using geometry::planar::Shape::intersects;
    using geometry::planar::Shape::border_distance;
    using geometry::planar::PolylineShape::mirror_horizontal;
    using geometry::planar::Shape::enlarge;
    using geometry::planar::Area::contains;
    using geometry::planar::Shape::contains_inside;
    using geometry::planar::Shape::bounding_box;
    using geometry::planar::PolylineShape::translate_by;
    using geometry::planar::PolylineShape::mirror_vertical;
    using geometry::planar::Shape::area;
    using geometry::planar::PolylineShape::corner;
    using geometry::planar::Shape::bounding_shape;
    using geometry::planar::Shape::distance;
    using geometry::planar::Area::is_empty;
    using geometry::planar::Shape::smallest_radius;
    using geometry::planar::Shape::contains_on_border;
    using geometry::planar::Area::dimension;
    using geometry::planar::PolylineShape::turn_90_degree;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Shape::is_outside;
    using geometry::planar::Shape::bounding_tile;
    using geometry::planar::PolylineShape::corner_is_bounded;
    using geometry::planar::PolylineShape::border_line;
    using geometry::planar::Area::split_to_convex;
    using geometry::planar::Area::nearest_point_approx;
    using geometry::planar::Shape::cutout;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::PolylineShape::rotate_approx;
    using geometry::planar::PolylineShape::border_line_count;
    PolygonShape();
    virtual ~PolygonShape() = default;
};
class PolygonShape_DivisionPoint : public virtual java::lang::Object {
public:
    geometry::planar::PolygonShape* this$0 = nullptr;
    PolygonShape_DivisionPoint(geometry::planar::PolygonShape* p_this$0, int32_t p_concave_corner_no);
    int32_t corner_no_after_projection = 0;
    geometry::planar::FloatPoint* projection = nullptr;
    PolygonShape_DivisionPoint() = default;
    virtual ~PolygonShape_DivisionPoint() = default;
};
}}
