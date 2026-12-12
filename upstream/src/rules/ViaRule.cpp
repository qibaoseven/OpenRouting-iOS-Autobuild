#include "rules/ViaRule.h"
#include "rules/fr_package.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "library/Padstack.h"

namespace rules {
rules::ViaRule* ViaRule::EMPTY = new rules::ViaRule(QString::fromUtf8("\x65\x6d\x70\x74\x79", 5));

ViaRule::ViaRule(QString p_name) {
    this->list = new java::util::LinkedList<rules::ViaInfo*>();
    (java::fr_assign(this->name, p_name));
}

ViaRule::ViaRule() {
    this->list = new java::util::LinkedList<rules::ViaInfo*>();
}

void ViaRule::append_via(rules::ViaInfo* p_via) {
    list->add(p_via);
}

bool ViaRule::remove_via(rules::ViaInfo* p_via) {
    return java::fr_num(list->remove(p_via));
}

int32_t ViaRule::via_count() {
    return java::fr_num(list->size());
}

rules::ViaInfo* ViaRule::get_via(int32_t p_index) {
    /* assert ((java::fr_cmp(p_index, 0) >= 0) && (java::fr_cmp(p_index, list->size()) < 0)) */;
    return java::narrow<rules::ViaInfo*>(list->get(p_index));
}

QString ViaRule::toString() {
    return this->name;
}

bool ViaRule::contains(rules::ViaInfo* p_via_info) {
    for (auto* fr_fe_curr_info : java::iterate(this->list)) {
        rules::ViaInfo* curr_info = java::narrow<rules::ViaInfo*>(fr_fe_curr_info);
{
        if (java::fr_eq(p_via_info, curr_info)) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

bool ViaRule::contains_padstack(library::Padstack* p_padstack) {
    for (auto* fr_fe_curr_info : java::iterate(this->list)) {
        rules::ViaInfo* curr_info = java::narrow<rules::ViaInfo*>(fr_fe_curr_info);
{
        if (java::fr_eq(curr_info->get_padstack(), p_padstack)) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

rules::ViaInfo* ViaRule::get_layer_range(int32_t p_from_layer, int32_t p_to_layer) {
    for (auto* fr_fe_curr_info : java::iterate(this->list)) {
        rules::ViaInfo* curr_info = java::narrow<rules::ViaInfo*>(fr_fe_curr_info);
{
        if ((java::fr_eq(curr_info->get_padstack()->from_layer(), p_from_layer) && java::fr_eq(curr_info->get_padstack()->to_layer(), p_to_layer))) {
            return java::narrow<rules::ViaInfo*>(curr_info);
        }
    }
    }
    return nullptr;
}

bool ViaRule::swap(rules::ViaInfo* p_1, rules::ViaInfo* p_2) {
    int32_t index_1 = java::fr_num(this->list->indexOf(p_1));
    int32_t index_2 = java::fr_num(this->list->indexOf(p_2));
    if (((java::fr_cmp(index_1, 0) < 0) || (java::fr_cmp(index_2, 0) < 0))) {
        return java::fr_num(false);
    }
    if (java::fr_eq(index_1, index_2)) {
        return java::fr_num(true);
    }
    this->list->set(index_1, p_2);
    this->list->set(index_2, p_1);
    return java::fr_num(true);
}

void ViaRule::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65\x5f\x32", 10)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    p_window->append_bold(QString::fromUtf8("\x3a", 1));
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
