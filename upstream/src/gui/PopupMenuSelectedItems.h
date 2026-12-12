#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/PopupMenuDisplay.h"
namespace gui {
class PopupMenuSelectedItems : public gui::PopupMenuDisplay {
public:
    PopupMenuSelectedItems(gui::BoardFrame* p_board_frame);
    PopupMenuSelectedItems() = default;
    virtual ~PopupMenuSelectedItems() = default;
};
}
