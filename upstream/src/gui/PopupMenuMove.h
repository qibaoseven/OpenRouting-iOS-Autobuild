#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/PopupMenuDisplay.h"
namespace gui {
class PopupMenuMove : public gui::PopupMenuDisplay {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777175LL;
    PopupMenuMove(gui::BoardFrame* p_board_frame);
    virtual void turn_45_degree(int32_t p_factor);
    PopupMenuMove() = default;
    virtual ~PopupMenuMove() = default;
};
}
