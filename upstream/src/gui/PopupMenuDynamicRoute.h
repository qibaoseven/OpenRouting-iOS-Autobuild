#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/PopupMenuDisplay.h"
namespace gui {
class PopupMenuDynamicRoute : public gui::PopupMenuDisplay {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777176LL;
    PopupMenuDynamicRoute(gui::BoardFrame* p_board_frame);
    virtual void disable_layer_item(int32_t p_no);
    gui::PopupMenuChangeLayer* change_layer_menu = nullptr;
    PopupMenuDynamicRoute() = default;
    virtual ~PopupMenuDynamicRoute() = default;
};
}
