#include "rules/NetClass.h"
#include "rules/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "designformats/specctra/NetClass.h"
#include "designformats/specctra/Net.h"
#include "board/Item.h"
#include "board/Pin.h"
#include "board/BasicBoard.h"

namespace rules {
NetClass::NetClass(QString p_name, board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix) {
    this->shove_fixed = false;
    this->pull_tight = true;
    this->ignore_cycles_with_areas = false;
    this->minimum_trace_length = 0;
    this->maximum_trace_length = 0;
    this->default_item_clearance_classes = new rules::DefaultItemClearanceClasses();
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->board_layer_structure, p_layer_structure));
    (java::fr_assign(this->clearance_matrix, p_clearance_matrix));
    (java::fr_assign(this->trace_half_width_arr, java::Array<int32_t>(p_layer_structure->arr.length)));
    (java::fr_assign(this->active_routing_layer_arr, java::Array<int8_t>(p_layer_structure->arr.length)));
    for (int32_t i = 0; (java::fr_cmp(i, p_layer_structure->arr.length) < 0); ++i) {
        (java::fr_assign(this->active_routing_layer_arr[i], p_layer_structure->arr[i]->is_signal));
    }
}

NetClass::NetClass() {
    this->shove_fixed = false;
    this->pull_tight = true;
    this->ignore_cycles_with_areas = false;
    this->minimum_trace_length = 0;
    this->maximum_trace_length = 0;
    this->default_item_clearance_classes = new rules::DefaultItemClearanceClasses();
}

QString NetClass::toString() {
    return this->name;
}

