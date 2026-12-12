#include "gui/PopupMenuDisplay.h"
#include "gui/fr_package.h"

namespace gui {
PopupMenuDisplay::PopupMenuDisplay(gui::BoardFrame* p_board_frame)
{
    board_panel = p_board_frame->board_panel;
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    popup_action(this, resources.getString(QStringLiteral("center_display")), [this]() {
        board_panel->center_display(board_panel->right_button_click_location);
    });
    QMenu* zoom_menu = popup_submenu(this, resources.getString(QStringLiteral("zoom")));
    popup_action(zoom_menu, resources.getString(QStringLiteral("zoom_in")), [this]() {
        board_panel->zoom_in(board_panel->right_button_click_location);
    });
    popup_action(zoom_menu, resources.getString(QStringLiteral("zoom_out")), [this]() {
        board_panel->zoom_out(board_panel->right_button_click_location);
    });
}
}
