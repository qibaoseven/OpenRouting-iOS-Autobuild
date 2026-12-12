#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/RegularTileShape.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class IntBox : public geometry::planar::RegularTileShape, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777157LL;
    static geometry::planar::IntBox* EMPTY;
    IntBox(geometry::planar::IntPoint* p_ll, geometry::planar::IntPoint* p_ur);
    IntBox(int32_t p_ll_x, int32_t p_ll_y, int32_t p_ur_x, int32_t p_ur_y);
    virtual bool is_IntOctagon();
    virtual bool is_empty();
    virtual int32_t border_line_count();
    virtual int32_t width();
    virtual int32_t height();
    virtual double max_width();
    virtual double min_width();
    virtual double area();
    virtual double circumference();
    virtual geometry::planar::Point* corner(int32_t p_no);
    virtual int32_t dimension();
    virtual bool contains_inside(geometry::planar::IntPoint* p_point);
    virtual bool is_IntBox();
    virtual geometry::planar::TileShape* simplify();
    virtual geometry::planar::FloatPoint* nearest_point(geometry::planar::FloatPoint* p_from_point);
    virtual java::Array<geometry::planar::IntPoint*> nearest_border_projections(geometry::planar::IntPoint* p_point, int32_t p_max_result_points);
    virtual double distance(geometry::planar::FloatPoint* p_from_point);
    virtual double weighted_distance(geometry::planar::IntBox* p_other, double p_horizontal_weight, double p_vertical_weight);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual bool is_bounded();
    virtual geometry::planar::TileShape* bounding_tile();
    virtual bool corner_is_bounded(int32_t p_no);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::RegularTileShape* p_other);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntBox* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntBox* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::TileShape* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntOctagon* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::Simplex* p_other);
    virtual bool intersects(geometry::planar::Shape* p_other);
    virtual bool intersects(geometry::planar::IntBox* p_other);
    virtual bool overlaps(geometry::planar::IntBox* p_other);
    virtual bool contains(geometry::planar::RegularTileShape* p_other);
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs);
    virtual geometry::planar::Shape* enlarge(double p_offset);
    virtual geometry::planar::PolylineShape* translate_by(geometry::planar::Vector* p_rel_coor);
    virtual geometry::planar::PolylineShape* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Line* border_line(int32_t p_no);
    virtual int32_t border_line_index(geometry::planar::Line* p_line);
    virtual geometry::planar::ConvexShape* offset(double p_dist);
    virtual geometry::planar::IntBox* horizontal_offset(double p_dist);
    virtual geometry::planar::IntBox* vertical_offset(double p_dist);
    virtual geometry::planar::IntBox* shrink(int32_t p_width);
    virtual geometry::planar::Side* compare(geometry::planar::RegularTileShape* p_other, int32_t p_edge_no);
    virtual geometry::planar::Side* compare(geometry::planar::IntBox* p_other, int32_t p_edge_no);
    virtual geometry::planar::IntOctagon* to_IntOctagon();
    virtual geometry::planar::Simplex* to_Simplex();
    virtual bool is_contained_in(geometry::planar::IntBox* p_other);
    virtual bool contains_in_interiour(geometry::planar::IntBox* p_other);
    virtual geometry::planar::IntBox* nearest_part(geometry::planar::IntBox* p_from_box);
    virtual bool is_contained_in(geometry::planar::IntOctagon* p_other);
    virtual bool intersects(geometry::planar::IntOctagon* p_other);
    virtual bool intersects(geometry::planar::Simplex* p_other);
    virtual bool intersects(geometry::planar::Circle* p_other);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntOctagon* p_other);
    virtual geometry::planar::Side* compare(geometry::planar::IntOctagon* p_other, int32_t p_edge_no);
    virtual java::Array<geometry::planar::TileShape*> divide_into_sections(double p_max_section_width);
    virtual java::Array<geometry::planar::TileShape*> cutout(geometry::planar::TileShape* p_shape);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntBox* p_d);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::Simplex* p_simplex);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntOctagon* p_oct);
    geometry::planar::IntPoint* ll = nullptr;
    geometry::planar::IntPoint* ur = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    using geometry::planar::PolylineShape::intersects;
    using geometry::planar::Shape::intersects;
    using geometry::planar::ConvexShape::max_width;
    using geometry::planar::Shape::enlarge;
    using geometry::planar::TileShape::contains_inside;
    using geometry::planar::TileShape::is_IntBox;
    using geometry::planar::Shape::bounding_box;
    using geometry::planar::RegularTileShape::contains;
    using geometry::planar::TileShape::contains;
    using geometry::planar::Area::translate_by;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::TileShape::shrink;
    using geometry::planar::TileShape::area;
    using geometry::planar::Shape::circumference;
    using geometry::planar::PolylineShape::corner;
    using geometry::planar::Shape::bounding_shape;
    using geometry::planar::RegularTileShape::compare;
    using geometry::planar::TileShape::distance;
    using geometry::planar::Area::is_empty;
    using geometry::planar::ConvexShape::offset;
    using geometry::planar::Area::dimension;
    using geometry::planar::TileShape::turn_90_degree;
    using geometry::planar::TileShape::to_Simplex;
    using geometry::planar::TileShape::simplify;
    using geometry::planar::TileShape::cutout_from;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Shape::bounding_tile;
    using geometry::planar::TileShape::nearest_point;
    using geometry::planar::RegularTileShape::is_contained_in;
    using geometry::planar::PolylineShape::corner_is_bounded;
    using geometry::planar::TileShape::border_line;
    using geometry::planar::TileShape::border_line_index;
    using geometry::planar::TileShape::divide_into_sections;
    using geometry::planar::ConvexShape::min_width;
    using geometry::planar::TileShape::is_IntOctagon;
    using geometry::planar::TileShape::intersection;
    using geometry::planar::RegularTileShape::union_;
    using geometry::planar::TileShape::cutout;
    using geometry::planar::PolylineShape::border_line_count;
    IntBox() = default;
    virtual ~IntBox() = default;
};
}}
