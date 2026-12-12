#include "gui/GUIDefaultsFile.h"
#include "gui/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "board/ItemSelectionFilter.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "datastructures/IndentFileWriter.h"
#include "interactive/BoardHandling.h"
#include "interactive/SnapShot.h"
#include "interactive/SnapShot.h"

namespace gui {
GUIDefaultsFile::GUIDefaultsFile(gui::BoardFrame* p_board_frame, interactive::BoardHandling* p_board_handling, gui::GUIDefaultsScanner* p_scanner, datastructures::IndentFileWriter* p_output_file) {
    (java::fr_assign(this->board_frame, p_board_frame));
    (java::fr_assign(this->board_handling, p_board_handling));
    (java::fr_assign(this->scanner, p_scanner));
    (java::fr_assign(this->out_file, p_output_file));
}

bool GUIDefaultsFile::write(gui::BoardFrame* p_board_frame, interactive::BoardHandling* p_board_handling, java::io::OutputStream* p_output_stream) {
    if (java::fr_eq(p_output_stream, nullptr)) {
        return java::fr_num(false);
    }
    datastructures::IndentFileWriter* output_file = java::narrow<datastructures::IndentFileWriter*>(new datastructures::IndentFileWriter(p_output_stream));
    gui::GUIDefaultsFile* result = java::narrow<gui::GUIDefaultsFile*>(new gui::GUIDefaultsFile(p_board_frame, p_board_handling, nullptr, output_file));
    try {
    result->write_defaults_scope();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x64\x65\x66\x61\x75\x6c\x74\x73\x20\x66\x69\x6c\x65", 29));
    return java::fr_num(false);
    }
    try {
    output_file->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x64\x65\x66\x61\x75\x6c\x74\x73\x20\x66\x69\x6c\x65", 29));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read(gui::BoardFrame* p_board_frame, interactive::BoardHandling* p_board_handling, java::io::InputStream* p_input_stream) {
    if (java::fr_eq(p_input_stream, nullptr)) {
        return java::fr_num(false);
    }
    gui::GUIDefaultsScanner* scanner = java::narrow<gui::GUIDefaultsScanner*>(new gui::GUIDefaultsScanner(p_input_stream));
    gui::GUIDefaultsFile* new_instance = java::narrow<gui::GUIDefaultsFile*>(new gui::GUIDefaultsFile(p_board_frame, p_board_handling, scanner, nullptr));
    bool result = java::fr_num(true);
    try {
    (java::fr_assign(result, new_instance->read_defaults_scope()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x64\x65\x66\x61\x75\x6c\x74\x73\x20\x66\x69\x6c\x65", 28));
    (java::fr_assign(result, false));
    } catch (java::lang::Exception* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x64\x65\x66\x61\x75\x6c\x74\x73\x20\x66\x69\x6c\x65", 28));
    (java::fr_assign(result, false));
    } catch (java::lang::Error* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x64\x65\x66\x61\x75\x6c\x74\x73\x20\x66\x69\x6c\x65", 28));
    (java::fr_assign(result, false));
    }
    return java::fr_num(result);
}

void GUIDefaultsFile::write_defaults_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x67\x75\x69\x5f\x64\x65\x66\x61\x75\x6c\x74\x73", 12));
    this->write_windows_scope();
    this->write_colors_scope();
    this->write_parameter_scope();
    out_file->end_scope();
}

bool GUIDefaultsFile::read_defaults_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET))) {
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::GUI_DEFAULTS))) {
        return java::fr_num(false);
    }
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(true);
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::COLORS)) {
                if (!this->read_colors_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::WINDOWS_KEYWORD)) {
                if (!this->read_windows_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PARAMETER)) {
                if (!this->read_parameter_scope()) {
                    return java::fr_num(false);
                }
            } else {
                this->skip_scope(java::narrow<gui::GUIDefaultsScanner*>(this->scanner));
            }
        }
    }
    this->board_frame->refresh_windows();
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_windows_scope() {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET)) {
            if (!(java::narrow<gui::GUIDefaultsFile_Keyword*>(next_token) != nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x77\x69\x6e\x64\x6f\x77\x73\x3a\x20\x4b\x65\x79\x77\x6f\x72\x64\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
                return java::fr_num(false);
            }
            if (!this->read_frame_scope(java::narrow<gui::GUIDefaultsFile_Keyword*>(java::narrow<gui::GUIDefaultsFile_Keyword*>(next_token)))) {
                return java::fr_num(false);
            }
        }
    }
    return java::fr_num(true);
}

void GUIDefaultsFile::write_windows_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x77\x69\x6e\x64\x6f\x77\x73", 7));
    this->write_frame_scope(this->board_frame, QStringLiteral("board_frame"));
    this->write_frame_scope(this->board_frame->color_manager, QStringLiteral("color_manager"));
    this->write_frame_scope(this->board_frame->layer_visibility_window, QStringLiteral("layer_visibility"));
    this->write_frame_scope(this->board_frame->object_visibility_window, QStringLiteral("object_visibility"));
    this->write_frame_scope(this->board_frame->display_misc_window, QStringLiteral("display_miscellanious"));
    this->write_frame_scope(this->board_frame->snapshot_window, QStringLiteral("snapshots"));
    this->write_frame_scope(this->board_frame->select_parameter_window, QStringLiteral("select_parameter"));
    this->write_frame_scope(this->board_frame->route_parameter_window, QStringLiteral("route_parameter"));
    this->write_frame_scope(this->board_frame->route_parameter_window->manual_rule_window, QStringLiteral("manual_rules"));
    this->write_frame_scope(this->board_frame->route_parameter_window->detail_window, QStringLiteral("route_details"));
    this->write_frame_scope(this->board_frame->move_parameter_window, QStringLiteral("move_parameter"));
    this->write_frame_scope(this->board_frame->clearance_matrix_window, QStringLiteral("clearance_matrix"));
    this->write_frame_scope(this->board_frame->via_window, QStringLiteral("via_rules"));
    this->write_frame_scope(this->board_frame->edit_vias_window, QStringLiteral("edit_vias"));
    this->write_frame_scope(this->board_frame->edit_net_rules_window, QStringLiteral("edit_net_rules"));
    this->write_frame_scope(this->board_frame->assign_net_classes_window, QStringLiteral("assign_net_rules"));
    this->write_frame_scope(this->board_frame->padstacks_window, QStringLiteral("padstack_info"));
    this->write_frame_scope(this->board_frame->packages_window, QStringLiteral("package_info"));
    this->write_frame_scope(this->board_frame->components_window, QStringLiteral("component_info"));
    this->write_frame_scope(this->board_frame->net_info_window, QStringLiteral("net_info"));
    this->write_frame_scope(this->board_frame->incompletes_window, QStringLiteral("incompletes_info"));
    this->write_frame_scope(this->board_frame->clearance_violations_window, QStringLiteral("violations_info"));
    out_file->end_scope();
}

