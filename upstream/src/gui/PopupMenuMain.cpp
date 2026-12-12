#include "gui/PopupMenuMain.h"
#include "gui/fr_package.h"
#include "board/TestLevel.h"

namespace gui {
PopupMenuMain::PopupMenuMain(gui::BoardFrame* p_board_frame) : gui::PopupMenuDisplay(p_board_frame)
{
    auto resources = bundle("gui.resources.PopupMenuMain", p_board_frame->get_locale());
    popup_action(this, resources.getString(QStringLiteral("select_item")), [this]() {
        board_panel->board_handling->select_items(board_panel->right_button_click_location);
    });
    popup_action(this, resources.getString(QStringLiteral("start_route")), [this]() {
        board_panel->board_handling->start_route(board_panel->right_button_click_location);
    });
    QMenu* create_obstacle_menu = popup_submenu(this, resources.getString(QStringLiteral("create_keepout")));
    if (board_panel->board_handling->get_routing_board()->get_test_level() != board::TestLevel::RELEASE_VERSION) {
        popup_action(create_obstacle_menu, resources.getString(QStringLiteral("tile")), [this]() {
            board_panel->board_handling->start_tile(board_panel->right_button_click_location);
        });
    }
    popup_action(create_obstacle_menu, resources.getString(QStringLiteral("circle")), [this]() {
        board_panel->board_handling->start_circle(board_panel->right_button_click_location);
    });
    popup_action(create_obstacle_menu, resources.getString(QStringLiteral("polygon")), [this]() {
        board_panel->board_handling->start_polygonshape_item(board_panel->right_button_click_location);
    });
    popup_action(create_obstacle_menu, resources.getString(QStringLiteral("hole")), [this]() {
        board_panel->board_handling->start_adding_hole(board_panel->right_button_click_location);
    });
    if (board_panel->board_handling->get_routing_board()->library->logical_parts->count() > 0) {
        popup_action(this, resources.getString(QStringLiteral("swap_pin")), [this]() {
            board_panel->board_handling->swap_pin(board_panel->right_button_click_location);
        });
    }
}
}
