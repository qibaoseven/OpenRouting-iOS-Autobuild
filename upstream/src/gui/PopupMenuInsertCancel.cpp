#include "gui/PopupMenuInsertCancel.h"
#include "gui/fr_package.h"

namespace gui {
PopupMenuInsertCancel::PopupMenuInsertCancel(gui::BoardFrame* p_board_frame)
{
    board_panel = p_board_frame->board_panel;
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    popup_action(this, resources.getString(QStringLiteral("insert")), [this]() {
        board_panel->board_handling->return_from_state();
    });
    popup_action(this, resources.getString(QStringLiteral("cancel")), [this]() {
        board_panel->board_handling->cancel_state();
    });
}
}
