#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class DesignFile : public virtual java::lang::Object {
public:
    static java::Array<QString> all_file_extensions;
    static java::Array<QString> text_file_extensions;
    static QString binary_file_extension;
    static gui::DesignFile* get_instance(QString p_design_file_name);
    static gui::DesignFile* open_dialog(QString p_design_dir_name);
    DesignFile(java::io::File* p_design_file, QString p_last_dir = QString());
    virtual java::io::InputStream* get_input_stream();
    virtual QString get_name();
    virtual void save_as_dialog(QWidget* p_parent, gui::BoardFrame* p_board_frame);
    virtual bool write_specctra_session_file(gui::BoardFrame* p_board_frame);
    virtual bool write_rules_file(QString p_design_name, interactive::BoardHandling* p_board_handling);
    static bool read_rules_file(QString p_design_name, QString p_parent_name, interactive::BoardHandling* p_board_handling, QString p_confirm_message);
    virtual void update_eagle(gui::BoardFrame* p_board_frame);
    virtual java::io::File* get_output_file();
    virtual java::io::File* get_input_file();
    virtual QString get_parent();
    virtual java::io::File* get_parent_file();
    virtual bool is_created_from_text_file();
    java::io::File* output_file = nullptr;
    java::io::File* input_file = nullptr;
    QString last_dir{};
    static QString RULES_FILE_EXTENSION;
    DesignFile() = default;
    virtual ~DesignFile() = default;
};
}