bool GUIDefaultsFile::read_frame_scope(gui::GUIDefaultsFile_Keyword* p_frame) {
    bool is_visible;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VISIBLE)) {
        (java::fr_assign(is_visible, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::NOT_VISIBLE)) {
        (java::fr_assign(is_visible, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x72\x61\x6d\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x76\x69\x73\x69\x62\x6c\x65\x20\x6f\x72\x20\x6e\x6f\x74\x5f\x76\x69\x73\x69\x62\x6c\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 65));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x72\x61\x6d\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6f\x70\x65\x6e\x5f\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 55));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::BOUNDS))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x72\x61\x6d\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x62\x6f\x75\x6e\x64\x73\x20\x65\x78\x70\x65\x63\x74\x65\x64", 49));
        return java::fr_num(false);
    }
    java::awt::Rectangle bounds = this->read_rectangle();
    if (java::fr_eq(bounds, nullptr)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(next_token, this->scanner->next_token()));
        if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
            java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x72\x61\x6d\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 58));
            return java::fr_num(false);
        }
    }
    QWidget* curr_frame = nullptr;
    if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::BOARD_FRAME)) {
        (java::fr_assign(curr_frame, this->board_frame));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::COLOR_MANAGER)) {
        (java::fr_assign(curr_frame, this->board_frame->color_manager));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::OBJECT_VISIBILITY)) {
        (java::fr_assign(curr_frame, this->board_frame->object_visibility_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::LAYER_VISIBILITY)) {
        (java::fr_assign(curr_frame, this->board_frame->layer_visibility_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::DISPLAY_MISCELLANIOUS)) {
        (java::fr_assign(curr_frame, this->board_frame->display_misc_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::SNAPSHOTS)) {
        (java::fr_assign(curr_frame, this->board_frame->snapshot_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::SELECT_PARAMETER)) {
        (java::fr_assign(curr_frame, this->board_frame->select_parameter_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::ROUTE_PARAMETER)) {
        (java::fr_assign(curr_frame, this->board_frame->route_parameter_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::MANUAL_RULES)) {
        (java::fr_assign(curr_frame, this->board_frame->route_parameter_window->manual_rule_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::ROUTE_DETAILS)) {
        (java::fr_assign(curr_frame, this->board_frame->route_parameter_window->detail_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::MOVE_PARAMETER)) {
        (java::fr_assign(curr_frame, this->board_frame->move_parameter_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::CLEARANCE_MATRIX)) {
        (java::fr_assign(curr_frame, this->board_frame->clearance_matrix_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::VIA_RULES)) {
        (java::fr_assign(curr_frame, this->board_frame->via_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::EDIT_VIAS)) {
        (java::fr_assign(curr_frame, this->board_frame->edit_vias_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::EDIT_NET_RULES)) {
        (java::fr_assign(curr_frame, this->board_frame->edit_net_rules_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::ASSIGN_NET_RULES)) {
        (java::fr_assign(curr_frame, this->board_frame->assign_net_classes_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::PADSTACK_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->padstacks_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::PACKAGE_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->packages_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::COMPONENT_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->components_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::NET_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->net_info_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::INCOMPLETES_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->incompletes_window));
    } else     if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::VIOLATIONS_INFO)) {
        (java::fr_assign(curr_frame, this->board_frame->clearance_violations_window));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x72\x61\x6d\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x6b\x6e\x6f\x77\x6e\x20\x66\x72\x61\x6d\x65", 47));
        return java::fr_num(false);
    }
    curr_frame->setVisible(is_visible);
    if (java::fr_eq(p_frame, gui::GUIDefaultsFile_Keyword::BOARD_FRAME)) {
        curr_frame->setGeometry(bounds);
    } else {
        curr_frame->move(bounds.x(), bounds.y());
    }
    return java::fr_num(true);
}

java::awt::Rectangle GUIDefaultsFile::read_rectangle() {
    java::Array<int32_t> coor = java::Array<int32_t>(4);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
        if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65\x3a\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
            return nullptr;
        }
        (java::fr_assign(coor[i], java::narrow<java::lang::Integer*>(next_token)));
    }
    return java::awt::Rectangle(coor[0], coor[1], coor[2], coor[3]);
}

void GUIDefaultsFile::write_frame_scope(QWidget* p_frame, QString p_frame_name) {
    out_file->start_scope();
    out_file->write(p_frame_name);
    out_file->new_line();
    if (p_frame != nullptr && p_frame->isVisible()) {
        out_file->write(QStringLiteral("visible"));
    } else {
        out_file->write(QStringLiteral("not_visible"));
    }
    this->write_bounds(p_frame ? java::awt::Rectangle(p_frame->geometry())
                               : java::awt::Rectangle(0, 0, 0, 0));
    out_file->end_scope();
}

void GUIDefaultsFile::write_bounds(java::awt::Rectangle p_bounds) {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x62\x6f\x75\x6e\x64\x73", 6));
    out_file->new_line();
    java::lang::Integer* x = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(p_bounds.getX())));
    out_file->write(x->toString());
    java::lang::Integer* y = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(p_bounds.getY())));
    out_file->write(QString::fromUtf8("\x20", 1));
    out_file->write(y->toString());
    java::lang::Integer* width = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(p_bounds.getWidth())));
    out_file->write(QString::fromUtf8("\x20", 1));
    out_file->write(width->toString());
    java::lang::Integer* height = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(p_bounds.getHeight())));
    out_file->write(QString::fromUtf8("\x20", 1));
    out_file->write(height->toString());
    out_file->end_scope();
}

