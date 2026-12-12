#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuRules : public QMenu {
public:
    static gui::BoardMenuRules* get_instance(gui::BoardFrame* p_board_frame);
    BoardMenuRules(gui::BoardFrame* p_board_frame);
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuRules() = default;
    virtual ~BoardMenuRules() = default;
};
}
