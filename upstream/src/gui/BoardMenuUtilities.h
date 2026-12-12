#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuUtilities : public QMenu {
public:
    static gui::BoardMenuUtilities* get_instance(gui::BoardFrame* p_board_frame);
    BoardMenuUtilities(gui::BoardFrame* p_board_frame);
    virtual void write_logfile_action();
    virtual void read_logfile_action();
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuUtilities() = default;
    virtual ~BoardMenuUtilities() = default;
};
}
