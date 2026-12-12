#include "gui/PopupMenuMove.h"
#include "gui/fr_package.h"
#include "interactive/MoveItemState.h"
#include "interactive/InteractiveState.h"

namespace gui {
PopupMenuMove::PopupMenuMove(gui::BoardFrame* p_board_frame) : gui::PopupMenuDisplay(p_board_frame)
{
    auto resources = bundle("gui.resources.PopupMenuMove", p_board_frame->get_locale());
    QMenu* rotate_menu = popup_submenu(this, resources.getString(QStringLiteral("turn")));
    popup_action(rotate_menu, resources.getString(QStringLiteral("90_degree")), [this]() { turn_45_degree(2); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("180_degree")), [this]() { turn_45_degree(4); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("-90_degree")), [this]() { turn_45_degree(6); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("45_degree")), [this]() { turn_45_degree(1); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("135_degree")), [this]() { turn_45_degree(3); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("-135_degree")), [this]() { turn_45_degree(5); });
    popup_action(rotate_menu, resources.getString(QStringLiteral("-45_degree")), [this]() { turn_45_degree(7); });
    popup_action(this, resources.getString(QStringLiteral("change_side")), [this]() {
        board_panel->board_handling->change_placement_side();
    });
    popup_action(this, resources.getString(QStringLiteral("reset_rotation")), [this]() {
        interactive::InteractiveState* interactive_state = board_panel->board_handling->get_interactive_state();
        if (auto* move = dynamic_cast<interactive::MoveItemState*>(interactive_state))
            move->reset_rotation();
    });
    popup_action(this, resources.getString(QStringLiteral("insert")), [this]() {
        board_panel->board_handling->return_from_state();
    });
    popup_action(this, resources.getString(QStringLiteral("cancel")), [this]() {
        board_panel->board_handling->cancel_state();
    });
}

void PopupMenuMove::turn_45_degree(int32_t p_factor)
{
    board_panel->board_handling->turn_45_degree(p_factor);
    board_panel->move_mouse(board_panel->right_button_click_location);
}
}
