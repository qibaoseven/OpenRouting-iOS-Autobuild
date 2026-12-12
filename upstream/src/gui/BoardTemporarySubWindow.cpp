#include "gui/BoardTemporarySubWindow.h"
#include "gui/BoardFrame.h"

namespace gui {

BoardTemporarySubWindow::BoardTemporarySubWindow(gui::BoardFrame* p_board_frame)
    : BoardSubWindow(p_board_frame)
{
    board_frame = p_board_frame;
    if (p_board_frame && p_board_frame->temporary_subwindows)
        p_board_frame->temporary_subwindows->add(this);
}

void BoardTemporarySubWindow::board_frame_disposed()
{
    BoardSubWindow::dispose();
}

void BoardTemporarySubWindow::dispose()
{
    if (board_frame && board_frame->temporary_subwindows)
        board_frame->temporary_subwindows->remove(this);
    BoardSubWindow::dispose();
}

}
