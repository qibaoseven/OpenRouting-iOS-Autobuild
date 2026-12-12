#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class LayerStructure : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777163LL;
    LayerStructure(java::Array<board::Layer*> p_layer_arr);
    virtual int32_t get_no(QString p_name);
    virtual int32_t get_no(board::Layer* p_layer);
    virtual int32_t signal_layer_count();
    virtual board::Layer* get_signal_layer(int32_t p_no);
    virtual int32_t get_signal_layer_no(board::Layer* p_layer);
    virtual int32_t get_layer_no(int32_t p_signal_layer_no);
    java::Array<board::Layer*> arr{};
    LayerStructure() = default;
    virtual ~LayerStructure() = default;
};
}
