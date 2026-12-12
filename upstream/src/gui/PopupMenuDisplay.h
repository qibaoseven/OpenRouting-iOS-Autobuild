#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace gui {
class PopupMenuDisplay : public java::swing::JPopupMenu {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777173LL;
    PopupMenuDisplay(gui::BoardFrame* p_board_frame);
    gui::BoardPanel* board_panel = nullptr;
    PopupMenuDisplay() = default;
    virtual ~PopupMenuDisplay() = default;
};
}
