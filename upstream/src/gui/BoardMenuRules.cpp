#include "gui/BoardMenuRules.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuRules::BoardMenuRules(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuRules", p_board_frame->get_locale());
}

gui::BoardMenuRules* BoardMenuRules::get_instance(gui::BoardFrame* p_board_frame)
{
    auto* rules_menu = new BoardMenuRules(p_board_frame);
    rules_menu->setTitle(rules_menu->resources.getString(QStringLiteral("rules")));
    add_action(rules_menu, rules_menu->resources.getString(QStringLiteral("clearance_matrix")), QString(),
               [rules_menu]() { rules_menu->board_frame->clearance_matrix_window->setVisible(true); });
    add_action(rules_menu, rules_menu->resources.getString(QStringLiteral("vias")), QString(),
               [rules_menu]() { rules_menu->board_frame->via_window->setVisible(true); });
    add_action(rules_menu, rules_menu->resources.getString(QStringLiteral("nets")), QString(),
               [rules_menu]() { rules_menu->board_frame->net_info_window->setVisible(true); });
    add_action(rules_menu, rules_menu->resources.getString(QStringLiteral("net_classes")), QString(),
               [rules_menu]() { rules_menu->board_frame->edit_net_rules_window->setVisible(true); });
    return rules_menu;
}
}
