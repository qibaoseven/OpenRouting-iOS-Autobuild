#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace boardgraphics {
class ItemDrawInfo : public virtual java::lang::Object {
public:
    ItemDrawInfo(java::Array<java::awt::Color> p_layer_color, double p_intensity);
    java::Array<java::awt::Color> layer_color{};
    double intensity = 0;
    ItemDrawInfo() = default;
    virtual ~ItemDrawInfo() = default;
};
}
