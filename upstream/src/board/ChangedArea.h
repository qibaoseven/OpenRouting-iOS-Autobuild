#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ChangedArea : public virtual java::lang::Object {
public:
    ChangedArea(int32_t p_layer_count);
    virtual void join(geometry::planar::FloatPoint* p_point, int32_t p_layer);
    virtual void join(geometry::planar::TileShape* p_shape, int32_t p_layer);
    virtual geometry::planar::IntOctagon* get_area(int32_t p_layer);
    virtual geometry::planar::IntBox* surrounding_box();
    virtual void set_empty(int32_t p_layer);
    int32_t layer_count = 0;
    java::Array<board::ChangedArea_MutableOctagon*> arr{};
    ChangedArea() = default;
    virtual ~ChangedArea() = default;
};
class ChangedArea_MutableOctagon : public virtual java::lang::Object {
public:
    double lx = 0;
    double ly = 0;
    double rx = 0;
    double uy = 0;
    double ulx = 0;
    double lrx = 0;
    double llx = 0;
    double urx = 0;
    virtual void set_empty();
    virtual geometry::planar::IntOctagon* to_int();
    ChangedArea_MutableOctagon() = default;
    virtual ~ChangedArea_MutableOctagon() = default;
};
}
