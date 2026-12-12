#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/TileShape.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class Simplex : public geometry::planar::TileShape, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777172LL;
    static geometry::planar::Simplex* EMPTY;
    static geometry::planar::Simplex* get_instance(java::Array<geometry::planar::Line*> p_line_arr);
    virtual bool is_empty();
    virtual geometry::planar::TileShape* simplify();
    virtual bool corner_is_bounded(int32_t p_no);
    virtual bool is_bounded();
    virtual int32_t border_line_count();
    virtual geometry::planar::Point* corner(int32_t p_no);
    virtual geometry::planar::FloatPoint* corner_approx(int32_t p_no);
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr();
    virtual geometry::planar::Line* border_line(int32_t p_no);
    virtual int32_t dimension();
    virtual double max_width();
    virtual double min_width();
    virtual bool is_IntBox();
    virtual bool is_IntOctagon();
    virtual geometry::planar::IntOctagon* to_IntOctagon();
    virtual geometry::planar::PolylineShape* translate_by(geometry::planar::Vector* p_vector);
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual geometry::planar::TileShape* bounding_tile();
    virtual geometry::planar::RegularTileShape* bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs);
    virtual geometry::planar::ConvexShape* offset(double p_width);
    virtual geometry::planar::Shape* enlarge(double p_offset);
    virtual int32_t index_of_right_most_corner(geometry::planar::Point* p_from_point);
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntBox* p_box);
    virtual geometry::planar::TileShape* intersection(geometry::planar::Simplex* p_other);
    virtual geometry::planar::TileShape* intersection(geometry::planar::TileShape* p_other);
    virtual bool intersects(geometry::planar::Shape* p_other);
    virtual bool intersects(geometry::planar::Simplex* p_other);
    virtual int32_t border_line_index(geometry::planar::Line* p_line);
    virtual geometry::planar::Simplex* remove_border_line(int32_t p_no);
    Simplex(java::Array<geometry::planar::Line*> p_line_arr);
    virtual geometry::planar::Simplex* to_Simplex();
    virtual geometry::planar::TileShape* intersection(geometry::planar::IntOctagon* p_other);
    virtual java::Array<geometry::planar::TileShape*> cutout(geometry::planar::TileShape* p_shape);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::Simplex* p_outer_simplex);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntOctagon* p_oct);
    virtual java::Array<geometry::planar::TileShape*> cutout_from(geometry::planar::IntBox* p_box);
    virtual geometry::planar::Simplex* remove_redundant_lines();
    virtual bool intersects(geometry::planar::IntBox* p_box);
    virtual bool intersects(geometry::planar::IntOctagon* p_octagon);
    virtual bool intersects(geometry::planar::Circle* p_circle);
    virtual java::Array<geometry::planar::Line*> calc_division_lines(int32_t p_inner_corner_no, geometry::planar::Simplex* p_outer_simplex);
    java::Array<geometry::planar::Line*> arr{};
    java::Array<geometry::planar::Point*> precalculated_corners{};
    java::Array<geometry::planar::FloatPoint*> precalculated_float_corners{};
    geometry::planar::IntBox* precalculated_bounding_box = nullptr;
    geometry::planar::IntOctagon* precalculated_bounding_octagon = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    // Frees the cached corners and bounding shapes of a temporary simplex; the border lines stay untouched.
    void delete_precalculated();
    using geometry::planar::PolylineShape::intersects;
    using geometry::planar::Shape::intersects;
    using geometry::planar::ConvexShape::max_width;
    using geometry::planar::Shape::enlarge;
    using geometry::planar::Shape::bounding_box;
    using geometry::planar::TileShape::is_IntBox;
    using geometry::planar::Area::translate_by;
    using geometry::planar::Area::corner_approx_arr;
    using geometry::planar::PolylineShape::corner;
    using geometry::planar::Shape::bounding_shape;
    using geometry::planar::Area::is_empty;
    using geometry::planar::ConvexShape::offset;
    using geometry::planar::Area::dimension;
    using geometry::planar::PolylineShape::index_of_right_most_corner;
    using geometry::planar::TileShape::to_Simplex;
    using geometry::planar::TileShape::simplify;
    using geometry::planar::TileShape::cutout_from;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Shape::bounding_tile;
    using geometry::planar::PolylineShape::corner_is_bounded;
    using geometry::planar::TileShape::border_line;
    using geometry::planar::TileShape::border_line_index;
    using geometry::planar::ConvexShape::min_width;
    using geometry::planar::TileShape::is_IntOctagon;
    using geometry::planar::TileShape::intersection;
    using geometry::planar::PolylineShape::corner_approx;
    using geometry::planar::TileShape::cutout;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::PolylineShape::border_line_count;
    Simplex();
    virtual ~Simplex();
};
}}
