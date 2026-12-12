#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class LayerStructure : public virtual java::lang::Object {
public:
    LayerStructure(java::util::Collection<designformats::specctra::Layer*>* p_layer_list);
    LayerStructure(board::LayerStructure* p_board_layer_structure);
    virtual int32_t get_no(QString p_name);
    virtual int32_t signal_layer_count();
    virtual bool contains_plane(QString p_net_name);
    java::Array<designformats::specctra::Layer*> arr{};
    LayerStructure() = default;
    virtual ~LayerStructure() = default;
};
}}