void NetClass::set_name(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

QString NetClass::get_name() {
    return this->name;
}

void NetClass::set_trace_half_width(int32_t p_value) {
    java::util::Arrays::fill(this->trace_half_width_arr, p_value);
}

void NetClass::set_trace_half_width_on_inner(int32_t p_value) {
    for (int32_t i = 1; (java::fr_cmp(i, (trace_half_width_arr.length - 1)) < 0); ++i) {
        (java::fr_assign(this->trace_half_width_arr[i], p_value));
    }
}

void NetClass::set_trace_half_width(int32_t p_layer, int32_t p_value) {
    (java::fr_assign(this->trace_half_width_arr[p_layer], p_value));
}

int32_t NetClass::layer_count() {
    return java::fr_num(trace_half_width_arr.length);
}

int32_t NetClass::get_trace_half_width(int32_t p_layer) {
    if (((java::fr_cmp(p_layer, 0) < 0) || (java::fr_cmp(p_layer, trace_half_width_arr.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x20\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x67\x65\x74\x5f\x74\x72\x61\x63\x65\x5f\x68\x61\x6c\x66\x5f\x77\x69\x64\x74\x68\x3a\x20\x70\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 52));
        return java::fr_num(0);
    }
    return java::fr_num(this->trace_half_width_arr[p_layer]);
}

void NetClass::set_trace_clearance_class(int32_t p_clearance_class_no) {
    (java::fr_assign(this->trace_clearance_class, p_clearance_class_no));
}

int32_t NetClass::get_trace_clearance_class() {
    return java::fr_num(this->trace_clearance_class);
}

void NetClass::set_via_rule(rules::ViaRule* p_via_rule) {
    (java::fr_assign(this->via_rule, p_via_rule));
}

rules::ViaRule* NetClass::get_via_rule() {
    return java::narrow<rules::ViaRule*>(this->via_rule);
}

void NetClass::set_shove_fixed(bool p_value) {
    (java::fr_assign(this->shove_fixed, p_value));
}

bool NetClass::is_shove_fixed() {
    return java::fr_num(this->shove_fixed);
}

void NetClass::set_pull_tight(bool p_value) {
    (java::fr_assign(this->pull_tight, p_value));
}

bool NetClass::get_pull_tight() {
    return java::fr_num(this->pull_tight);
}

void NetClass::set_ignore_cycles_with_areas(bool p_value) {
    (java::fr_assign(this->ignore_cycles_with_areas, p_value));
}

bool NetClass::get_ignore_cycles_with_areas() {
    return java::fr_num(this->ignore_cycles_with_areas);
}

double NetClass::get_minimum_trace_length() {
    return java::fr_num(this->minimum_trace_length);
}

void NetClass::set_minimum_trace_length(double p_value) {
    (java::fr_assign(this->minimum_trace_length, p_value));
}

double NetClass::get_maximum_trace_length() {
    return java::fr_num(this->maximum_trace_length);
}

void NetClass::set_maximum_trace_length(double p_value) {
    (java::fr_assign(this->maximum_trace_length, p_value));
}

bool NetClass::is_active_routing_layer(int32_t p_layer_no) {
    if (((java::fr_cmp(p_layer_no, 0) < 0) || (java::fr_cmp(p_layer_no, this->active_routing_layer_arr.length) >= 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(this->active_routing_layer_arr[p_layer_no]);
}

void NetClass::set_active_routing_layer(int32_t p_layer_no, bool p_active) {
    if (((java::fr_cmp(p_layer_no, 0) < 0) || (java::fr_cmp(p_layer_no, this->active_routing_layer_arr.length) >= 0))) {
        return;
    }
    (java::fr_assign(this->active_routing_layer_arr[p_layer_no], p_active));
}

void NetClass::set_all_layers_active(bool p_value) {
    java::util::Arrays::fill(this->active_routing_layer_arr, p_value);
}

void NetClass::set_all_inner_layers_active(bool p_value) {
    for (int32_t i = 1; (java::fr_cmp(i, (trace_half_width_arr.length - 1)) < 0); ++i) {
        (java::fr_assign(this->active_routing_layer_arr[i], p_value));
    }
}

void NetClass::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x5f\x32", 11)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    p_window->append_bold(QString::fromUtf8("\x3a", 1));
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 21))) + QString::fromUtf8("\x20", 1)));
    QString cl_name = clearance_matrix->get_name(java::fr_num(this->trace_clearance_class));
    p_window->append(cl_name, resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x5f\x32", 23)), java::narrow<board::ObjectInfoPanel_Printable*>(clearance_matrix->get_row(java::fr_num(this->trace_clearance_class))));
    if (this->shove_fixed) {
        p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x73\x68\x6f\x76\x65\x5f\x66\x69\x78\x65\x64", 11))));
    }
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65", 8))) + QString::fromUtf8("\x20", 1)));
    p_window->append(via_rule->name, resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65\x5f\x32", 10)), java::narrow<board::ObjectInfoPanel_Printable*>(this->via_rule));
    if (this->trace_width_is_layer_dependent()) {
        for (int32_t i = 0; (java::fr_cmp(i, trace_half_width_arr.length) < 0); ++i) {
            p_window->newline();
            p_window->indent();
            p_window->append((resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x77\x69\x64\x74\x68", 11)) + QString::fromUtf8("\x20", 1)));
            p_window->append((2 * this->trace_half_width_arr[i]));
            p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)));
            p_window->append(this->board_layer_structure->arr[i]->name);
        }
    } else {
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x77\x69\x64\x74\x68", 11))) + QString::fromUtf8("\x20", 1)));
        p_window->append((2 * this->trace_half_width_arr[0]));
    }
    p_window->newline();
}

bool NetClass::trace_width_is_layer_dependent() {
    int32_t compare_value = java::fr_num(this->trace_half_width_arr[0]);
    for (int32_t i = 1; (java::fr_cmp(i, trace_half_width_arr.length) < 0); ++i) {
        if (this->board_layer_structure->arr[i]->is_signal) {
            if ((!java::fr_eq(this->trace_half_width_arr[i], compare_value))) {
                return java::fr_num(true);
            }
        }
    }
    return java::fr_num(false);
}

bool NetClass::trace_width_is_inner_layer_dependent() {
    if ((java::fr_cmp(trace_half_width_arr.length, 3) <= 0)) {
        return java::fr_num(false);
    }
    int32_t first_inner_layer_no = java::fr_num(1);
    while (!this->board_layer_structure->arr[first_inner_layer_no]->is_signal) {
            ++first_inner_layer_no;
        }
    if ((java::fr_cmp(first_inner_layer_no, (trace_half_width_arr.length - 1)) >= 0)) {
        return java::fr_num(false);
    }
    int32_t compare_width = java::fr_num(this->trace_half_width_arr[first_inner_layer_no]);
    for (int32_t i = (first_inner_layer_no + 1); (java::fr_cmp(i, (trace_half_width_arr.length - 1)) < 0); ++i) {
        if (this->board_layer_structure->arr[i]->is_signal) {
            if ((!java::fr_eq(this->trace_half_width_arr[i], compare_width))) {
                return java::fr_num(true);
            }
        }
    }
    return java::fr_num(false);
}
}
