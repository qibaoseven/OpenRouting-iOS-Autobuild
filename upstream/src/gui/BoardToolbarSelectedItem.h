#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardToolbarSelectedItem : public QToolBar {
public:
    BoardToolbarSelectedItem(gui::BoardFrame* p_board_frame);
    virtual void assign_clearance_class();
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    BoardToolbarSelectedItem() = default;
    virtual ~BoardToolbarSelectedItem() = default;
};
}