bool GUIDefaultsFile::read_colors_scope() {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::BACKGROUND)) {
                if (!this->read_background_color()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CONDUCTION)) {
                if (!this->read_conduction_colors()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::HILIGHT)) {
                if (!this->read_hilight_color()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::INCOMPLETES)) {
                if (!this->read_incompletes_color()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::KEEPOUT)) {
                if (!this->read_keepout_colors()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OUTLINE)) {
                if (!this->read_outline_color()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::COMPONENT_FRONT)) {
                if (!this->read_component_color(java::fr_num(true))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::COMPONENT_BACK)) {
                if (!this->read_component_color(java::fr_num(false))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::LENGTH_MATCHING)) {
                if (!this->read_length_matching_color()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PINS)) {
                if (!this->read_pin_colors()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::TRACES)) {
                if (!this->read_trace_colors(java::fr_num(false))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::FIXED_TRACES)) {
                if (!this->read_trace_colors(java::fr_num(true))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIA_KEEPOUT)) {
                if (!this->read_via_keepout_colors()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIAS)) {
                if (!this->read_via_colors(java::fr_num(false))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::FIXED_VIAS)) {
                if (!this->read_via_colors(java::fr_num(true))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIOLATIONS)) {
                if (!this->read_violations_color()) {
                    return java::fr_num(false);
                }
            } else {
                this->skip_scope(java::narrow<gui::GUIDefaultsScanner*>(this->scanner));
            }
        }
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_trace_colors(bool p_fixed) {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_trace_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_trace_colors(curr_colors, java::fr_num(p_fixed));
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_via_colors(bool p_fixed) {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_via_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_via_colors(curr_colors, java::fr_num(p_fixed));
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_pin_colors() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_pin_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_pin_colors(curr_colors);
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_conduction_colors() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_conduction_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_conduction_colors(curr_colors);
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_keepout_colors() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_obstacle_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_keepout_colors(curr_colors);
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_via_keepout_colors() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_via_obstacle_color_intensity(java::fr_num(intensity));
    java::Array<java::awt::Color> curr_colors = this->read_color_array();
    if ((java::fr_cmp(curr_colors.length, 1) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->item_color_table->set_via_keepout_colors(curr_colors);
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_background_color() {
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_background_color(java::fr_deref(curr_color));
    this->board_frame->set_board_background(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x62\x61\x63\x6b\x67\x72\x6f\x75\x6e\x64\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 63));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_hilight_color() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_hilight_color_intensity(java::fr_num(intensity));
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_hilight_color(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x68\x69\x67\x6c\x69\x67\x68\x74\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_incompletes_color() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_incomplete_color_intensity(java::fr_num(intensity));
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_incomplete_color(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 64));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_length_matching_color() {
    double intensity = java::fr_num(this->read_color_intensity());
    if ((java::fr_cmp(intensity, 0) < 0)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_length_matching_area_color_intensity(java::fr_num(intensity));
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_length_matching_area_color(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x6d\x61\x74\x63\x68\x69\x6e\x67\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 68));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_violations_color() {
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_violations_color(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 63));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_outline_color() {
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_outline_color(java::fr_deref(curr_color));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x6f\x75\x74\x6c\x69\x6e\x65\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 60));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_component_color(bool p_front) {
    java::awt::Color curr_color = this->read_color();
    if (java::fr_eq(curr_color, nullptr)) {
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->other_color_table->set_component_color(java::fr_deref(curr_color), java::fr_num(p_front));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 62));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

double GUIDefaultsFile::read_color_intensity() {
    double result;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(result, java::narrow<java::lang::Double*>(next_token)));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(result, java::narrow<java::lang::Integer*>(next_token)));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6c\x6f\x72\x5f\x69\x6e\x74\x65\x6e\x73\x69\x74\x79\x3a\x20\x4e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
        (java::fr_assign(result, -1));
    }
    return java::fr_num(result);
}

java::awt::Color GUIDefaultsFile::read_color() {
    java::Array<int32_t> rgb_color_arr = java::Array<int32_t>(3);
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
        if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
                java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6c\x6f\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 52));
            }
            return nullptr;
        }
        (java::fr_assign(rgb_color_arr[i], java::narrow<java::lang::Integer*>(next_token)));
    }
    return java::awt::Color(rgb_color_arr[0], rgb_color_arr[1], rgb_color_arr[2]);
}

java::Array<java::awt::Color> GUIDefaultsFile::read_color_array() {
    java::util::Collection<java::awt::Color>* color_list = java::narrow<java::util::Collection<java::awt::Color>*>(new java::util::LinkedList<java::awt::Color>());
    for (; ; ) {
        java::awt::Color curr_color = this->read_color();
        if (java::fr_eq(curr_color, nullptr)) {
            break;
        }
        color_list->add(curr_color);
    }
    java::Array<java::awt::Color> result = java::Array<java::awt::Color>(color_list->size());
    java::util::Iterator<java::awt::Color>* it = java::narrow<java::util::Iterator<java::awt::Color>*>(color_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], it->next()));
    }
    return result;
}

