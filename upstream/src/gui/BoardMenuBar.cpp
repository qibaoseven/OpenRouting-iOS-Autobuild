#include "gui/BoardMenuBar.h"
#include "gui/fr_package.h"

namespace gui {
gui::BoardMenuBar* BoardMenuBar::get_instance(gui::BoardFrame* p_board_frame, bool p_session_file_option)
{
    auto* menubar = new BoardMenuBar(p_board_frame);
    // In-window menus (with AA_DontUseNativeMenuBar in main). Native menubar
    // would bind to LayoutEditor when freeRouting lives inside layout.app.
    menubar->setNativeMenuBar(false);
    menubar->setVisible(true);
    menubar->file_menu = BoardMenuFile::get_instance(p_board_frame, p_session_file_option);
    attach_bar_menu(menubar, menubar->file_menu);
    attach_bar_menu(menubar, new BoardMenuRouting(p_board_frame));
    attach_bar_menu(menubar, new BoardMenuZoom(p_board_frame));
    attach_bar_menu(menubar, BoardMenuUtilities::get_instance(p_board_frame));
    attach_bar_menu(menubar, new BoardMenuHelpReduced(p_board_frame));
    return menubar;
}
}
