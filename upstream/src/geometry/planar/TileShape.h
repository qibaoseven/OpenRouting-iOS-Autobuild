#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/PolylineShape.h"
namespace geometry { namespace planar {
class TileShape : public geometry::planar::PolylineShape, public virtual geometry::planar::ConvexShape {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777151LL;
    static geometry::planar::TileShape* get_instance(java::Array<geometry::planar::Line*> p_line_arr);
    static geometry::planar::TileShape* get_instance(java::Array<geometry::planar::Point*> p_convex_polygon);
    static geometry::planar::TileShape* get_instance(geometry::planar::Line* p_line);
    static geometry::planar::IntOctagon* get_instance(int32_t p_lx, int32_t p_ly, int32_t p_rx, int32_t p_uy, int32_t p_ulx, int32_t p_lrx, int32_t p_llx, int32_t p_urx);
    static geometry::planar::IntOctagon* get_instance(int32_t p_lower_left_x, int32_t p_lower_left_y, int32_t p_upper_right_x, int32_t p_upper_right_y);
    static geometry::planar::IntBox* get_instance(geometry::planar::Point* p_point);
    virtual geometry::planar::TileShape* intersection_with_simplify(geometry::planar::TileShape* p_other);
    virtual geometry::planar::TileShape* simplify() = 0;
    virtual bool is_IntBox() = 0;
    virtual bool is_IntOctagon() = 0;
    virtual geometry::planar::TileShape* intersection(geometry::planar::TileShape* p_other) = 0;
    virtual geometry::planar::Line* border_line(int32_t p_no) = 0;
    virtual int32_t border_line_index(geometry::planar::Line* p_line) = 0;
    virtual geometry::planar::Simplex* to_Simplex() = 0;
    virtual double area();
    virtual bool is_outside(geometry::planar::Point* p_point);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual bool contains_inside(geometry::planar::Point* p_point);
    virtual bool contains(geometry::planar::FloatPoint* p_point);
    virtual bool contains(geometry::planar::FloatPoint* p_point, double p_tolerance);
    virtual geometry::planar::Side* side_of_border(geometry::planar::FloatPoint* p_point, double p_tolerance);
    virtual int32_t contains_on_border_line_no(geometry::planar::Point* p_point);
    virtual bool contains_on_border(geometry::planar::Point* p_point);
    virtual bool contains_approx(geometry::planar::TileShape* p_other);
    virtual bool contains(geometry::planar::TileShape* p_other);
    virtual double distance(geometry::planar::FloatPoint* p_point);
    virtual double border_distance(geometry::planar::FloatPoint* p_point);
    virtual double smallest_radius();
    virtual geometry::planar::Point* nearest_point(geometry::planar::Point* p_from_point);
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::Point* nearest_border_point(geometry::planar::Point* p_from_point);
    virtual geometry::planar::FloatPoint* nearest_border_point_approx(geometry::planar::FloatPoint* p_from_point);
    virtual java::Array<geometry::planar::FloatPoint*> nearest_border_points_approx(geometry::planar::FloatPoint* p_from_point, int32_t p_count);
    virtual int32_t index_of_nearest_corner(geometry::planar::Point* p_from_point);
    virtual geometry::planar::FloatLine* diagonal_corner_segment();
    virtual java::Array<geometry::planar::FloatPoint*> nearest_relative_outside_locations(geometry::planar::TileShape* p_shape, int32_t p_count);
    virtual geometry::planar::ConvexShape* shrink(double p_offset);
    virtual double length();
    virtual java::Array<int32_t> touching_sides(geometry::planar::TileShape* p_other);
    virtual double distance_to_the_left(geometry::planar::Line* p_line);
    virtual geometry::planar::Side* side_of(geometry::planar::Line* p_line);
    virtual geometry::planar::PolylineShape* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::PolylineShape* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::PolylineShape* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::PolylineShape* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    virtual int32_t intersecting_border_line_no(geometry::planar::Point* p_from_point, geometry::planar::Direction* p_direction);
    virtual java::Array<geometry::planar::TileShape*> cutout(geometry::planar::TileShape* p_shape) = 0;
    virtual java::Array<java::Array<int32_t>> entrance_points(geometry::planar::Polyline* p_polyline);
    virtual java::Array<geometry::planar::Polyline*> cutout(geometry::planar::Polyline* p_polyline);
    virtual java::Array<geometry::planar::TileShape*> split_to_convex();
    virtual java::Array<geometry::planar::TileShape*> divide_into_sections(double p_max_section_width);
    virtual bool is_intersected_interiour_by(geometry::planar::LineSegment* p_line_segment);
    virtual geometry::planar::TileShape* intersection(geometry::planar::Simplex* p_other) = 0;
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntOctagon* p_other) = 0;
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntBox* p_other) = 0;
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntBox* p_shape) = 0;
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntOctagon* p_shape) = 0;
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::Simplex* p_shape) = 0;
    using geometry::planar::Shape::border_distance;
    using geometry::planar::Area::mirror_horizontal;
    using geometry::planar::Area::contains;
    using geometry::planar::Shape::contains_inside;
    using geometry::planar::Area::mirror_vertical;
    using geometry::planar::ConvexShape::shrink;
    using geometry::planar::Shape::area;
    using geometry::planar::Shape::distance;
    using geometry::planar::Shape::contains_on_border;
    using geometry::planar::Shape::smallest_radius;
    using geometry::planar::Area::turn_90_degree;
    using geometry::planar::Shape::is_outside;
    using geometry::planar::PolylineShape::border_line;
    using geometry::planar::Area::split_to_convex;
    using geometry::planar::Area::rotate_approx;
    using geometry::planar::Area::nearest_point_approx;
    using geometry::planar::Shape::cutout;
    TileShape() = default;
    virtual ~TileShape() = default;
};
}}