void GUIDefaultsFile::write_colors_scope() {
    boardgraphics::GraphicsContext* graphics_context = java::narrow<boardgraphics::GraphicsContext*>(this->board_handling->graphics_context);
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x63\x6f\x6c\x6f\x72\x73", 6));
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x62\x61\x63\x6b\x67\x72\x6f\x75\x6e\x64", 10));
    this->write_color_scope(java::fr_deref(graphics_context->get_background_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x68\x69\x6c\x69\x67\x68\x74", 7));
    this->write_color_intensity(java::fr_num(graphics_context->get_hilight_color_intensity()));
    this->write_color_scope(java::fr_deref(graphics_context->get_hilight_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73", 11));
    this->write_color_intensity(java::fr_num(graphics_context->get_incomplete_color_intensity()));
    this->write_color_scope(java::fr_deref(graphics_context->get_incomplete_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x6f\x75\x74\x6c\x69\x6e\x65", 7));
    this->write_color_scope(java::fr_deref(graphics_context->get_outline_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x66\x72\x6f\x6e\x74", 15));
    this->write_color_scope(java::fr_deref(graphics_context->get_component_color(java::fr_num(true))));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x62\x61\x63\x6b", 14));
    this->write_color_scope(java::fr_deref(graphics_context->get_component_color(java::fr_num(false))));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 10));
    this->write_color_scope(java::fr_deref(graphics_context->get_violations_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x6c\x65\x6e\x67\x74\x68\x5f\x6d\x61\x74\x63\x68\x69\x6e\x67", 15));
    this->write_color_intensity(java::fr_num(graphics_context->get_length_matching_area_color_intensity()));
    this->write_color_scope(java::fr_deref(graphics_context->get_length_matching_area_color()));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x74\x72\x61\x63\x65\x73", 6));
    this->write_color_intensity(java::fr_num(graphics_context->get_trace_color_intensity()));
    this->write_color(graphics_context->get_trace_colors(java::fr_num(false)));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x66\x69\x78\x65\x64\x5f\x74\x72\x61\x63\x65\x73", 12));
    this->write_color_intensity(java::fr_num(graphics_context->get_trace_color_intensity()));
    this->write_color(graphics_context->get_trace_colors(java::fr_num(true)));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x76\x69\x61\x73", 4));
    this->write_color_intensity(java::fr_num(graphics_context->get_via_color_intensity()));
    this->write_color(graphics_context->get_via_colors(java::fr_num(false)));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x66\x69\x78\x65\x64\x5f\x76\x69\x61\x73", 10));
    this->write_color_intensity(java::fr_num(graphics_context->get_via_color_intensity()));
    this->write_color(graphics_context->get_via_colors(java::fr_num(true)));
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x70\x69\x6e\x73", 4));
    this->write_color_intensity(java::fr_num(graphics_context->get_pin_color_intensity()));
    this->write_color(graphics_context->get_pin_colors());
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e", 10));
    this->write_color_intensity(java::fr_num(graphics_context->get_conduction_color_intensity()));
    this->write_color(graphics_context->get_conduction_colors());
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7));
    this->write_color_intensity(java::fr_num(graphics_context->get_obstacle_color_intensity()));
    this->write_color(graphics_context->get_obstacle_colors());
    out_file->end_scope();
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11));
    this->write_color_intensity(java::fr_num(graphics_context->get_via_obstacle_color_intensity()));
    this->write_color(graphics_context->get_via_obstacle_colors());
    out_file->end_scope();
    out_file->end_scope();
}

void GUIDefaultsFile::write_color_intensity(double p_value) {
    out_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Float* value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(p_value)));
    out_file->write(value->toString());
}

void GUIDefaultsFile::write_color_scope(java::awt::Color p_color) {
    out_file->new_line();
    java::lang::Integer* red = java::lang::Integer::valueOf(java::fr_num(p_color.getRed()));
    out_file->write(red->toString());
    out_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Integer* green = java::lang::Integer::valueOf(java::fr_num(p_color.getGreen()));
    out_file->write(green->toString());
    out_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Integer* blue = java::lang::Integer::valueOf(java::fr_num(p_color.getBlue()));
    out_file->write(blue->toString());
}

void GUIDefaultsFile::write_color(java::Array<java::awt::Color> p_colors) {
    for (int32_t i = 0; (java::fr_cmp(i, p_colors.length) < 0); ++i) {
        this->write_color_scope(java::fr_deref(p_colors[i]));
    }
}

bool GUIDefaultsFile::read_parameter_scope() {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::SELECTION_LAYERS)) {
                if (!this->read_selection_layer_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIA_SNAP_TO_SMD_CENTER)) {
                if (!this->read_via_snap_to_smd_center_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::SHOVE_ENABLED)) {
                if (!this->read_shove_enabled_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::DRAG_COMPONENTS_ENABLED)) {
                if (!this->read_drag_components_enabled_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ROUTE_MODE)) {
                if (!this->read_route_mode_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PULL_TIGHT_REGION)) {
                if (!this->read_pull_tight_region_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PULL_TIGHT_ACCURACY)) {
                if (!this->read_pull_tight_accuracy_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::IGNORE_CONDUCTION_AREAS)) {
                if (!this->read_ignore_conduction_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::AUTOMATIC_LAYER_DIMMING)) {
                if (!this->read_automatic_layer_dimming_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLEARANCE_COMPENSATION)) {
                if (!this->read_clearance_compensation_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::HILIGHT_ROUTING_OBSTACLE)) {
                if (!this->read_hilight_routing_obstacle_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::SELECTABLE_ITEMS)) {
                if (!this->read_selectable_item_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::DESELECTED_SNAPSHOT_ATTRIBUTES)) {
                if (!this->read_deselected_snapshot_attributes()) {
                    return java::fr_num(false);
                }
            } else {
                this->skip_scope(java::narrow<gui::GUIDefaultsScanner*>(this->scanner));
            }
        }
    }
    return java::fr_num(true);
}

void GUIDefaultsFile::write_parameter_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x70\x61\x72\x61\x6d\x65\x74\x65\x72", 9));
    this->write_selection_layer_scope();
    this->write_selectable_item_scope();
    this->write_via_snap_to_smd_center_scope();
    this->write_route_mode_scope();
    this->write_shove_enabled_scope();
    this->write_drag_components_enabled_scope();
    this->write_hilight_routing_obstacle_scope();
    this->write_pull_tight_region_scope();
    this->write_pull_tight_accuracy_scope();
    this->write_clearance_compensation_scope();
    this->write_ignore_conduction_scope();
    this->write_automatic_layer_dimming_scope();
    this->write_deselected_snapshot_attributes();
    out_file->end_scope();
}

bool GUIDefaultsFile::read_selection_layer_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool select_on_all_layers;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ALL_VISIBLE)) {
        (java::fr_assign(select_on_all_layers, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CURRENT_ONLY)) {
        (java::fr_assign(select_on_all_layers, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 60));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 67));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_select_on_all_visible_layers(java::fr_num(select_on_all_layers));
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_shove_enabled_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool shove_enabled;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(shove_enabled, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(shove_enabled, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 58));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 66));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_push_enabled(java::fr_num(shove_enabled));
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_drag_components_enabled_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool drag_components_enabled;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(drag_components_enabled, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(drag_components_enabled, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 68));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 76));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_drag_components_enabled(java::fr_num(drag_components_enabled));
    return java::fr_num(true);
}

bool GUIDefaultsFile::read_ignore_conduction_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool ignore_conduction;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(ignore_conduction, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(ignore_conduction, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 62));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 70));
        return java::fr_num(false);
    }
    this->board_handling->set_ignore_conduction(java::fr_num(ignore_conduction));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_shove_enabled_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64\x20", 14));
    out_file->new_line();
    if (this->board_handling->settings->get_push_enabled()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

void GUIDefaultsFile::write_drag_components_enabled_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64\x20", 24));
    out_file->new_line();
    if (this->board_handling->settings->get_drag_components_enabled()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

void GUIDefaultsFile::write_ignore_conduction_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61\x73\x20", 24));
    out_file->new_line();
    if (this->board_handling->get_routing_board()->rules->get_ignore_conduction()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

void GUIDefaultsFile::write_selection_layer_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x73\x20", 17));
    out_file->new_line();
    if (this->board_handling->settings->get_select_on_all_visible_layers()) {
        out_file->write(QString::fromUtf8("\x61\x6c\x6c\x5f\x76\x69\x73\x69\x62\x6c\x65", 11));
    } else {
        out_file->write(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6f\x6e\x6c\x79", 12));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_route_mode_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool is_stitch_mode;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::STITCHING)) {
        (java::fr_assign(is_stitch_mode, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::DYNAMIC)) {
        (java::fr_assign(is_stitch_mode, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x72\x6f\x75\x64\x65\x5f\x6d\x6f\x64\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 55));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 68));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_stitch_route(java::fr_num(is_stitch_mode));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_route_mode_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x72\x6f\x75\x74\x65\x5f\x6d\x6f\x64\x65\x20", 11));
    out_file->new_line();
    if (this->board_handling->settings->get_is_stitch_route()) {
        out_file->write(QString::fromUtf8("\x73\x74\x69\x74\x63\x68\x69\x6e\x67", 9));
    } else {
        out_file->write(QString::fromUtf8("\x64\x79\x6e\x61\x6d\x69\x63", 7));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_pull_tight_region_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 62));
        return java::fr_num(false);
    }
    int32_t pull_tight_region = java::fr_num(java::narrow<java::lang::Integer*>(next_token));
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 70));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_current_pull_tight_region_width(java::fr_num(pull_tight_region));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_pull_tight_region_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x20", 18));
    out_file->new_line();
    java::lang::Integer* pull_tight_region = java::lang::Integer::valueOf(java::fr_num(this->board_handling->settings->get_trace_pull_tight_region_width()));
    out_file->write(pull_tight_region->toString());
    out_file->end_scope();
}

