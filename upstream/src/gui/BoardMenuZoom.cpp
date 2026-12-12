#include "gui/BoardMenuZoom.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuZoom::BoardMenuZoom(gui::BoardFrame* boardFrame_)
{
    boardFrame = boardFrame_;
    resources = bundle("gui.resources.BoardMenuZoom", boardFrame_->get_locale());
    setTitle(QStringLiteral("Zoom"));
    add_action(this, QStringLiteral("Zoom Mouse"), QStringLiteral("zoom into a region defines by mouse"),
               [this]() { boardFrame->board_panel->board_handling->zoom_region(); },
               gui_icon("zoomicon.png"));
    add_action(this, QStringLiteral("Zoom Fit All"), QStringLiteral("zoom in a way that the hole board is displayed"),
               [this]() { boardFrame->zoom_all(); },
               gui_icon("zoomfullicon.png"));
    add_action(this, QStringLiteral("Zoom Fit Selection"), QStringLiteral("zoom on the selcection"),
               [this]() { boardFrame->board_panel->board_handling->zoom_selection(); },
               gui_icon("zoomselecticon.png"));
}
}
