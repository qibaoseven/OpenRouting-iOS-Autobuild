#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuRouting : public QMenu {
public:
    BoardMenuRouting(gui::BoardFrame* boardFrame_);
    gui::BoardFrame* boardFrame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuRouting() = default;
    virtual ~BoardMenuRouting() = default;
};
}