bool GUIDefaultsFile::read_pull_tight_accuracy_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 64));
        return java::fr_num(false);
    }
    int32_t pull_tight_accuracy = java::fr_num(java::narrow<java::lang::Integer*>(next_token));
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 72));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_current_pull_tight_accuracy(java::fr_num(pull_tight_accuracy));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_pull_tight_accuracy_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79\x20", 20));
    out_file->new_line();
    java::lang::Integer* pull_tight_accuracy = java::lang::Integer::valueOf(java::fr_num(this->board_handling->settings->get_trace_pull_tight_accuracy()));
    out_file->write(pull_tight_accuracy->toString());
    out_file->end_scope();
}

bool GUIDefaultsFile::read_automatic_layer_dimming_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    double intensity;
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(intensity, java::narrow<java::lang::Double*>(next_token)));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(intensity, java::narrow<java::lang::Integer*>(next_token)));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x5f\x6c\x61\x79\x65\x72\x5f\x64\x69\x6d\x6d\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 68));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x5f\x6c\x61\x79\x65\x72\x5f\x64\x69\x6d\x6d\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 76));
        return java::fr_num(false);
    }
    this->board_handling->graphics_context->set_auto_layer_dim_factor(java::fr_num(intensity));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_automatic_layer_dimming_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x5f\x6c\x61\x79\x65\x72\x5f\x64\x69\x6d\x6d\x69\x6e\x67\x20", 24));
    out_file->new_line();
    java::lang::Float* layer_dimming = java::lang::Float::valueOf(java::fr_num(static_cast<float>(this->board_handling->graphics_context->get_auto_layer_dim_factor())));
    out_file->write(layer_dimming->toString());
    out_file->end_scope();
}

bool GUIDefaultsFile::read_hilight_routing_obstacle_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool hilight_obstacle;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(hilight_obstacle, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(hilight_obstacle, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x68\x69\x6c\x69\x67\x68\x74\x5f\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 69));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x68\x69\x6c\x69\x67\x68\x74\x5f\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 77));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_hilight_routing_obstacle(java::fr_num(hilight_obstacle));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_hilight_routing_obstacle_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x68\x69\x6c\x69\x67\x68\x74\x5f\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x20", 25));
    out_file->new_line();
    if (this->board_handling->settings->get_hilight_routing_obstacle()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_clearance_compensation_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool clearance_compensation;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(clearance_compensation, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(clearance_compensation, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 67));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 75));
        return java::fr_num(false);
    }
    this->board_handling->set_clearance_compensation(java::fr_num(clearance_compensation));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_clearance_compensation_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e\x20", 23));
    out_file->new_line();
    if (this->board_handling->get_routing_board()->search_tree_manager->is_clearance_compensation_used()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_via_snap_to_smd_center_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    bool snap;
    if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::ON)) {
        (java::fr_assign(snap, true));
    } else     if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OFF)) {
        (java::fr_assign(snap, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x6e\x61\x70\x5f\x74\x6f\x5f\x73\x6d\x64\x5f\x63\x65\x6e\x74\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 67));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    if ((!java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x6e\x61\x70\x5f\x74\x6f\x5f\x73\x6d\x64\x5f\x63\x65\x6e\x74\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 75));
        return java::fr_num(false);
    }
    this->board_handling->settings->set_via_snap_to_smd_center(java::fr_num(snap));
    return java::fr_num(true);
}

void GUIDefaultsFile::write_via_snap_to_smd_center_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x76\x69\x61\x5f\x73\x6e\x61\x70\x5f\x74\x6f\x5f\x73\x6d\x64\x5f\x63\x65\x6e\x74\x65\x72\x20", 23));
    out_file->new_line();
    if (this->board_handling->settings->get_via_snap_to_smd_center()) {
        out_file->write(QString::fromUtf8("\x6f\x6e", 2));
    } else {
        out_file->write(QString::fromUtf8("\x6f\x66\x66", 3));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_selectable_item_scope() {
    board::ItemSelectionFilter* item_selection_filter = java::narrow<board::ItemSelectionFilter*>(this->board_handling->settings->get_item_selection_filter());
    item_selection_filter->deselect_all();
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::TRACES)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::TRACES), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIAS)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::VIAS), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PINS)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::PINS), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CONDUCTION)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::CONDUCTION), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::KEEPOUT)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::KEEPOUT), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIA_KEEPOUT)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::VIA_KEEPOUT), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::FIXED)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::FIXED), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::UNFIXED)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::UNFIXED), java::fr_num(true));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::VIAS)) {
            item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::VIAS), java::fr_num(true));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65\x5f\x69\x74\x65\x6d\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 60));
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

void GUIDefaultsFile::write_selectable_item_scope() {
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65\x5f\x69\x74\x65\x6d\x73\x20", 17));
    out_file->new_line();
    board::ItemSelectionFilter* item_selection_filter = java::narrow<board::ItemSelectionFilter*>(this->board_handling->settings->get_item_selection_filter());
    java::Array<board::ItemSelectionFilter_SelectableChoices*> selectable_choices = board::ItemSelectionFilter_SelectableChoices::values();
    for (int32_t i = 0; (java::fr_cmp(i, selectable_choices.length) < 0); ++i) {
        if (item_selection_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(selectable_choices[i]))) {
            out_file->write(selectable_choices[i]->toString());
            out_file->write(QString::fromUtf8("\x20", 1));
        }
    }
    out_file->end_scope();
}

