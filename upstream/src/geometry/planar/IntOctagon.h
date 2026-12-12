#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/RegularTileShape.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class IntOctagon : public geometry::planar::RegularTileShape, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777159LL;
    static geometry::planar::IntOctagon* EMPTY;
    IntOctagon(int32_t p_lx, int32_t p_ly, int32_t p_rx, int32_t p_uy, int32_t p_ulx, int32_t p_lrx, int32_t p_llx, int32_t p_urx);
    virtual bool is_empty();
    virtual bool is_IntOctagon();
    virtual bool is_bounded();
    virtual bool corner_is_bounded(int32_t p_no);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual geometry::planar::TileShape* bounding_tile();
    virtual int32_t dimension();
    virtual geometry::planar::Point* corner(int32_t p_no);
    virtual int32_t corner_y(int32_t p_no);
    virtual int32_t corner_x(int32_t p_no);
    virtual double area();
    virtual int32_t border_line_count();
    virtual geometry::planar::Line* border_line(int32_t p_no);
    virtual geometry::planar::PolylineShape* translate_by(geometry::planar::Vector* p_rel_coor);
    virtual double max_width();
    virtual double min_width();
    virtual geometry::planar::ConvexShape* offset(double p_distance);
    virtual geometry::planar::Shape* enlarge(double p_offset);
    virtual bool contains(geometry::planar::RegularTileShape* p_other);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::RegularTileShape* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::TileShape* p_other);
    virtual geometry::planar::IntOctagon* normalize();
    virtual bool is_normalized();
    virtual geometry::planar::Simplex* to_Simplex();
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs);
    virtual bool intersects(geometry::planar::Shape* p_other);
    virtual bool contains(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::Side* side_of_border_line(int32_t p_x, int32_t p_y, int32_t p_border_line_no);
    virtual geometry::planar::TileShape* intersection(geometry::planar::Simplex* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntOctagon* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntBox* p_other);
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual bool is_contained_in(geometry::planar::IntOctagon* p_other);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntOctagon* p_other);
    virtual bool intersects(geometry::planar::IntBox* p_other);
    virtual bool intersects(geometry::planar::IntOctagon* p_other);
    virtual bool overlaps(geometry::planar::IntOctagon* p_other);
    virtual bool intersects(geometry::planar::Simplex* p_other);
    virtual bool intersects(geometry::planar::Circle* p_other);
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntBox* p_other);
    virtual int32_t left_x_value(int32_t p_y);
    virtual int32_t right_x_value(int32_t p_y);
    virtual int32_t lower_y_value(int32_t p_x);
    virtual int32_t upper_y_value(int32_t p_x);
    virtual geometry::planar::Side* compare(geometry::planar::RegularTileShape* p_other, int32_t p_edge_no);
    virtual geometry::planar::Side* compare(geometry::planar::IntOctagon* p_other, int32_t p_edge_no);
    virtual geometry::planar::Side* compare(geometry::planar::IntBox* p_other, int32_t p_edge_no);
    virtual int32_t border_line_index(geometry::planar::Line* p_line);
    virtual geometry::planar::IntPoint* border_point(geometry::planar::IntPoint* p_point, geometry::planar::FortyfiveDegreeDirection* p_dir);
    virtual java::Array<geometry::planar::IntPoint*> nearest_border_projections(geometry::planar::IntPoint* p_point, int32_t p_max_result_points);
    virtual geometry::planar::Side* border_line_side_of(geometry::planar::FloatPoint* p_point, int32_t p_line_no, double p_tolerance);
    virtual bool is_IntBox();
    virtual geometry::planar::TileShape* simplify();
    virtual java::Array<geometry::planar::TileShape*> cutout(geometry::planar::TileShape* p_shape);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntBox* p_d);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntOctagon* p_d);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::Simplex* p_simplex);
    int32_t lx = 0;
    int32_t ly = 0;
    int32_t rx = 0;
    int32_t uy = 0;
    int32_t ulx = 0;
    int32_t lrx = 0;
    int32_t llx = 0;
    int32_t urx = 0;
    geometry::planar::Simplex* precalculated_to_simplex = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    using geometry::planar::PolylineShape::intersects;
    using geometry::planar::Shape::intersects;
    using geometry::planar::ConvexShape::max_width;
    using geometry::planar::Shape::enlarge;
    using geometry::planar::Shape::bounding_box;
    using geometry::planar::RegularTileShape::contains;
    using geometry::planar::TileShape::contains;
    using geometry::planar::Area::translate_by;
    using geometry::planar::TileShape::is_IntBox;
    using geometry::planar::TileShape::area;
    using geometry::planar::PolylineShape::corner;
    using geometry::planar::Shape::bounding_shape;
    using geometry::planar::RegularTileShape::compare;
    using geometry::planar::Area::is_empty;
    using geometry::planar::ConvexShape::offset;
    using geometry::planar::Area::dimension;
    using geometry::planar::TileShape::to_Simplex;
    using geometry::planar::TileShape::simplify;
    using geometry::planar::TileShape::cutout_from;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Shape::bounding_tile;
    using geometry::planar::RegularTileShape::is_contained_in;
    using geometry::planar::PolylineShape::corner_is_bounded;
    using geometry::planar::TileShape::border_line;
    using geometry::planar::TileShape::border_line_index;
    using geometry::planar::ConvexShape::min_width;
    using geometry::planar::TileShape::is_IntOctagon;
    using geometry::planar::TileShape::intersection;
    using geometry::planar::RegularTileShape::union_;
    using geometry::planar::TileShape::cutout;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::PolylineShape::border_line_count;
    IntOctagon();
    virtual ~IntOctagon();
};
}}
