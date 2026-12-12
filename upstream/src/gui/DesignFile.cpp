#include "gui/DesignFile.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"
#include "designformats/specctra/RulesFile.h"
#include <QtCore/QFileInfo>

namespace gui {
java::Array<QString> DesignFile::all_file_extensions({QString::fromUtf8("\x62\x69\x6e", 3), QString::fromUtf8("\x64\x73\x6e", 3)});

java::Array<QString> DesignFile::text_file_extensions({QString::fromUtf8("\x64\x73\x6e", 3)});

QString DesignFile::binary_file_extension = QString::fromUtf8("\x62\x69\x6e", 3);

QString DesignFile::RULES_FILE_EXTENSION = QString::fromUtf8("\x2e\x72\x75\x6c\x65\x73", 6);

DesignFile::DesignFile(java::io::File* p_design_file, QString p_last_dir) {
    last_dir = p_last_dir;
    input_file = p_design_file;
    output_file = p_design_file;
    if (p_design_file) {
        QString file_name = p_design_file->getName();
        java::Array<QString> name_parts = java::lang::str_split(file_name, QString::fromUtf8("."));
        if (name_parts[(name_parts.length - 1)].compare(binary_file_extension, Qt::CaseInsensitive) != 0) {
            QString binfile_name = name_parts[0] + QLatin1Char('.') + binary_file_extension;
            output_file = new java::io::File(p_design_file->getParent(), binfile_name);
        }
        last_dir = p_design_file->getParent();
    }
}

gui::DesignFile* DesignFile::get_instance(QString p_design_file_name) {
    if (p_design_file_name.isNull())
        return nullptr;
    return new DesignFile(new java::io::File(p_design_file_name));
}

gui::DesignFile* DesignFile::open_dialog(QString p_design_dir_name) {
    const QString filename = QFileDialog::getOpenFileName(nullptr, QString(), p_design_dir_name,
                                                           QStringLiteral("Design files (*.bin *.dsn)"));
    if (filename.isEmpty())
        return nullptr;
    return new DesignFile(new java::io::File(filename), QFileInfo(filename).absolutePath());
}

java::io::InputStream* DesignFile::get_input_stream() {
    java::io::InputStream* result = nullptr;
    if (java::fr_eq(this->input_file, nullptr)) {
        return nullptr;
    }
    try {
    (java::fr_assign(result, new java::io::FileInputStream(this->input_file)));
    } catch (java::lang::Exception* e) {
    (java::fr_assign(result, nullptr));
    }
    return java::narrow<java::io::InputStream*>(result);
}

QString DesignFile::get_name() {
    QString result;
    if ((!java::fr_eq(this->input_file, nullptr))) {
        (java::fr_assign(result, this->input_file->getName()));
    } else {
        (java::fr_assign(result, nullptr));
    }
    return result;
}

void DesignFile::save_as_dialog(QWidget* p_parent, gui::BoardFrame* p_board_frame) {
    if (p_board_frame != nullptr && p_board_frame->routing_blocks_gui())
        return;
    java::util::ResourceBundle resources = bundle("gui.resources.BoardMenuFile", p_board_frame->get_locale());
    java::Array<QString> file_name_parts = java::lang::str_split(get_name(), QString::fromUtf8("."), 2);
    QString design_name = file_name_parts[0];
    QString start_dir = last_dir;
    if (start_dir.isEmpty() && output_file)
        start_dir = output_file->getParent();
    const QString filename = QFileDialog::getSaveFileName(p_parent, QString(), start_dir,
                                                           QStringLiteral("Design files (*.bin *.dsn)"));
    if (filename.isEmpty()) {
        p_board_frame->screen_messages->set_status_message(resources.getString(QStringLiteral("message_1")));
        return;
    }
    last_dir = QFileInfo(filename).absolutePath();
    java::io::File* new_file = new java::io::File(filename);
    QString new_file_name = new_file->getName();
    java::Array<QString> new_name_parts = java::lang::str_split(new_file_name, QString::fromUtf8("\x5c\x2e", 2));
    QString found_file_extension = new_name_parts[(new_name_parts.length - 1)];
    if (java::fr_eq(found_file_extension.compare(this->binary_file_extension, Qt::CaseInsensitive), 0)) {
        p_board_frame->screen_messages->set_status_message(((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x32", 9)) + QString::fromUtf8("\x20", 1)) + new_file->getName()));
        (java::fr_assign(this->output_file, new_file));
        p_board_frame->save();
    } else {
        if ((!java::fr_eq(found_file_extension.compare(QString::fromUtf8("\x64\x73\x6e", 3), Qt::CaseInsensitive), 0))) {
            p_board_frame->screen_messages->set_status_message(resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x33", 9)));
            return;
        }
        java::io::OutputStream* output_stream = nullptr;
        try {
        (java::fr_assign(output_stream, new java::io::FileOutputStream(new_file)));
        } catch (java::lang::Exception* e) {
        (java::fr_assign(output_stream, nullptr));
        }
        if (p_board_frame->board_panel->board_handling->export_to_dsn_file(java::narrow<java::io::OutputStream*>(output_stream), design_name, java::fr_num(false))) {
            p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x34", 9)) + QString::fromUtf8("\x20", 1)) + new_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x35", 9))));
        } else {
            p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x36", 9)) + QString::fromUtf8("\x20", 1)) + new_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x37", 9))));
        }
    }
}

