#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardToolbar : public QToolBar {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777214LL;
    BoardToolbar(gui::BoardFrame* p_board_frame);
    virtual void highlight_selected_button();
    virtual void highLightAutoroute();
    gui::BoardFrame* board_frame = nullptr;
    QToolButton* autoroutingButton = nullptr;
    QToolButton* selectButton = nullptr;
    QToolButton* routingButton = nullptr;
    QToolButton* dragButton = nullptr;
    QActionGroup* mode_group = nullptr;
    QLineEdit* unit_factor_field = nullptr;
    QComboBox* unit_combo_box = nullptr;
    BoardToolbar() = default;
    virtual ~BoardToolbar() = default;
};
}
