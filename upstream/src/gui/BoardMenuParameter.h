#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuParameter : public QMenu {
public:
    static gui::BoardMenuParameter* get_instance(gui::BoardFrame* p_board_frame);
    BoardMenuParameter(gui::BoardFrame* p_board_frame);
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuParameter() = default;
    virtual ~BoardMenuParameter() = default;
};
}