bool DesignFile::write_specctra_session_file(gui::BoardFrame* p_board_frame) {
    if (p_board_frame != nullptr && p_board_frame->routing_blocks_gui())
        return java::fr_num(false);
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x42\x6f\x61\x72\x64\x4d\x65\x6e\x75\x46\x69\x6c\x65", 27), p_board_frame->get_locale());
    QString design_file_name = this->get_name();
    java::Array<QString> file_name_parts = java::lang::str_split(design_file_name, QString::fromUtf8("\x5c\x2e", 2), 2);
    QString design_name = file_name_parts[0];
    QString output_file_name = (design_name + QString::fromUtf8("\x2e\x73\x65\x73", 4));
    java::io::File* curr_output_file = java::narrow<java::io::File*>(new java::io::File(this->get_parent(), output_file_name));
    java::io::OutputStream* output_stream = nullptr;
    try {
    (java::fr_assign(output_stream, new java::io::FileOutputStream(curr_output_file)));
    } catch (java::lang::Exception* e) {
    (java::fr_assign(output_stream, nullptr));
    }
    if (p_board_frame->board_panel->board_handling->export_specctra_session_file(design_file_name, java::narrow<java::io::OutputStream*>(output_stream))) {
        p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x31", 10)) + QString::fromUtf8("\x20", 1)) + output_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x32", 10))));
    } else {
        p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x33", 10)) + QString::fromUtf8("\x20", 1)) + output_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x37", 9))));
        return java::fr_num(false);
    }
    if (gui::WindowMessage::confirm(resources.getString(QString::fromUtf8("\x63\x6f\x6e\x66\x69\x72\x6d", 7)))) {
        return java::fr_num(this->write_rules_file(design_name, java::narrow<interactive::BoardHandling*>(p_board_frame->board_panel->board_handling)));
    }
    return java::fr_num(true);
}

bool DesignFile::write_rules_file(QString p_design_name, interactive::BoardHandling* p_board_handling) {
    QString rules_file_name = (p_design_name + this->RULES_FILE_EXTENSION);
    java::io::OutputStream* output_stream = nullptr;
    java::io::File* rules_file = java::narrow<java::io::File*>(new java::io::File(this->get_parent(), rules_file_name));
    try {
    (java::fr_assign(output_stream, new java::io::FileOutputStream(rules_file)));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x72\x65\x61\x74\x65\x20\x72\x75\x6c\x65\x73\x20\x66\x69\x6c\x65", 27));
    return java::fr_num(false);
    }
    designformats::specctra::RulesFile::write(p_board_handling, output_stream, p_design_name);
    return java::fr_num(true);
}

