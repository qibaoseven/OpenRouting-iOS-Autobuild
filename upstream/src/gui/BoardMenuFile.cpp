#include "gui/BoardMenuFile.h"
#include "gui/fr_package.h"

namespace gui {

BoardMenuFile::BoardMenuFile(gui::BoardFrame* p_board_frame, bool p_session_file_option)
{
    session_file_option = p_session_file_option;
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardMenuFile", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("file")));
    add_action(this, resources.getString(QStringLiteral("save")), resources.getString(QStringLiteral("save_tooltip")),
               [this]() { saveAction(); }, gui_icon("filesave.png"));
    add_action(this, resources.getString(QStringLiteral("save_as")), resources.getString(QStringLiteral("save_as_tooltip")),
               [this]() { saveAsAction(); }, gui_icon("filesaveas.png"));
    add_action(this, resources.getString(QStringLiteral("settings")), resources.getString(QStringLiteral("settings_tooltip")),
               [this]() { saveDefaultsAction(); });
    auto* exportMenu = addMenu(resources.getString(QStringLiteral("export")));
    add_action(exportMenu, resources.getString(QStringLiteral("session_file")),
               resources.getString(QStringLiteral("session_file_tooltip")),
               [this]() { board_frame->design_file->write_specctra_session_file(board_frame); });
    add_action(exportMenu, resources.getString(QStringLiteral("eagle_script")),
               resources.getString(QStringLiteral("eagle_script_tooltip")),
               [this]() { board_frame->design_file->update_eagle(board_frame); });
    add_action(this, resources.getString(QStringLiteral("quit")), resources.getString(QStringLiteral("quit_tooltip")),
               [this]() { quitAction(); }, gui_icon("exiticon.png"));
}

gui::BoardMenuFile* BoardMenuFile::get_instance(gui::BoardFrame* p_board_frame, bool p_session_file_option)
{
    return new BoardMenuFile(p_board_frame, p_session_file_option);
}

void BoardMenuFile::saveAction()
{
    bool save_ok = board_frame->save();
    board_frame->board_panel->board_handling->close_files();
    if (save_ok)
        board_frame->screen_messages->set_status_message(resources.getString(QStringLiteral("save_message")));
}

void BoardMenuFile::saveAsAction()
{
    if (board_frame->design_file)
        board_frame->design_file->save_as_dialog(board_frame, board_frame);
}

void BoardMenuFile::quitAction()
{
    if (board_frame->routing_blocks_gui())
        return;
    if (session_file_option)
        board_frame->design_file->write_specctra_session_file(board_frame);
    board_frame->dispose();
}

void BoardMenuFile::saveDefaultsAction()
{
    java::io::OutputStream* output_stream = nullptr;
    java::io::File* defaults_file = new java::io::File(board_frame->design_file->get_parent(), BoardFrame::GUI_DEFAULTS_FILE_NAME);
    if (defaults_file->exists()) {
        java::io::File* defaults_file_backup = new java::io::File(board_frame->design_file->get_parent(), BoardFrame::GUI_DEFAULTS_FILE_BACKUP_NAME);
        if (defaults_file_backup->exists())
            defaults_file_backup->delete_();
        defaults_file->renameTo(defaults_file_backup);
    }
    try {
        output_stream = new java::io::FileOutputStream(defaults_file);
    } catch (java::lang::Exception*) {
        output_stream = nullptr;
    }
    bool write_ok = output_stream && GUIDefaultsFile::write(board_frame, board_frame->board_panel->board_handling, output_stream);
    board_frame->screen_messages->set_status_message(resources.getString(write_ok ? QStringLiteral("message_17") : QStringLiteral("message_18")));
}

}
