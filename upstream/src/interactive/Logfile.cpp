#include "interactive/Logfile.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
Logfile::Logfile() {
    this->scanner = nullptr;
    this->file_writer = nullptr;
    this->write_enabled = false;
    this->pending_token = nullptr;
}

bool Logfile::start_read(java::io::InputStream* p_input_stream) {
    (java::fr_assign(this->scanner, new interactive::LogfileScanner(p_input_stream)));
    return java::fr_num((!java::fr_eq(this->scanner, nullptr)));
}

geometry::planar::FloatPoint* Logfile::read_corner() {
    double x = java::fr_num(0);
    double y = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        java::lang::Object* curr_ob = java::narrow<java::lang::Object*>(this->next_token());
        if (!(java::narrow<java::lang::Double*>(curr_ob) != nullptr)) {
            (java::fr_assign(this->pending_token, curr_ob));
            return nullptr;
        }
        double f = java::fr_num(java::narrow<java::lang::Double*>(curr_ob)->doubleValue());
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(x, f));
        } else {
            (java::fr_assign(y, f));
        }
    }
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

void Logfile::close_output() {
    if ((!java::fr_eq(this->file_writer, nullptr))) {
        try {
        this->file_writer->close();
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x6c\x6f\x67\x66\x69\x6c\x65", 23));
        }
    }
    (java::fr_assign(this->write_enabled, false));
}

bool Logfile::start_write(java::io::File* p_file) {
    try {
    (java::fr_assign(this->file_writer, new java::io::FileWriter(p_file)));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x72\x65\x61\x74\x65\x20\x6c\x6f\x67\x66\x69\x6c\x65", 24));
    return java::fr_num(false);
    }
    (java::fr_assign(this->write_enabled, true));
    return java::fr_num(true);
}

void Logfile::start_scope(interactive::LogfileScope* p_logfile_scope) {
    if (this->write_enabled) {
        try {
        this->file_writer->write(p_logfile_scope->name);
        this->file_writer->write(QString::fromUtf8("\x0a", 1));
        } catch (java::io::IOException* e2) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x66\x69\x6c\x65\x2e\x73\x74\x61\x72\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x77\x72\x69\x74\x65\x20\x66\x61\x69\x6c\x65\x64", 33));
        }
    }
}

void Logfile::start_scope(interactive::LogfileScope* p_logfile_scope, int32_t p_int_value) {
    this->start_scope(java::narrow<interactive::LogfileScope*>(p_logfile_scope));
    this->add_int(java::fr_num(p_int_value));
}

void Logfile::start_scope(interactive::LogfileScope* p_logfile_scope, bool p_boolean_value) {
    this->start_scope(java::narrow<interactive::LogfileScope*>(p_logfile_scope));
    int32_t int_value;
    if (p_boolean_value) {
        (java::fr_assign(int_value, 1));
    } else {
        (java::fr_assign(int_value, 0));
    }
    this->add_int(java::fr_num(int_value));
}

void Logfile::start_scope(interactive::LogfileScope* p_logfile_scope, geometry::planar::FloatPoint* p_start_corner) {
    this->start_scope(java::narrow<interactive::LogfileScope*>(p_logfile_scope));
    this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_start_corner));
}

interactive::LogfileScope* Logfile::start_read_scope() {
    java::lang::Object* curr_ob = java::narrow<java::lang::Object*>(this->next_token());
    if (java::fr_eq(curr_ob, nullptr)) {
        return nullptr;
    }
    if (!java::is_string(curr_ob)) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x66\x69\x6c\x65\x2e\x73\x74\x61\x72\x74\x5f\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
        (java::fr_assign(this->pending_token, curr_ob));
        return nullptr;
    }
    interactive::LogfileScope* result = java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::get_scope(java::as_string(curr_ob)));
    return java::narrow<interactive::LogfileScope*>(result);
}

void Logfile::add_int(int32_t p_int) {
    if (this->write_enabled) {
        try {
        this->file_writer->write(java::lang::Integer::toString(p_int));
        this->file_writer->write(QString::fromUtf8("\x0a", 1));
        } catch (java::io::IOException* e2) {
        java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x74\x6f\x20\x6c\x6f\x67\x66\x69\x6c\x65", 34));
        }
    }
}

int32_t Logfile::read_int() {
    java::lang::Object* curr_ob = java::narrow<java::lang::Object*>(this->next_token());
    if (!(java::narrow<java::lang::Integer*>(curr_ob) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x66\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x6e\x74\x3a\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 34));
        (java::fr_assign(this->pending_token, curr_ob));
        return java::fr_num(-1);
    }
    return java::fr_num(java::narrow<java::lang::Integer*>(curr_ob));
}

void Logfile::add_corner(geometry::planar::FloatPoint* p_corner) {
    if (this->write_enabled) {
        if (java::fr_eq(p_corner, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x6c\x6f\x67\x66\x69\x6c\x65\x2e\x61\x64\x64\x5f\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x63\x6f\x72\x6e\x65\x72\x20\x69\x73\x20\x6e\x75\x6c\x6c", 36));
            return;
        }
        try {
        this->file_writer->write(java::lang::Double::toString(p_corner->x));
        this->file_writer->write(QString::fromUtf8("\x20", 1));
        this->file_writer->write(java::lang::Double::toString(p_corner->y));
        this->file_writer->write(QString::fromUtf8("\x0a", 1));
        } catch (java::io::IOException* e2) {
        java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x74\x6f\x20\x6c\x6f\x67\x66\x69\x6c\x65\x20\x77\x68\x69\x6c\x65\x20\x61\x64\x64\x69\x6e\x67\x20\x63\x6f\x72\x6e\x65\x72", 46));
        }
    }
}

java::lang::Object* Logfile::next_token() {
    if ((!java::fr_eq(this->pending_token, nullptr))) {
        java::lang::Object* result = java::narrow<java::lang::Object*>(this->pending_token);
        (java::fr_assign(this->pending_token, nullptr));
        return java::narrow<java::lang::Object*>(result);
    }
    try {
    java::lang::Object* result = java::narrow<java::lang::Object*>(this->scanner->next_token());
    return java::narrow<java::lang::Object*>(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x66\x69\x6c\x65\x2e\x6e\x65\x78\x74\x5f\x74\x6f\x6b\x65\x6e\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 42));
    return nullptr;
    }
}
}
