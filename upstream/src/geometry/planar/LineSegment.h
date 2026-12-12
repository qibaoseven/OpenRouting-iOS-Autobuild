#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class LineSegment : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777225LL;
    LineSegment(geometry::planar::Line* p_start_line, geometry::planar::Line* p_middle_line, geometry::planar::Line* p_end_line);
    LineSegment(geometry::planar::Polyline* p_polyline, int32_t p_no);
    LineSegment(geometry::planar::PolylineShape* p_shape, int32_t p_no);
    virtual geometry::planar::Point* start_point();
    virtual geometry::planar::Point* end_point();
    virtual geometry::planar::FloatPoint* start_point_approx();
    virtual geometry::planar::FloatPoint* end_point_approx();
    virtual geometry::planar::Line* get_line();
    virtual geometry::planar::Line* get_start_closing_line();
    virtual geometry::planar::Line* get_end_closing_line();
    virtual geometry::planar::LineSegment* opposite();
    virtual geometry::planar::Polyline* to_polyline();
    virtual geometry::planar::Simplex* to_simplex();
    virtual bool contains(geometry::planar::Point* p_point);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual geometry::planar::LineSegment* change_length_approx(double p_new_length);
    virtual java::Array<geometry::planar::Line*> intersection(geometry::planar::LineSegment* p_other);
    virtual bool intersects(geometry::planar::LineSegment* p_other);
    virtual bool overlaps(geometry::planar::LineSegment* p_other);
    virtual java::Array<geometry::planar::IntPoint*> stair_approximation(double p_width, bool p_to_the_right);
    virtual java::Array<geometry::planar::IntPoint*> stair_approximation_45(double p_width, bool p_to_the_right);
    virtual java::Array<int32_t> border_intersections(geometry::planar::TileShape* p_shape);
    virtual geometry::planar::LineSegment* sort_endpoints_in_x_y();
    geometry::planar::Line* start = nullptr;
    geometry::planar::Line* middle = nullptr;
    geometry::planar::Line* end = nullptr;
    geometry::planar::Point* precalculated_start_point = nullptr;
    geometry::planar::Point* precalculated_end_point = nullptr;
    LineSegment();
    virtual ~LineSegment() = default;
};
}}