void GUIDefaultsFile::write_deselected_snapshot_attributes() {
    interactive::SnapShot_Attributes* attributes = java::narrow<interactive::SnapShot_Attributes*>(this->board_handling->settings->get_snapshot_attributes());
    out_file->start_scope();
    out_file->write(QString::fromUtf8("\x64\x65\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x73\x6e\x61\x70\x73\x68\x6f\x74\x5f\x61\x74\x74\x72\x69\x62\x75\x74\x65\x73\x20", 31));
    if (!attributes->object_colors) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x6f\x62\x6a\x65\x63\x74\x5f\x63\x6f\x6c\x6f\x72\x73\x20", 14));
    }
    if (!attributes->object_visibility) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x6f\x62\x6a\x65\x63\x74\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79\x20", 18));
    }
    if (!attributes->layer_visibility) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79\x20", 17));
    }
    if (!attributes->display_region) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x64\x69\x73\x70\x6c\x61\x79\x5f\x72\x65\x67\x69\x6f\x6e\x20", 15));
    }
    if (!attributes->interactive_state) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x5f\x73\x74\x61\x74\x65\x20", 18));
    }
    if (!attributes->selection_layers) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x73\x20", 17));
    }
    if (!attributes->selectable_items) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65\x5f\x69\x74\x65\x6d\x73\x20", 17));
    }
    if (!attributes->current_layer) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6c\x61\x79\x65\x72\x20", 14));
    }
    if (!attributes->rule_selection) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x72\x75\x6c\x65\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x20", 15));
    }
    if (!attributes->manual_rule_settings) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x6d\x61\x6e\x75\x61\x6c\x5f\x72\x75\x6c\x65\x5f\x73\x65\x74\x74\x69\x6e\x67\x73\x20", 21));
    }
    if (!attributes->push_and_shove_enabled) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x70\x75\x73\x68\x5f\x61\x6e\x64\x5f\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64\x20", 23));
    }
    if (!attributes->drag_components_enabled) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64\x20", 24));
    }
    if (!attributes->pull_tight_region) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x20", 18));
    }
    if (!attributes->component_grid) {
        out_file->new_line();
        out_file->write(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x67\x72\x69\x64\x20", 15));
    }
    out_file->end_scope();
}

