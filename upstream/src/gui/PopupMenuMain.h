#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/PopupMenuDisplay.h"
namespace gui {
class PopupMenuMain : public gui::PopupMenuDisplay {
public:
    PopupMenuMain(gui::BoardFrame* p_board_frame);
    PopupMenuMain() = default;
    virtual ~PopupMenuMain() = default;
};
}
