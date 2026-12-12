#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuZoom : public QMenu {
public:
    BoardMenuZoom(gui::BoardFrame* boardFrame_);
    gui::BoardFrame* boardFrame = nullptr;
    java::util::ResourceBundle resources{};
    BoardMenuZoom() = default;
    virtual ~BoardMenuZoom() = default;
};
}
