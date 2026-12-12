#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class CalcFromSide : public virtual java::lang::Object {
public:
    static board::CalcFromSide* NOT_CALCULATED;
    CalcFromSide(geometry::planar::Polyline* p_polyline, int32_t p_no, geometry::planar::TileShape* p_shape);
    CalcFromSide(geometry::planar::Point* p_from_point, geometry::planar::TileShape* p_shape);
    CalcFromSide(geometry::planar::LineSegment* p_line_segment, geometry::planar::TileShape* p_shape, bool p_shove_to_the_left);
    CalcFromSide(int32_t p_no, geometry::planar::FloatPoint* p_border_intersection);
    int32_t no = 0;
    geometry::planar::FloatPoint* border_intersection = nullptr;
    CalcFromSide() = default;
    virtual ~CalcFromSide() = default;
};
}
