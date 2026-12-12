#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/Area.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
namespace geometry { namespace planar {
class PolylineArea : public virtual java::lang::Object, public virtual geometry::planar::Area {
public:
    PolylineArea(geometry::planar::PolylineShape* p_border_shape, java::Array<geometry::planar::PolylineShape*> p_hole_arr);
    virtual int32_t dimension();
    virtual bool is_bounded();
    virtual bool is_empty();
    virtual bool is_contained_in(geometry::planar::IntBox* p_box);
    virtual geometry::planar::Shape* get_border();
    virtual java::Array<geometry::planar::Shape*> get_holes();
    virtual geometry::planar::IntBox* bounding_box();
    virtual geometry::planar::IntOctagon* bounding_octagon();
    virtual bool contains(geometry::planar::FloatPoint* p_point);
    virtual bool contains(geometry::planar::Point* p_point);
    virtual geometry::planar::FloatPoint* nearest_point_approx(geometry::planar::FloatPoint* p_from_point);
    virtual geometry::planar::Area* translate_by(geometry::planar::Vector* p_vector);
    virtual java::Array<geometry::planar::FloatPoint*> corner_approx_arr();
    virtual java::Array<geometry::planar::TileShape*> split_to_convex();
    virtual java::Array<geometry::planar::TileShape*> split_to_convex(datastructures::Stoppable* p_stoppable_thread);
    virtual geometry::planar::Area* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::Area* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    static void cutout_hole_piece(geometry::planar::TileShape* p_divide_piece, geometry::planar::TileShape* p_hole_piece, java::util::Collection<geometry::planar::TileShape*>* p_result_pieces);
    geometry::planar::PolylineShape* border_shape = nullptr;
    java::Array<geometry::planar::PolylineShape*> hole_arr{};
    java::Array<geometry::planar::TileShape*> precalculated_convex_pieces{};
    using geometry::planar::Area::split_to_convex;
    using geometry::planar::Area::bounding_octagon;
    using geometry::planar::Area::mirror_horizontal;
    using geometry::planar::Area::get_holes;
    using geometry::planar::Area::get_border;
    using geometry::planar::Area::bounding_box;
    using geometry::planar::Area::contains;
    using geometry::planar::Area::is_contained_in;
    using geometry::planar::Area::translate_by;
    using geometry::planar::Area::mirror_vertical;
    using geometry::planar::Area::turn_90_degree;
    using geometry::planar::Area::is_empty;
    using geometry::planar::Area::nearest_point_approx;
    using geometry::planar::Area::corner_approx_arr;
    using geometry::planar::Area::dimension;
    using geometry::planar::Area::is_bounded;
    using geometry::planar::Area::rotate_approx;
    PolylineArea();
    virtual ~PolylineArea() = default;
};
}}
