#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/Limits.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class FloatPoint : public virtual java::lang::Object, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777147LL;
    static geometry::planar::FloatPoint* ZERO;
    FloatPoint(double p_x, double p_y);
    FloatPoint(geometry::planar::IntPoint* p_pt);
    virtual double size_square();
    virtual double size();
    virtual double distance_square(geometry::planar::FloatPoint* p_other);
    virtual double distance(geometry::planar::FloatPoint* p_other);
    virtual double weighted_distance(geometry::planar::FloatPoint* p_other, double p_horizontal_weight, double p_vertical_weight);
    virtual geometry::planar::IntPoint* round();
    virtual geometry::planar::IntPoint* round_to_the_right(geometry::planar::Direction* p_dir);
    virtual geometry::planar::IntPoint* round_to_grid(int32_t p_horizontal_grid, int32_t p_vertical_grid);
    virtual geometry::planar::IntPoint* round_to_the_left(geometry::planar::Direction* p_dir);
    virtual geometry::planar::FloatPoint* add(geometry::planar::FloatPoint* p_other);
    virtual geometry::planar::FloatPoint* substract(geometry::planar::FloatPoint* p_other);
    virtual geometry::planar::FloatPoint* projection_approx(geometry::planar::Line* p_line);
    virtual double scalar_product(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2);
    virtual geometry::planar::FloatPoint* change_size(double p_new_size);
    virtual geometry::planar::FloatPoint* change_length(geometry::planar::FloatPoint* p_to_point, double p_new_length);
    virtual geometry::planar::FloatPoint* middle_point(geometry::planar::FloatPoint* p_to_point);
    virtual geometry::planar::Side* side_of(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2);
    virtual geometry::planar::FloatPoint* rotate(double p_angle, geometry::planar::FloatPoint* p_pole);
    virtual geometry::planar::FloatPoint* turn_90_degree(int32_t p_factor);
    virtual geometry::planar::FloatPoint* turn_90_degree(int32_t p_factor, geometry::planar::FloatPoint* p_pole);
    virtual bool is_contained_in_box(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2, double p_tolerance);
    virtual geometry::planar::IntBox* bounding_box();
    virtual java::Array<geometry::planar::FloatPoint*> tangential_points(geometry::planar::FloatPoint* p_to_point, double p_distance);
    virtual geometry::planar::FloatPoint* left_tangential_point(geometry::planar::FloatPoint* p_to_point, double p_distance);
    virtual geometry::planar::FloatPoint* right_tangential_point(geometry::planar::FloatPoint* p_to_point, double p_distance);
    virtual geometry::planar::FloatPoint* circle_center(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2);
    virtual bool inside_circle(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2, geometry::planar::FloatPoint* p_3);
    virtual QString to_string(java::util::Locale p_locale);
    virtual QString to_stringShort(java::util::Locale p_locale);
    virtual QString toString();
    static geometry::planar::IntOctagon* bounding_octagon(java::Array<geometry::planar::FloatPoint*> p_point_arr);
    double x = 0;
    double y = 0;
    FloatPoint() = default;
    virtual ~FloatPoint() = default;
    const char* type_name() const override { return "FloatPoint"; }
};
}}
