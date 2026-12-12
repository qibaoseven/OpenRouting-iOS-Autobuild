#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace library {
class Padstacks : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777184LL;
    Padstacks(board::LayerStructure* p_layer_structure);
    virtual library::Padstack* get(QString p_name);
    virtual int32_t count();
    virtual library::Padstack* get(int32_t p_padstack_no);
    virtual library::Padstack* add(QString p_name, java::Array<geometry::planar::ConvexShape*> p_shapes, bool p_drill_allowed, bool p_placed_absolute);
    virtual library::Padstack* add(java::Array<geometry::planar::ConvexShape*> p_shapes);
    virtual library::Padstack* add(geometry::planar::ConvexShape* p_shape, int32_t p_from_layer, int32_t p_to_layer);
    java::util::Vector<library::Padstack*>* padstack_arr = nullptr;
    board::LayerStructure* board_layer_structure = nullptr;
    Padstacks() = default;
    virtual ~Padstacks() = default;
};
}
