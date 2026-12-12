#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/Shape.h"
namespace geometry { namespace planar {
class PolylineShape : public virtual java::lang::Object, public virtual geometry::planar::Shape {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777152LL;
    virtual bool corner_is_bounded(int32_t p_no) = 0;
    virtual int32_t border_line_count() = 0;
    virtual geometry::planar::Point* corner(int32_t p_no) = 0;
    virtual geometry::planar::Area* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::Area* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) = 0;
    virtual geometry::planar::Area* mirror_horizontal(geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::Area* mirror_vertical(geometry::planar::IntPoint* p_pole) = 0;
    virtual geometry::planar::Area* translate_by(geometry::planar::Vector* p_vector) = 0;
    virtual java::Array<geometry::planar::Point*> bounded_corners();
    virtual geometry::planar::FloatPoint* corner_approx(int32_t p_no);
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr();
    virtual int32_t equals_corner(geometry::planar::Point* p_point);
    virtual double circumference();
    virtual geometry::planar::FloatPoint* centre_of_gravity();
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual int32_t index_of_left_most_corner(geometry::planar::FloatPoint* p_from_point);
    virtual int32_t index_of_right_most_corner(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::FloatLine* polar_line_segment(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::Line* border_line(int32_t p_no) = 0;
    virtual int32_t prev_no(int32_t p_no);
    virtual int32_t next_no(int32_t p_no);
    virtual geometry::planar::Shape* get_border();
    virtual java::Array<geometry::planar::Shape*> get_holes();
    virtual bool intersects(geometry::planar::Line* p_line);
    virtual geometry::planar::Point* left_most_corner(geometry::planar::Point* p_from_point);
    virtual geometry::planar::Point* right_most_corner(geometry::planar::Point* p_from_point);
    using geometry::planar::Shape::intersects;
    using geometry::planar::Area::mirror_horizontal;
    using geometry::planar::Area::translate_by;
    using geometry::planar::Area::mirror_vertical;
    using geometry::planar::Area::corner_approx_arr;
    using geometry::planar::Shape::circumference;
    using geometry::planar::Area::turn_90_degree;
    using geometry::planar::Area::get_holes;
    using geometry::planar::Area::get_border;
    using geometry::planar::Area::is_contained_in;
    using geometry::planar::Shape::centre_of_gravity;
    using geometry::planar::Area::rotate_approx;
    PolylineShape() = default;
    virtual ~PolylineShape() = default;
};
}}
