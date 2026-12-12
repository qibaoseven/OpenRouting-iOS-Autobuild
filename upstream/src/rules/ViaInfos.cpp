#include "rules/ViaInfos.h"
#include "rules/fr_package.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"

namespace rules {
ViaInfos::ViaInfos() {
    this->list = new java::util::LinkedList<rules::ViaInfo*>();
}

bool ViaInfos::add(rules::ViaInfo* p_via_info) {
    if (this->name_exists(p_via_info->get_name())) {
        return java::fr_num(false);
    }
    this->list->add(p_via_info);
    return java::fr_num(true);
}

int32_t ViaInfos::count() {
    return java::fr_num(this->list->size());
}

rules::ViaInfo* ViaInfos::get(int32_t p_no) {
    /* assert ((java::fr_cmp(p_no, 0) >= 0) && (java::fr_cmp(p_no, this->list->size()) < 0)) */;
    return java::narrow<rules::ViaInfo*>(this->list->get(p_no));
}

rules::ViaInfo* ViaInfos::get(QString p_name) {
    for (auto* fr_fe_curr_via : java::iterate(this->list)) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(fr_fe_curr_via);
{
        if (((curr_via->get_name()) == (p_name))) {
            return java::narrow<rules::ViaInfo*>(curr_via);
        }
    }
    }
    return nullptr;
}

bool ViaInfos::name_exists(QString p_name) {
    for (auto* fr_fe_curr_via : java::iterate(this->list)) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(fr_fe_curr_via);
{
        if (((curr_via->get_name()) == (p_name))) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

bool ViaInfos::remove(rules::ViaInfo* p_via_info) {
    return java::fr_num(this->list->remove(p_via_info));
}

void ViaInfos::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x76\x69\x61\x73", 4)) + QString::fromUtf8("\x3a\x20", 2)));
    int32_t counter = java::fr_num(0);
    bool first_time = java::fr_num(true);
    int32_t max_vias_per_row = java::fr_num(5);
    for (auto* fr_fe_curr_via : java::iterate(this->list)) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(fr_fe_curr_via);
{
        if (first_time) {
            (java::fr_assign(first_time, false));
        } else {
            p_window->append(QString::fromUtf8("\x2c\x20", 2));
        }
        if (java::fr_eq(counter, 0)) {
            p_window->newline();
            p_window->indent();
        }
        p_window->append(curr_via->get_name(), resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x69\x6e\x66\x6f", 8)), java::narrow<board::ObjectInfoPanel_Printable*>(curr_via));
        (java::fr_assign(counter, java::fr_mod((counter + 1), max_vias_per_row)));
    }
    }
}
}
