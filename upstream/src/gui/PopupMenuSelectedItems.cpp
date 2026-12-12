#include "gui/PopupMenuSelectedItems.h"
#include "gui/fr_package.h"
#include "board/TestLevel.h"

namespace gui {
PopupMenuSelectedItems::PopupMenuSelectedItems(gui::BoardFrame* p_board_frame) : gui::PopupMenuDisplay(p_board_frame)
{
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    if (board_panel->board_handling->get_routing_board()->get_test_level() != board::TestLevel::RELEASE_VERSION) {
        popup_action(this, resources.getString(QStringLiteral("copy")), [this]() {
            board_panel->board_handling->copy_selected_items(board_panel->right_button_click_location);
        });
    }
    popup_action(this, resources.getString(QStringLiteral("move")), [this]() {
        board_panel->board_handling->move_selected_items(board_panel->right_button_click_location);
    });
}
}
