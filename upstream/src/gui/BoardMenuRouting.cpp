#include "gui/BoardMenuRouting.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuRouting::BoardMenuRouting(gui::BoardFrame* boardFrame_)
{
    boardFrame = boardFrame_;
    resources = bundle("gui.resources.BoardMenuRouting", boardFrame_->get_locale());
    setTitle(QStringLiteral("Routing"));
    add_action(this, QStringLiteral("Autorouting"), QStringLiteral("start autorouting of the complete PCB"),
               [this]() { boardFrame->board_panel->board_handling->start_batch_autorouter(); },
               gui_icon("netautorouteicon.png"));
    add_action(this, QStringLiteral("Routing (manual)"), QStringLiteral("set manual routing mode"),
               [this]() { boardFrame->board_panel->board_handling->set_route_menu_state(); },
               gui_icon("netrouteicon.png"));
    add_action(this, QStringLiteral("Select/Edit"), QStringLiteral("set select/edit mode"),
               [this]() { boardFrame->board_panel->board_handling->set_select_menu_state(); },
               gui_icon("selectediticon.png"));
    add_action(this, QStringLiteral("Drag"), QStringLiteral("set drag mode to move components/nets"),
               [this]() { boardFrame->board_panel->board_handling->set_drag_menu_state(); },
               gui_icon("dragicon.png"));
    addSeparator();
    add_action(this, QStringLiteral("Undo"), QStringLiteral("undo last step"),
               [this]() {
                   boardFrame->board_panel->board_handling->cancel_state();
                   boardFrame->board_panel->board_handling->undo();
                   boardFrame->refresh_windows();
               },
               gui_icon("undoicon.png"));
    add_action(this, QStringLiteral("Redo"), QStringLiteral("redo last undo step"),
               [this]() { boardFrame->board_panel->board_handling->redo(); },
               gui_icon("redoicon.png"));
}
}
