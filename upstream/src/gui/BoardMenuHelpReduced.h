#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuHelpReduced : public QMenu {
public:
    BoardMenuHelpReduced(gui::BoardFrame* p_board_frame);
    virtual void openBrowser(QString url);
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuHelpReduced() = default;
    virtual ~BoardMenuHelpReduced() = default;
};
}
