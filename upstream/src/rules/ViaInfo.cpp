#include "rules/ViaInfo.h"
#include "rules/fr_package.h"
#include "library/Padstack.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "library/Padstack.h"

namespace rules {
ViaInfo::ViaInfo(QString p_name, library::Padstack* p_padstack, int32_t p_clearance_class, bool p_drill_to_smd_allowed, rules::BoardRules* p_board_rules) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->padstack, p_padstack));
    (java::fr_assign(this->clearance_class, p_clearance_class));
    (java::fr_assign(this->attach_smd_allowed_, p_drill_to_smd_allowed));
    (java::fr_assign(this->board_rules, p_board_rules));
}

QString ViaInfo::get_name() {
    return this->name;
}

void ViaInfo::set_name(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

QString ViaInfo::toString() {
    return this->name;
}

library::Padstack* ViaInfo::get_padstack() {
    return java::narrow<library::Padstack*>(this->padstack);
}

void ViaInfo::set_padstack(library::Padstack* p_padstack) {
    (java::fr_assign(this->padstack, p_padstack));
}

int32_t ViaInfo::get_clearance_class() {
    return java::fr_num(this->clearance_class);
}

void ViaInfo::set_clearance_class(int32_t p_clearance_class) {
    (java::fr_assign(this->clearance_class, p_clearance_class));
}

bool ViaInfo::attach_smd_allowed() {
    return java::fr_num(this->attach_smd_allowed_);
}

void ViaInfo::set_attach_smd_allowed(bool p_attach_smd_allowed) {
    (java::fr_assign(this->attach_smd_allowed_, p_attach_smd_allowed));
}

int32_t ViaInfo::compareTo(rules::ViaInfo* p_other) {
    return java::fr_num(this->name.compare(p_other->name));
}

void ViaInfo::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x76\x69\x61", 3)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    p_window->append_bold(QString::fromUtf8("\x3a\x20", 2));
    p_window->append((resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8)) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->padstack->name, resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x69\x6e\x66\x6f", 13)), java::narrow<board::ObjectInfoPanel_Printable*>(this->padstack));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 15))) + QString::fromUtf8("\x20", 1)));
    QString curr_name = this->board_rules->clearance_matrix->get_name(java::fr_num(this->clearance_class));
    p_window->append(curr_name, resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x5f\x32", 17)), java::narrow<board::ObjectInfoPanel_Printable*>(this->board_rules->clearance_matrix->get_row(java::fr_num(this->clearance_class))));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x61\x74\x74\x61\x63\x68\x5f\x73\x6d\x64", 10))) + QString::fromUtf8("\x20", 1)));
    if (this->attach_smd_allowed_) {
        p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x6e", 2))));
    } else {
        p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x66\x66", 3))));
    }
    p_window->newline();
}
}
