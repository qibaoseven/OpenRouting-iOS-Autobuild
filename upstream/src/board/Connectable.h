#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class Connectable : public virtual java::lang::Object {
public:
    virtual bool contains_net(int32_t p_net_no) = 0;
    virtual bool shares_net_no(java::Array<int32_t> p_net_no_arr) = 0;
    virtual java::util::TreeSet<board::Item*>* get_all_contacts() = 0;
    virtual java::util::TreeSet<board::Item*>* get_all_contacts(int32_t p_layer) = 0;
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts() = 0;
    virtual java::util::TreeSet<board::Item*>* get_connected_set(int32_t p_net_no) = 0;
    virtual geometry::planar::TileShape* get_trace_connection_shape(board::ShapeSearchTree* p_tree, int32_t p_index) = 0;
    virtual ~Connectable() = default;
};
}
