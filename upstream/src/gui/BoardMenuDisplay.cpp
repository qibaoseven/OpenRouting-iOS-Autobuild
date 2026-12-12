#include "gui/BoardMenuDisplay.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuDisplay::BoardMenuDisplay(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuDisplay", p_board_frame->get_locale());
}

gui::BoardMenuDisplay* BoardMenuDisplay::get_instance(gui::BoardFrame* p_board_frame)
{
    auto* display_menu = new BoardMenuDisplay(p_board_frame);
    display_menu->setTitle(display_menu->resources.getString(QStringLiteral("display")));
    add_action(display_menu, QStringLiteral("toggle display unroutes nets"),
               QStringLiteral("toggle display unroutes nets"),
               [display_menu]() { display_menu->board_frame->board_panel->board_handling->toggle_ratsnest(); });
    add_action(display_menu, QStringLiteral("toggle display clearance violations"),
               QStringLiteral("toggle display clearance violations"),
               [display_menu]() { display_menu->board_frame->board_panel->board_handling->toggle_clearance_violations(); });
    add_action(display_menu, display_menu->resources.getString(QStringLiteral("object_visibility")),
               display_menu->resources.getString(QStringLiteral("object_visibility_tooltip")),
               [display_menu]() { display_menu->board_frame->object_visibility_window->setVisible(true); });
    add_action(display_menu, display_menu->resources.getString(QStringLiteral("layer_visibility")),
               display_menu->resources.getString(QStringLiteral("layer_visibility_tooltip")),
               [display_menu]() { display_menu->board_frame->layer_visibility_window->setVisible(true); });
    add_action(display_menu, display_menu->resources.getString(QStringLiteral("colors")),
               display_menu->resources.getString(QStringLiteral("colors_tooltip")),
               [display_menu]() { display_menu->board_frame->color_manager->setVisible(true); });
    add_action(display_menu, display_menu->resources.getString(QStringLiteral("miscellaneous")), QString(),
               [display_menu]() { display_menu->board_frame->display_misc_window->setVisible(true); });
    return display_menu;
}
}
