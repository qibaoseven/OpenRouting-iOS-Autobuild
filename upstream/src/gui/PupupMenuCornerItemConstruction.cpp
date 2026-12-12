#include "gui/PupupMenuCornerItemConstruction.h"
#include "gui/fr_package.h"

namespace gui {
PupupMenuCornerItemConstruction::PupupMenuCornerItemConstruction(gui::BoardFrame* p_board_frame)
{
    board_panel = p_board_frame->board_panel;
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    popup_action(this, resources.getString(QStringLiteral("add_corner")), [this]() {
        board_panel->board_handling->left_button_clicked(board_panel->right_button_click_location);
    });
    popup_action(this, resources.getString(QStringLiteral("close")), [this]() {
        board_panel->board_handling->return_from_state();
    });
    popup_action(this, resources.getString(QStringLiteral("cancel")), [this]() {
        board_panel->board_handling->cancel_state();
    });
}
}
