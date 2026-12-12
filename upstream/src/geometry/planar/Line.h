#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class Line : public virtual java::lang::Object, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    static constexpr int64_t serialVersionUID = 7524472765628777153LL;
    Line(geometry::planar::Point* p_a, geometry::planar::Point* p_b);
    Line(int32_t p_a_x, int32_t p_a_y, int32_t p_b_x, int32_t p_b_y);
    Line(geometry::planar::Point* p_a, geometry::planar::Direction* p_dir);
    static geometry::planar::Line* get_instance(geometry::planar::Point* p_a, geometry::planar::Direction* p_dir);
    virtual bool equals(java::lang::Object* p_ob);
    virtual bool fast_equals(geometry::planar::Line* p_other);
    virtual geometry::planar::Direction* direction();
    virtual geometry::planar::Side* side_of(geometry::planar::Point* p_point);
    virtual geometry::planar::Side* side_of(geometry::planar::FloatPoint* p_point, double p_tolerance);
    virtual geometry::planar::Side* side_of(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::Side* side_of_intersection(geometry::planar::Line* p_1, geometry::planar::Line* p_2);
    virtual bool is_on_the_left(geometry::planar::TileShape* p_tile);
    virtual bool is_on_the_right(geometry::planar::TileShape* p_tile);
    virtual double signed_distance(geometry::planar::FloatPoint* p_point);
    virtual bool overlaps(geometry::planar::Line* p_other);
    virtual geometry::planar::Line* opposite();
    virtual geometry::planar::Point* intersection(geometry::planar::Line* p_other);
    virtual geometry::planar::FloatPoint* intersection_approx(geometry::planar::Line* p_other);
    virtual geometry::planar::Point* perpendicular_projection(geometry::planar::Point* p_point);
    virtual geometry::planar::Line* translate(double p_dist);
    virtual geometry::planar::Line* translate_by(geometry::planar::Vector* p_vector);
    virtual bool is_orthogonal();
    virtual bool is_diagonal();
    virtual bool is_multiple_of_45_degree();
    virtual bool is_parallel(geometry::planar::Line* p_other);
    virtual bool is_perpendicular(geometry::planar::Line* p_other);
    virtual bool is_equal_or_opposite(geometry::planar::Line* p_other);
    virtual double cos_angle(geometry::planar::Line* p_other);
    virtual int32_t compareTo(geometry::planar::Line* p_other);
    virtual double function_value_approx(double p_x);
    virtual double function_in_y_value_approx(double p_y);
    virtual geometry::planar::Direction* perpendicular_direction(geometry::planar::Point* p_from_point);
    virtual geometry::planar::Line* turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Line* mirror_vertical(geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Line* mirror_horizontal(geometry::planar::IntPoint* p_pole);
    geometry::planar::Point* a = nullptr;
    geometry::planar::Point* b = nullptr;
    geometry::planar::Direction* dir = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    Line() = default;
    virtual ~Line() = default;
};
}}