bool DesignFile::read_rules_file(QString p_design_name, QString p_parent_name, interactive::BoardHandling* p_board_handling, QString p_confirm_message) {
    bool result = java::fr_num(true);
    QString rule_file_name = (p_design_name + QString::fromUtf8("\x2e\x72\x75\x6c\x65\x73", 6));
    bool dsn_file_generated_by_host = java::fr_num(p_board_handling->get_routing_board()->communication->specctra_parser_info->dsn_file_generated_by_host);
    try {
    java::io::File* rules_file = java::narrow<java::io::File*>(new java::io::File(p_parent_name, rule_file_name));
    java::io::InputStream* input_stream = java::narrow<java::io::InputStream*>(new java::io::FileInputStream(rules_file));
    if (((!java::fr_eq(input_stream, nullptr)) && dsn_file_generated_by_host)) {
        (java::fr_assign(result, designformats::specctra::RulesFile::read(input_stream, p_design_name, p_board_handling)));
    } else {
        (java::fr_assign(result, false));
    }
    try {
    if ((!java::fr_eq(input_stream, nullptr))) {
        input_stream->close();
    }
    rules_file->delete_();
    } catch (java::io::IOException* e) {
    (java::fr_assign(result, false));
    }
    } catch (java::io::FileNotFoundException* e) {
    (java::fr_assign(result, false));
    }
    return java::fr_num(result);
}

void DesignFile::update_eagle(gui::BoardFrame* p_board_frame) {
    if (p_board_frame != nullptr && p_board_frame->routing_blocks_gui())
        return;
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x42\x6f\x61\x72\x64\x4d\x65\x6e\x75\x46\x69\x6c\x65", 27), p_board_frame->get_locale());
    QString design_file_name = this->get_name();
    java::io::ByteArrayOutputStream* session_output_stream = java::narrow<java::io::ByteArrayOutputStream*>(new java::io::ByteArrayOutputStream());
    if (!p_board_frame->board_panel->board_handling->export_specctra_session_file(design_file_name, java::narrow<java::io::OutputStream*>(session_output_stream))) {
        return;
    }
    java::io::InputStream* input_stream = java::narrow<java::io::InputStream*>(new java::io::ByteArrayInputStream(session_output_stream->toByteArray()));
    java::Array<QString> file_name_parts = java::lang::str_split(design_file_name, QString::fromUtf8("\x5c\x2e", 2), 2);
    QString design_name = file_name_parts[0];
    QString output_file_name = (design_name + QString::fromUtf8("\x2e\x73\x63\x72", 4));
    java::io::File* curr_output_file = java::narrow<java::io::File*>(new java::io::File(this->get_parent(), output_file_name));
    java::io::OutputStream* output_stream = nullptr;
    try {
    (java::fr_assign(output_stream, new java::io::FileOutputStream(curr_output_file)));
    } catch (java::lang::Exception* e) {
    (java::fr_assign(output_stream, nullptr));
    }
    if (p_board_frame->board_panel->board_handling->export_eagle_session_file(java::narrow<java::io::InputStream*>(input_stream), java::narrow<java::io::OutputStream*>(output_stream))) {
        p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x34", 10)) + QString::fromUtf8("\x20", 1)) + output_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x35", 10))));
    } else {
        p_board_frame->screen_messages->set_status_message(((((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31\x36", 10)) + QString::fromUtf8("\x20", 1)) + output_file_name) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x37", 9))));
    }
    if (gui::WindowMessage::confirm(resources.getString(QString::fromUtf8("\x63\x6f\x6e\x66\x69\x72\x6d", 7)))) {
        this->write_rules_file(design_name, java::narrow<interactive::BoardHandling*>(p_board_frame->board_panel->board_handling));
    }
}

java::io::File* DesignFile::get_output_file() {
    return java::narrow<java::io::File*>(this->output_file);
}

java::io::File* DesignFile::get_input_file() {
    return java::narrow<java::io::File*>(this->input_file);
}

QString DesignFile::get_parent() {
    if ((!java::fr_eq(this->input_file, nullptr))) {
        return input_file->getParent();
    }
    return QString();
}

java::io::File* DesignFile::get_parent_file() {
    if ((!java::fr_eq(this->input_file, nullptr))) {
        return java::narrow<java::io::File*>(input_file->getParentFile());
    }
    return nullptr;
}

bool DesignFile::is_created_from_text_file() {
    return java::fr_num((!java::fr_eq(this->input_file, this->output_file)));
}
}
