#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/TileShape.h"
namespace geometry { namespace planar {
class RegularTileShape : public geometry::planar::TileShape {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777154LL;
    virtual geometry::planar::Side* compare(geometry::planar::RegularTileShape* p_other, int32_t p_edge_no) = 0;
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::RegularTileShape* p_other) = 0;
    virtual bool contains(geometry::planar::RegularTileShape* p_other) = 0;
    virtual geometry::planar::Side* compare(geometry::planar::IntBox* p_other, int32_t p_edge_no) = 0;
    virtual geometry::planar::Side* compare(geometry::planar::IntOctagon* p_other, int32_t p_edge_no) = 0;
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntBox* p_other) = 0;
    virtual geometry::planar::RegularTileShape* union_(geometry::planar::IntOctagon* p_other) = 0;
    virtual bool is_contained_in(geometry::planar::IntBox* p_other) = 0;
    virtual bool is_contained_in(geometry::planar::IntOctagon* p_other) = 0;
    using geometry::planar::TileShape::contains;
    using geometry::planar::Area::is_contained_in;
    RegularTileShape() = default;
    virtual ~RegularTileShape() = default;
};
}}
