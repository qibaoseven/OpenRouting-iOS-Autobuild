#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace gui {
class PupupMenuCornerItemConstruction : public java::swing::JPopupMenu {
public:
    PupupMenuCornerItemConstruction(gui::BoardFrame* p_board_frame);
    gui::BoardPanel* board_panel = nullptr;
    PupupMenuCornerItemConstruction() = default;
    virtual ~PupupMenuCornerItemConstruction() = default;
};
}
