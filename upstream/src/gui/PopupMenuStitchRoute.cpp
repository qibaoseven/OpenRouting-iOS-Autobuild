#include "gui/PopupMenuStitchRoute.h"
#include "gui/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"

namespace gui {
PopupMenuStitchRoute::PopupMenuStitchRoute(gui::BoardFrame* p_board_frame) : gui::PopupMenuDisplay(p_board_frame)
{
    board::LayerStructure* layer_structure = board_panel->board_handling->get_routing_board()->layer_structure;
    if (layer_structure->arr.length > 0) {
        change_layer_menu = new PopupMenuChangeLayer(p_board_frame);
        attach_submenu(this, change_layer_menu);
    } else {
        change_layer_menu = nullptr;
    }
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    popup_action(this, resources.getString(QStringLiteral("insert")), [this]() {
        board_panel->board_handling->left_button_clicked(board_panel->right_button_click_location);
    });
    popup_action(this, resources.getString(QStringLiteral("done")), [this]() {
        board_panel->board_handling->return_from_state();
    });
    popup_action(this, resources.getString(QStringLiteral("cancel")), [this]() {
        board_panel->board_handling->cancel_state();
    });
    board::Layer* curr_layer = layer_structure->arr[board_panel->board_handling->settings->get_layer()];
    disable_layer_item(layer_structure->get_signal_layer_no(curr_layer));
}

void PopupMenuStitchRoute::disable_layer_item(int32_t p_no)
{
    if (change_layer_menu)
        change_layer_menu->disable_item(p_no);
}
}
