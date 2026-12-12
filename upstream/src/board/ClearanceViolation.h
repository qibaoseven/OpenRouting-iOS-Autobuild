#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace board {
class ClearanceViolation : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    ClearanceViolation(board::Item* p_first_item, board::Item* p_second_item, geometry::planar::ConvexShape* p_shape, int32_t p_layer);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    board::Item* first_item = nullptr;
    board::Item* second_item = nullptr;
    geometry::planar::ConvexShape* shape = nullptr;
    int32_t layer = 0;
    ClearanceViolation() = default;
    virtual ~ClearanceViolation() = default;
};
}