bool GUIDefaultsFile::read_deselected_snapshot_attributes() {
    interactive::SnapShot_Attributes* attributes = java::narrow<interactive::SnapShot_Attributes*>(this->board_handling->settings->get_snapshot_attributes());
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OBJECT_COLORS)) {
            (java::fr_assign(attributes->object_colors, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::OBJECT_VISIBILITY)) {
            (java::fr_assign(attributes->object_visibility, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::LAYER_VISIBILITY)) {
            (java::fr_assign(attributes->layer_visibility, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::DISPLAY_REGION)) {
            (java::fr_assign(attributes->display_region, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::INTERACTIVE_STATE)) {
            (java::fr_assign(attributes->interactive_state, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::SELECTION_LAYERS)) {
            (java::fr_assign(attributes->selection_layers, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::SELECTABLE_ITEMS)) {
            (java::fr_assign(attributes->selectable_items, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::CURRENT_LAYER)) {
            (java::fr_assign(attributes->current_layer, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::RULE_SELECTION)) {
            (java::fr_assign(attributes->rule_selection, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::MANUAL_RULE_SETTINGS)) {
            (java::fr_assign(attributes->manual_rule_settings, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PUSH_AND_SHOVE_ENABLED)) {
            (java::fr_assign(attributes->push_and_shove_enabled, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::DRAG_COMPONENTS_ENABLED)) {
            (java::fr_assign(attributes->drag_components_enabled, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::PULL_TIGHT_REGION)) {
            (java::fr_assign(attributes->pull_tight_region, false));
        } else         if (java::fr_eq(next_token, gui::GUIDefaultsFile_Keyword::COMPONENT_GRID)) {
            (java::fr_assign(attributes->component_grid, false));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x64\x65\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x73\x6e\x61\x70\x73\x68\x6f\x74\x5f\x61\x74\x74\x72\x69\x62\x75\x74\x65\x73\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 69));
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool GUIDefaultsFile::skip_scope(gui::GUIDefaultsScanner* p_scanner) {
    int32_t open_bracked_count = java::fr_num(1);
    while ((java::fr_cmp(open_bracked_count, 0) > 0)) {
            java::lang::Object* curr_token = nullptr;
            try {
            (java::fr_assign(curr_token, p_scanner->next_token()));
            } catch (java::lang::Exception* e) {
            java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x73\x6b\x69\x70\x5f\x73\x63\x6f\x70\x65\x3a\x20\x45\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 53));
            java::lang::System::out.println(e);
            return java::fr_num(false);
            }
            if (java::fr_eq(curr_token, nullptr)) {
                return java::fr_num(false);
            }
            if (java::fr_eq(curr_token, gui::GUIDefaultsFile_Keyword::OPEN_BRACKET)) {
                ++open_bracked_count;
            } else             if (java::fr_eq(curr_token, gui::GUIDefaultsFile_Keyword::CLOSED_BRACKET)) {
                --open_bracked_count;
            }
        }
    java::lang::System::out.println(QString::fromUtf8("\x47\x55\x49\x44\x65\x66\x61\x75\x6c\x74\x73\x46\x69\x6c\x65\x2e\x73\x6b\x69\x70\x5f\x73\x70\x6f\x70\x65\x3a\x20\x75\x6e\x6b\x6e\x6f\x77\x6e\x20\x73\x63\x6f\x70\x65\x20\x73\x6b\x69\x70\x70\x65\x64", 49));
    return java::fr_num(true);
}

GUIDefaultsFile_Keyword::GUIDefaultsFile_Keyword(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ALL_VISIBLE = new GUIDefaultsFile_Keyword(QString::fromUtf8("ALL_VISIBLE"), 0);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ASSIGN_NET_RULES = new GUIDefaultsFile_Keyword(QString::fromUtf8("ASSIGN_NET_RULES"), 1);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::AUTOMATIC_LAYER_DIMMING = new GUIDefaultsFile_Keyword(QString::fromUtf8("AUTOMATIC_LAYER_DIMMING"), 2);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::BACKGROUND = new GUIDefaultsFile_Keyword(QString::fromUtf8("BACKGROUND"), 3);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::BOARD_FRAME = new GUIDefaultsFile_Keyword(QString::fromUtf8("BOARD_FRAME"), 4);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::BOUNDS = new GUIDefaultsFile_Keyword(QString::fromUtf8("BOUNDS"), 5);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CLEARANCE_COMPENSATION = new GUIDefaultsFile_Keyword(QString::fromUtf8("CLEARANCE_COMPENSATION"), 6);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CLEARANCE_MATRIX = new GUIDefaultsFile_Keyword(QString::fromUtf8("CLEARANCE_MATRIX"), 7);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CLOSED_BRACKET = new GUIDefaultsFile_Keyword(QString::fromUtf8("CLOSED_BRACKET"), 8);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COLOR_MANAGER = new GUIDefaultsFile_Keyword(QString::fromUtf8("COLOR_MANAGER"), 9);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COLORS = new GUIDefaultsFile_Keyword(QString::fromUtf8("COLORS"), 10);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COMPONENT_BACK = new GUIDefaultsFile_Keyword(QString::fromUtf8("COMPONENT_BACK"), 11);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COMPONENT_FRONT = new GUIDefaultsFile_Keyword(QString::fromUtf8("COMPONENT_FRONT"), 12);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COMPONENT_GRID = new GUIDefaultsFile_Keyword(QString::fromUtf8("COMPONENT_GRID"), 13);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::COMPONENT_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("COMPONENT_INFO"), 14);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CONDUCTION = new GUIDefaultsFile_Keyword(QString::fromUtf8("CONDUCTION"), 15);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CURRENT_LAYER = new GUIDefaultsFile_Keyword(QString::fromUtf8("CURRENT_LAYER"), 16);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::CURRENT_ONLY = new GUIDefaultsFile_Keyword(QString::fromUtf8("CURRENT_ONLY"), 17);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::DESELECTED_SNAPSHOT_ATTRIBUTES = new GUIDefaultsFile_Keyword(QString::fromUtf8("DESELECTED_SNAPSHOT_ATTRIBUTES"), 18);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::DISPLAY_MISCELLANIOUS = new GUIDefaultsFile_Keyword(QString::fromUtf8("DISPLAY_MISCELLANIOUS"), 19);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::DISPLAY_REGION = new GUIDefaultsFile_Keyword(QString::fromUtf8("DISPLAY_REGION"), 20);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::DRAG_COMPONENTS_ENABLED = new GUIDefaultsFile_Keyword(QString::fromUtf8("DRAG_COMPONENTS_ENABLED"), 21);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::DYNAMIC = new GUIDefaultsFile_Keyword(QString::fromUtf8("DYNAMIC"), 22);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::EDIT_VIAS = new GUIDefaultsFile_Keyword(QString::fromUtf8("EDIT_VIAS"), 23);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::EDIT_NET_RULES = new GUIDefaultsFile_Keyword(QString::fromUtf8("EDIT_NET_RULES"), 24);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::FIXED = new GUIDefaultsFile_Keyword(QString::fromUtf8("FIXED"), 25);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::FIXED_TRACES = new GUIDefaultsFile_Keyword(QString::fromUtf8("FIXED_TRACES"), 26);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::FIXED_VIAS = new GUIDefaultsFile_Keyword(QString::fromUtf8("FIXED_VIAS"), 27);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::FORTYFIVE_DEGREE = new GUIDefaultsFile_Keyword(QString::fromUtf8("FORTYFIVE_DEGREE"), 28);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::GUI_DEFAULTS = new GUIDefaultsFile_Keyword(QString::fromUtf8("GUI_DEFAULTS"), 29);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::HILIGHT = new GUIDefaultsFile_Keyword(QString::fromUtf8("HILIGHT"), 30);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::HILIGHT_ROUTING_OBSTACLE = new GUIDefaultsFile_Keyword(QString::fromUtf8("HILIGHT_ROUTING_OBSTACLE"), 31);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::IGNORE_CONDUCTION_AREAS = new GUIDefaultsFile_Keyword(QString::fromUtf8("IGNORE_CONDUCTION_AREAS"), 32);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::INCOMPLETES = new GUIDefaultsFile_Keyword(QString::fromUtf8("INCOMPLETES"), 33);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::INCOMPLETES_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("INCOMPLETES_INFO"), 34);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::INTERACTIVE_STATE = new GUIDefaultsFile_Keyword(QString::fromUtf8("INTERACTIVE_STATE"), 35);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::KEEPOUT = new GUIDefaultsFile_Keyword(QString::fromUtf8("KEEPOUT"), 36);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::LAYER_VISIBILITY = new GUIDefaultsFile_Keyword(QString::fromUtf8("LAYER_VISIBILITY"), 37);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::LENGTH_MATCHING = new GUIDefaultsFile_Keyword(QString::fromUtf8("LENGTH_MATCHING"), 38);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::MANUAL_RULES = new GUIDefaultsFile_Keyword(QString::fromUtf8("MANUAL_RULES"), 39);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::MANUAL_RULE_SETTINGS = new GUIDefaultsFile_Keyword(QString::fromUtf8("MANUAL_RULE_SETTINGS"), 40);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::MOVE_PARAMETER = new GUIDefaultsFile_Keyword(QString::fromUtf8("MOVE_PARAMETER"), 41);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::NET_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("NET_INFO"), 42);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::NINETY_DEGREE = new GUIDefaultsFile_Keyword(QString::fromUtf8("NINETY_DEGREE"), 43);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::NONE = new GUIDefaultsFile_Keyword(QString::fromUtf8("NONE"), 44);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::NOT_VISIBLE = new GUIDefaultsFile_Keyword(QString::fromUtf8("NOT_VISIBLE"), 45);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::OBJECT_COLORS = new GUIDefaultsFile_Keyword(QString::fromUtf8("OBJECT_COLORS"), 46);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::OBJECT_VISIBILITY = new GUIDefaultsFile_Keyword(QString::fromUtf8("OBJECT_VISIBILITY"), 47);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::OPEN_BRACKET = new GUIDefaultsFile_Keyword(QString::fromUtf8("OPEN_BRACKET"), 48);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::OFF = new GUIDefaultsFile_Keyword(QString::fromUtf8("OFF"), 49);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ON = new GUIDefaultsFile_Keyword(QString::fromUtf8("ON"), 50);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::OUTLINE = new GUIDefaultsFile_Keyword(QString::fromUtf8("OUTLINE"), 51);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PARAMETER = new GUIDefaultsFile_Keyword(QString::fromUtf8("PARAMETER"), 52);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PACKAGE_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("PACKAGE_INFO"), 53);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PADSTACK_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("PADSTACK_INFO"), 54);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PINS = new GUIDefaultsFile_Keyword(QString::fromUtf8("PINS"), 55);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PULL_TIGHT_ACCURACY = new GUIDefaultsFile_Keyword(QString::fromUtf8("PULL_TIGHT_ACCURACY"), 56);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PULL_TIGHT_REGION = new GUIDefaultsFile_Keyword(QString::fromUtf8("PULL_TIGHT_REGION"), 57);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::PUSH_AND_SHOVE_ENABLED = new GUIDefaultsFile_Keyword(QString::fromUtf8("PUSH_AND_SHOVE_ENABLED"), 58);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ROUTE_DETAILS = new GUIDefaultsFile_Keyword(QString::fromUtf8("ROUTE_DETAILS"), 59);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ROUTE_MODE = new GUIDefaultsFile_Keyword(QString::fromUtf8("ROUTE_MODE"), 60);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::ROUTE_PARAMETER = new GUIDefaultsFile_Keyword(QString::fromUtf8("ROUTE_PARAMETER"), 61);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::RULE_SELECTION = new GUIDefaultsFile_Keyword(QString::fromUtf8("RULE_SELECTION"), 62);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::SELECT_PARAMETER = new GUIDefaultsFile_Keyword(QString::fromUtf8("SELECT_PARAMETER"), 63);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::SELECTABLE_ITEMS = new GUIDefaultsFile_Keyword(QString::fromUtf8("SELECTABLE_ITEMS"), 64);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::SELECTION_LAYERS = new GUIDefaultsFile_Keyword(QString::fromUtf8("SELECTION_LAYERS"), 65);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::SNAPSHOTS = new GUIDefaultsFile_Keyword(QString::fromUtf8("SNAPSHOTS"), 66);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::SHOVE_ENABLED = new GUIDefaultsFile_Keyword(QString::fromUtf8("SHOVE_ENABLED"), 67);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::STITCHING = new GUIDefaultsFile_Keyword(QString::fromUtf8("STITCHING"), 68);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::TRACES = new GUIDefaultsFile_Keyword(QString::fromUtf8("TRACES"), 69);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::UNFIXED = new GUIDefaultsFile_Keyword(QString::fromUtf8("UNFIXED"), 70);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIA_KEEPOUT = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIA_KEEPOUT"), 71);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VISIBLE = new GUIDefaultsFile_Keyword(QString::fromUtf8("VISIBLE"), 72);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIA_RULES = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIA_RULES"), 73);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIA_SNAP_TO_SMD_CENTER = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIA_SNAP_TO_SMD_CENTER"), 74);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIAS = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIAS"), 75);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIOLATIONS = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIOLATIONS"), 76);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::VIOLATIONS_INFO = new GUIDefaultsFile_Keyword(QString::fromUtf8("VIOLATIONS_INFO"), 77);

gui::GUIDefaultsFile_Keyword* GUIDefaultsFile_Keyword::WINDOWS_KEYWORD = new GUIDefaultsFile_Keyword(QString::fromUtf8("WINDOWS"), 78);

java::Array<gui::GUIDefaultsFile_Keyword*> GUIDefaultsFile_Keyword::values() {
    java::Array<gui::GUIDefaultsFile_Keyword*> a(79);
    a[0] = ALL_VISIBLE;
    a[1] = ASSIGN_NET_RULES;
    a[2] = AUTOMATIC_LAYER_DIMMING;
    a[3] = BACKGROUND;
    a[4] = BOARD_FRAME;
    a[5] = BOUNDS;
    a[6] = CLEARANCE_COMPENSATION;
    a[7] = CLEARANCE_MATRIX;
    a[8] = CLOSED_BRACKET;
    a[9] = COLOR_MANAGER;
    a[10] = COLORS;
    a[11] = COMPONENT_BACK;
    a[12] = COMPONENT_FRONT;
    a[13] = COMPONENT_GRID;
    a[14] = COMPONENT_INFO;
    a[15] = CONDUCTION;
    a[16] = CURRENT_LAYER;
    a[17] = CURRENT_ONLY;
    a[18] = DESELECTED_SNAPSHOT_ATTRIBUTES;
    a[19] = DISPLAY_MISCELLANIOUS;
    a[20] = DISPLAY_REGION;
    a[21] = DRAG_COMPONENTS_ENABLED;
    a[22] = DYNAMIC;
    a[23] = EDIT_VIAS;
    a[24] = EDIT_NET_RULES;
    a[25] = FIXED;
    a[26] = FIXED_TRACES;
    a[27] = FIXED_VIAS;
    a[28] = FORTYFIVE_DEGREE;
    a[29] = GUI_DEFAULTS;
    a[30] = HILIGHT;
    a[31] = HILIGHT_ROUTING_OBSTACLE;
    a[32] = IGNORE_CONDUCTION_AREAS;
    a[33] = INCOMPLETES;
    a[34] = INCOMPLETES_INFO;
    a[35] = INTERACTIVE_STATE;
    a[36] = KEEPOUT;
    a[37] = LAYER_VISIBILITY;
    a[38] = LENGTH_MATCHING;
    a[39] = MANUAL_RULES;
    a[40] = MANUAL_RULE_SETTINGS;
    a[41] = MOVE_PARAMETER;
    a[42] = NET_INFO;
    a[43] = NINETY_DEGREE;
    a[44] = NONE;
    a[45] = NOT_VISIBLE;
    a[46] = OBJECT_COLORS;
    a[47] = OBJECT_VISIBILITY;
    a[48] = OPEN_BRACKET;
    a[49] = OFF;
    a[50] = ON;
    a[51] = OUTLINE;
    a[52] = PARAMETER;
    a[53] = PACKAGE_INFO;
    a[54] = PADSTACK_INFO;
    a[55] = PINS;
    a[56] = PULL_TIGHT_ACCURACY;
    a[57] = PULL_TIGHT_REGION;
    a[58] = PUSH_AND_SHOVE_ENABLED;
    a[59] = ROUTE_DETAILS;
    a[60] = ROUTE_MODE;
    a[61] = ROUTE_PARAMETER;
    a[62] = RULE_SELECTION;
    a[63] = SELECT_PARAMETER;
    a[64] = SELECTABLE_ITEMS;
    a[65] = SELECTION_LAYERS;
    a[66] = SNAPSHOTS;
    a[67] = SHOVE_ENABLED;
    a[68] = STITCHING;
    a[69] = TRACES;
    a[70] = UNFIXED;
    a[71] = VIA_KEEPOUT;
    a[72] = VISIBLE;
    a[73] = VIA_RULES;
    a[74] = VIA_SNAP_TO_SMD_CENTER;
    a[75] = VIAS;
    a[76] = VIOLATIONS;
    a[77] = VIOLATIONS_INFO;
    a[78] = WINDOWS_KEYWORD;
    return a;
}
}
