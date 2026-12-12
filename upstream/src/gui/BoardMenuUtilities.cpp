#include "gui/BoardMenuUtilities.h"
#include "gui/fr_package.h"

namespace gui {
BoardMenuUtilities::BoardMenuUtilities(gui::BoardFrame* p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuUtilities", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("Utilities")));
    attach_submenu(this, BoardMenuDisplay::get_instance(p_board_frame));
    attach_submenu(this, BoardMenuParameter::get_instance(p_board_frame));
    attach_submenu(this, BoardMenuRules::get_instance(p_board_frame));
    attach_submenu(this, BoardMenuInfo::get_instance(p_board_frame));
    auto* logfileMenu = addMenu(resources.getString(QStringLiteral("logfile")));
    add_action(logfileMenu, resources.getString(QStringLiteral("generate_logfile")),
               resources.getString(QStringLiteral("generate_logfile_tooltip")),
               [this]() { write_logfile_action(); });
    add_action(logfileMenu, resources.getString(QStringLiteral("replay_logfile")),
               resources.getString(QStringLiteral("replay_logfile_tooltip")),
               [this]() { read_logfile_action(); });
    add_action(this, resources.getString(QStringLiteral("snapshots")),
               resources.getString(QStringLiteral("snapshots_tooltip")),
               [this]() {
                   if (board_frame->snapshot_window)
                       board_frame->snapshot_window->setVisible(true);
               });
}

gui::BoardMenuUtilities* BoardMenuUtilities::get_instance(gui::BoardFrame* p_board_frame)
{
    return new BoardMenuUtilities(p_board_frame);
}

void BoardMenuUtilities::write_logfile_action()
{
    QString dir;
    if (board_frame->design_file && board_frame->design_file->get_parent_file())
        dir = board_frame->design_file->get_parent_file()->getPath();
    const QString filename = QFileDialog::getSaveFileName(board_frame, QString(), dir, QStringLiteral("Log files (*.log)"));
    if (filename.isEmpty()) {
        board_frame->screen_messages->set_status_message(resources.getString(QStringLiteral("message_8")));
    } else {
        board_frame->screen_messages->set_status_message(resources.getString(QStringLiteral("message_9")));
        board_frame->board_panel->board_handling->start_logfile(new java::io::File(filename));
    }
}

void BoardMenuUtilities::read_logfile_action()
{
    QString dir;
    if (board_frame->design_file && board_frame->design_file->get_parent_file())
        dir = board_frame->design_file->get_parent_file()->getPath();
    const QString filename = QFileDialog::getOpenFileName(board_frame, QString(), dir, QStringLiteral("Log files (*.log)"));
    if (filename.isEmpty()) {
        board_frame->screen_messages->set_status_message(resources.getString(QStringLiteral("message_10")));
        return;
    }
    java::io::InputStream* input_stream = nullptr;
    try {
        input_stream = new java::io::FileInputStream(filename);
    } catch (java::io::FileNotFoundException*) {
        return;
    }
    board_frame->read_logfile(input_stream);
}
}
