#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuDisplay : public QMenu {
public:
    static gui::BoardMenuDisplay* get_instance(gui::BoardFrame* p_board_frame);
    BoardMenuDisplay(gui::BoardFrame* p_board_frame);
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuDisplay() = default;
    virtual ~BoardMenuDisplay() = default;
};
}
