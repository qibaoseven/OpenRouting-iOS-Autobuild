#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace gui {
class PopupMenuInsertCancel : public java::swing::JPopupMenu {
public:
    PopupMenuInsertCancel(gui::BoardFrame* p_board_frame);
    gui::BoardPanel* board_panel = nullptr;
    PopupMenuInsertCancel() = default;
    virtual ~PopupMenuInsertCancel() = default;
};
}
