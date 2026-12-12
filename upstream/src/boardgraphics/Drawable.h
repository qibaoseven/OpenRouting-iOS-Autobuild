#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace boardgraphics {
class Drawable : public virtual java::lang::Object {
public:
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) = 0;
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::awt::Color p_color, double p_intensity) = 0;
    virtual int32_t get_draw_priority() = 0;
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) = 0;
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) = 0;
    static constexpr int32_t MIN_DRAW_PRIORITY = 1;
    static constexpr int32_t MIDDLE_DRAW_PRIORITY = 3;
    static constexpr int32_t MAX_DRAW_PRIORITY = 3;
    virtual ~Drawable() = default;
};
}
