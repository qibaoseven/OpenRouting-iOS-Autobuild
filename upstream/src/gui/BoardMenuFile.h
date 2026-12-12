#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardMenuFile : public QMenu {
public:
    static gui::BoardMenuFile* get_instance(gui::BoardFrame* p_board_frame, bool p_session_file_option);
    BoardMenuFile(gui::BoardFrame* p_board_frame, bool p_session_file_option);
    virtual void saveAction();
    virtual void saveAsAction();
    virtual void quitAction();
    virtual void saveDefaultsAction();
    gui::BoardFrame* board_frame = nullptr;
    bool session_file_option = false;
    java::util::ResourceBundle resources{};
    BoardMenuFile() = default;
    virtual ~BoardMenuFile() = default;
};
}
