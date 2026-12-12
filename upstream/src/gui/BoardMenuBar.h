#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuBar : public QMenuBar {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777254LL;
    static gui::BoardMenuBar* get_instance(gui::BoardFrame* p_board_frame, bool p_session_file_option);
    gui::BoardMenuFile* file_menu = nullptr;
    explicit BoardMenuBar(QWidget* parent = nullptr) : QMenuBar(parent) {}
    virtual ~BoardMenuBar() = default;
};
}
