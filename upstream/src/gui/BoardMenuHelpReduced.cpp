#include "gui/BoardMenuHelpReduced.h"
#include "gui/fr_package.h"
#include <QtCore/QUrl>

namespace gui {
BoardMenuHelpReduced::BoardMenuHelpReduced(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuHelp", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("help")));
    add_action(this, resources.getString(QStringLiteral("help")), resources.getString(QStringLiteral("help")),
               [this]() { openBrowser(QStringLiteral("https://freerouting.org")); },
               gui_icon("helpicon.png"));
    add_action(this, resources.getString(QStringLiteral("about")), QString(),
               [this]() {
                   if (board_frame->about_window)
                       board_frame->about_window->setVisible(true);
               });
}

void BoardMenuHelpReduced::openBrowser(QString url)
{
    if (!QDesktopServices::openUrl(QUrl(url)) && board_frame->about_window)
        board_frame->about_window->setVisible(true);
}
}
