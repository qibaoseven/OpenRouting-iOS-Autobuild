#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"
#include <vector>

namespace board {
class CalcShapeAndFromSide : public virtual java::lang::Object {
public:
    CalcShapeAndFromSide(board::PolylineTrace* p_trace, int32_t p_index, bool p_orthogonal, bool p_in_shove_check);
    static geometry::planar::Line* calc_cutline_at_end(int32_t p_index, board::PolylineTrace* p_trace);
    static geometry::planar::Line* calc_cutline_at_start(int32_t p_index, board::PolylineTrace* p_trace);
    geometry::planar::TileShape* shape = nullptr;
    board::CalcFromSide* from_side = nullptr;
    // Simplexes created here share their border lines with the trace, the cut lines and the result shape.
    std::vector<geometry::planar::Simplex*> own_simplexes;
    geometry::planar::IntBox* own_box = nullptr;
    CalcShapeAndFromSide() = default;
    virtual ~CalcShapeAndFromSide();
};
}
