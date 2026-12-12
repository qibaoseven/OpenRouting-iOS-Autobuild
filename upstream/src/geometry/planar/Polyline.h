#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class Polyline : public virtual java::lang::Object, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777221LL;
    Polyline(geometry::planar::Polygon* p_polygon);
    Polyline(java::Array<geometry::planar::Point*> p_points);
    Polyline(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner);
    Polyline(java::Array<geometry::planar::Line*> p_line_arr);
    virtual int32_t corner_count();
    virtual bool is_empty();
    virtual bool is_point();
    virtual bool is_orthogonal();
    virtual bool is_multiple_of_45_degree();
    virtual geometry::planar::Point* first_corner();
    virtual geometry::planar::Point* last_corner();
    virtual java::Array<geometry::planar::Point*> corner_arr();
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr();
    virtual geometry::planar::FloatPoint* corner_approx(int32_t p_no);
    virtual geometry::planar::Point* corner(int32_t p_no);
    virtual geometry::planar::Polyline* reverse();
    virtual double length_approx(int32_t p_from_corner, int32_t p_to_corner);
    virtual double length_approx();
    virtual java::Array<geometry::planar::TileShape*> offset_shapes(int32_t p_half_width);
    virtual java::Array<geometry::planar::TileShape*> offset_shapes(int32_t p_half_width, int32_t p_from_no, int32_t p_to_no);
    virtual geometry::planar::TileShape* offset_shape(int32_t p_half_width, int32_t p_no);
    virtual geometry::planar::IntBox* offset_box(int32_t p_half_width, int32_t p_no);
    virtual geometry::planar::Polyline* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::Polyline* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Polyline* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::Polyline* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Polyline* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::IntBox* bounding_box(int32_t p_from_corner_no, int32_t p_to_corner_no);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon(int32_t p_from_corner_no, int32_t p_to_corner_no);
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_from_point);
    virtual double distance(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::Polyline* combine(geometry::planar::Polyline* p_other);
    virtual java::Array<geometry::planar::Polyline*> split(int32_t p_line_no, geometry::planar::Line* p_end_line);
    virtual geometry::planar::Polyline* skip_lines(int32_t p_from_no, int32_t p_to_no);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual geometry::planar::LineSegment* projection_line(geometry::planar::Point* p_from_point);
    virtual geometry::planar::Polyline* shorten(int32_t p_new_line_count, double p_last_segment_length);
    static java::Array<geometry::planar::Line*> remove_consecutive_parallel_lines(java::Array<geometry::planar::Line*> p_line_arr);
    static java::Array<geometry::planar::Line*> remove_overlaps(java::Array<geometry::planar::Line*> p_line_arr);
    java::Array<geometry::planar::Line*> arr{};
    java::Array<geometry::planar::FloatPoint*> precalculated_float_corners{};
    java::Array<geometry::planar::Point*> precalculated_corners{};
    geometry::planar::IntBox* precalculated_bounding_box = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    static constexpr bool USE_BOUNDING_OCTAGON_FOR_OFFSET_SHAPES = true;
    Polyline();
    virtual ~Polyline();
};
}}
