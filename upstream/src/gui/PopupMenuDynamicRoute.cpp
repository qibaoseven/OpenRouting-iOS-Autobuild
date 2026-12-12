#include "gui/PopupMenuDynamicRoute.h"
#include "gui/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"

namespace gui {
PopupMenuDynamicRoute::PopupMenuDynamicRoute(gui::BoardFrame* p_board_frame) : gui::PopupMenuDisplay(p_board_frame)
{
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    board::LayerStructure* layer_structure = board_panel->board_handling->get_routing_board()->layer_structure;
    if (layer_structure->arr.length > 0) {
        change_layer_menu = new PopupMenuChangeLayer(p_board_frame);
        attach_submenu(this, change_layer_menu);
    } else {
        change_layer_menu = nullptr;
    }
    popup_action(this, resources.getString(QStringLiteral("end_route")), [this]() {
        board_panel->board_handling->return_from_state();
    });
    popup_action(this, resources.getString(QStringLiteral("cancel_route")), [this]() {
        board_panel->board_handling->cancel_state();
    });
    popup_action(this, resources.getString(QStringLiteral("generate_snapshot")), [this]() {
        board_panel->board_handling->generate_snapshot();
    });
    board::Layer* curr_layer = layer_structure->arr[board_panel->board_handling->settings->get_layer()];
    disable_layer_item(layer_structure->get_signal_layer_no(curr_layer));
}

void PopupMenuDynamicRoute::disable_layer_item(int32_t p_no)
{
    if (change_layer_menu)
        change_layer_menu->disable_item(p_no);
}
}
