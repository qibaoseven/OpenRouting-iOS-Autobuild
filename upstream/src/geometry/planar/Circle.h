#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class Circle : public virtual java::lang::Object, public virtual geometry::planar::ConvexShape, public debugMemoryLeak {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777230LL;
    Circle(geometry::planar::IntPoint* p_center, int32_t p_radius);
    virtual bool is_empty();
    virtual bool is_bounded();
    virtual int32_t dimension();
    virtual double circumference();
    virtual double area();
    virtual geometry::planar::FloatPoint* centre_of_gravity();
    virtual bool is_outside(geometry::planar::Point* p_point);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual bool contains_inside(geometry::planar::Point* p_point);
    virtual bool contains_on_border(geometry::planar::Point* p_point);
    virtual bool contains(geometry::planar::FloatPoint* p_point);
    virtual double distance(geometry::planar::FloatPoint* p_point);
    virtual double smallest_radius();
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual geometry::planar::TileShape* bounding_tile();
    virtual geometry::planar::TileShape* bounding_tile(int32_t p_max_segment_length);
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual geometry::planar::Area* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::Area* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    virtual double max_width();
    virtual double min_width();
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs);
    virtual geometry::planar::ConvexShape* offset(double p_offset);
    virtual geometry::planar::ConvexShape* shrink(double p_offset);
    virtual geometry::planar::Area* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_point);
    virtual double border_distance(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::Shape* enlarge(double p_offset);
    virtual bool intersects(geometry::planar::Shape* p_other);
    virtual java::Array<geometry::planar::Polyline*> cutout(geometry::planar::Polyline* p_polyline);
    virtual bool intersects(geometry::planar::Circle* p_other);
    virtual bool intersects(geometry::planar::IntBox* p_box);
    virtual bool intersects(geometry::planar::IntOctagon* p_oct);
    virtual bool intersects(geometry::planar::Simplex* p_simplex);
    virtual java::Array<geometry::planar::TileShape*> split_to_convex();
    virtual geometry::planar::Shape* get_border();
    virtual java::Array<geometry::planar::Shape*> get_holes();
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr();
    virtual QString toString();
    virtual QString to_string(java::util::Locale p_locale);
    geometry::planar::IntPoint* center = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    int32_t radius = 0;
    using geometry::planar::Shape::intersects;
    using geometry::planar::ConvexShape::max_width;
    using geometry::planar::Area::mirror_horizontal;
    using geometry::planar::Shape::border_distance;
    using geometry::planar::Shape::enlarge;
    using geometry::planar::Area::contains;
    using geometry::planar::Shape::contains_inside;
    using geometry::planar::Shape::bounding_box;
    using geometry::planar::Area::translate_by;
    using geometry::planar::Area::mirror_vertical;
    using geometry::planar::ConvexShape::shrink;
    using geometry::planar::Shape::area;
    using geometry::planar::Area::corner_approx_arr;
    using geometry::planar::Shape::circumference;
    using geometry::planar::Shape::bounding_shape;
    using geometry::planar::Shape::distance;
    using geometry::planar::Area::is_empty;
    using geometry::planar::Shape::smallest_radius;
    using geometry::planar::Shape::contains_on_border;
    using geometry::planar::ConvexShape::offset;
    using geometry::planar::Area::dimension;
    using geometry::planar::Area::turn_90_degree;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Shape::is_outside;
    using geometry::planar::Shape::bounding_tile;
    using geometry::planar::Area::get_border;
    using geometry::planar::Area::get_holes;
    using geometry::planar::Area::is_contained_in;
    using geometry::planar::Area::split_to_convex;
    using geometry::planar::ConvexShape::min_width;
    using geometry::planar::Shape::centre_of_gravity;
    using geometry::planar::Area::nearest_point_approx;
    using geometry::planar::Shape::cutout;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::Area::rotate_approx;
    Circle() = default;
    virtual ~Circle() = default;
};
}}
