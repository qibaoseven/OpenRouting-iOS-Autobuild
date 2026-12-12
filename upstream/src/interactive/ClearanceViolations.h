#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class ClearanceViolations : public virtual java::lang::Object {
public:
    ClearanceViolations(java::util::Collection<board::Item*>* p_item_list);
    virtual void draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    java::util::Collection<board::ClearanceViolation*>* list = nullptr;
    ClearanceViolations() = default;
    virtual ~ClearanceViolations() = default;
};
}
