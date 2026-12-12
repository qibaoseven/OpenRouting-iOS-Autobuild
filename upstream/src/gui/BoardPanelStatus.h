#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardPanelStatus : public QWidget {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777255LL;
    BoardPanelStatus(java::util::Locale p_locale);
    QLabel* status_message = nullptr;
    QLabel* add_message = nullptr;
    QLabel* current_layer = nullptr;
    QLabel* mouse_position = nullptr;
    BoardPanelStatus() = default;
    virtual ~BoardPanelStatus() = default;
};
}
