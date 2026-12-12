#include "gui/BoardMenuParameter.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuParameter::BoardMenuParameter(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuParameter", p_board_frame->get_locale());
}

gui::BoardMenuParameter* BoardMenuParameter::get_instance(gui::BoardFrame* p_board_frame)
{
    auto* parameter_menu = new BoardMenuParameter(p_board_frame);
    parameter_menu->setTitle(parameter_menu->resources.getString(QStringLiteral("parameter")));
    add_action(parameter_menu, parameter_menu->resources.getString(QStringLiteral("select")), QString(),
               [parameter_menu]() { parameter_menu->board_frame->select_parameter_window->setVisible(true); });
    add_action(parameter_menu, parameter_menu->resources.getString(QStringLiteral("route")), QString(),
               [parameter_menu]() { parameter_menu->board_frame->route_parameter_window->setVisible(true); });
    add_action(parameter_menu, parameter_menu->resources.getString(QStringLiteral("autoroute")), QString(),
               [parameter_menu]() { parameter_menu->board_frame->autoroute_parameter_window->setVisible(true); });
    add_action(parameter_menu, parameter_menu->resources.getString(QStringLiteral("move")), QString(),
               [parameter_menu]() { parameter_menu->board_frame->move_parameter_window->setVisible(true); });
    return parameter_menu;
}
}
