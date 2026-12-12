#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuInfo : public QMenu {
public:
    static gui::BoardMenuInfo* get_instance(gui::BoardFrame* p_board_frame);
    BoardMenuInfo(gui::BoardFrame* p_board_frame);
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuInfo() = default;
    virtual ~BoardMenuInfo() = default;
};
}
