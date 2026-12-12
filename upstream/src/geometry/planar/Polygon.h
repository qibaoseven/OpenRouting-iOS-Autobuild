#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Limits.h"
#include "debug/debugMemoryLeak.h"
namespace geometry { namespace planar {
class Polygon : public virtual java::lang::Object, public debugMemoryLeak {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777223LL;
    Polygon(java::Array<geometry::planar::Point*> p_point_arr);
    virtual java::Array<geometry::planar::Point*> corner_array();
    virtual geometry::planar::Polygon* revert_corners();
    virtual int32_t winding_number_after_closing();
    java::util::Collection<geometry::planar::Point*>* corners = nullptr;
    void trace(debugMemoryLeak::Mark& mark) override;
    const char* type_name() const override;
    Polygon() = default;
    virtual ~Polygon() { delete corners; }
};
}}
