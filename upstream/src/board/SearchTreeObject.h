#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/ShapeTree.h"
namespace board {
class SearchTreeObject : public virtual java::lang::Object, public virtual datastructures::ShapeTree_Storable {
public:
    virtual bool is_obstacle(int32_t p_net_no) = 0;
    virtual bool is_trace_obstacle(int32_t p_net_no) = 0;
    virtual int32_t shape_layer(int32_t p_index) = 0;
    virtual ~SearchTreeObject() = default;
};
}
