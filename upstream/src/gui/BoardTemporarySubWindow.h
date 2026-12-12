#pragma once
#include "gui/BoardSubWindow.h"

namespace gui {
class BoardTemporarySubWindow : public gui::BoardSubWindow {
public:
    BoardTemporarySubWindow(gui::BoardFrame* p_board_frame);
    virtual void board_frame_disposed();
    void dispose() override;
    gui::BoardFrame* board_frame = nullptr;
    BoardTemporarySubWindow() = default;
    virtual ~BoardTemporarySubWindow() = default;
};
}
