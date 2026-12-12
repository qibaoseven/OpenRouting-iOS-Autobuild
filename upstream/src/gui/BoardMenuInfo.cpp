#include "gui/BoardMenuInfo.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuInfo::BoardMenuInfo(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuInfo", p_board_frame->get_locale());
}

gui::BoardMenuInfo* BoardMenuInfo::get_instance(gui::BoardFrame* p_board_frame)
{
    auto* info_menu = new BoardMenuInfo(p_board_frame);
    info_menu->setTitle(QStringLiteral("Design Info"));
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("library_packages")), QString(),
               [info_menu]() { info_menu->board_frame->packages_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("library_padstacks")), QString(),
               [info_menu]() { info_menu->board_frame->padstacks_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("board_components")), QString(),
               [info_menu]() { info_menu->board_frame->components_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("incompletes")), QString(),
               [info_menu]() { info_menu->board_frame->incompletes_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("length_violations")), QString(),
               [info_menu]() { info_menu->board_frame->length_violations_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("clearance_violations")), QString(),
               [info_menu]() { info_menu->board_frame->clearance_violations_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("unconnected_route")), QString(),
               [info_menu]() { info_menu->board_frame->unconnected_route_window->setVisible(true); });
    add_action(info_menu, info_menu->resources.getString(QStringLiteral("route_stubs")), QString(),
               [info_menu]() { info_menu->board_frame->route_stubs_window->setVisible(true); });
    return info_menu;
}
}
