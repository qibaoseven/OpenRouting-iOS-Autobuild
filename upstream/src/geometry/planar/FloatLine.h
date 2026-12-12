#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "autoroute/BumpArena.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class FloatLine : public virtual java::lang::Object, public debugMemoryLeak {
public:
    FR_SCRATCH_OBJECT
    FloatLine(geometry::planar::FloatPoint* p_a, geometry::planar::FloatPoint* p_b);
    virtual geometry::planar::FloatLine* opposite();
    virtual geometry::planar::FloatLine* adjust_direction(geometry::planar::FloatLine* p_other);
    virtual geometry::planar::FloatPoint* intersection(geometry::planar::FloatLine* p_other);
    virtual geometry::planar::FloatLine* translate(double p_dist);
    virtual double signed_distance(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::FloatPoint* perpendicular_projection(geometry::planar::FloatPoint* p_point);
    virtual double segment_distance(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::FloatLine* segment_projection(geometry::planar::FloatLine* p_line_segment);
    virtual geometry::planar::FloatLine* segment_projection_2(geometry::planar::FloatLine* p_line_segment);
    virtual geometry::planar::FloatLine* shrink_segment(double p_offset);
    virtual geometry::planar::FloatPoint* nearest_segment_point(geometry::planar::FloatPoint* p_from_point);
    virtual java::Array<geometry::planar::FloatLine*> divide_segment_into_sections(int32_t p_count);
    geometry::planar::FloatPoint* a = nullptr;
    geometry::planar::FloatPoint* b = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    FloatLine() = default;
    virtual ~FloatLine() = default;
};
}}
