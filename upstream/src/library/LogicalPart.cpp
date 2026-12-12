#include "library/LogicalPart.h"
#include "library/fr_package.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
LogicalPart::LogicalPart(QString p_name, int32_t p_no, java::Array<library::LogicalPart_PartPin*> p_part_pin_arr) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->part_pin_arr, p_part_pin_arr));
}

int32_t LogicalPart::pin_count() {
    return java::fr_num(part_pin_arr.length);
}

library::LogicalPart_PartPin* LogicalPart::get_pin(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, part_pin_arr.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x69\x63\x61\x6c\x50\x61\x72\x74\x2e\x67\x65\x74\x5f\x70\x69\x6e\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
        return nullptr;
    }
    return java::narrow<library::LogicalPart_PartPin*>(this->part_pin_arr[p_no]);
}

void LogicalPart::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x32", 14)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    for (int32_t i = 0; (java::fr_cmp(i, this->part_pin_arr.length) < 0); ++i) {
        library::LogicalPart_PartPin* curr_pin = java::narrow<library::LogicalPart_PartPin*>(this->part_pin_arr[i]);
        p_window->newline();
        p_window->indent();
        p_window->append((resources.getString(QString::fromUtf8("\x70\x69\x6e", 3)) + QString::fromUtf8("\x20", 1)));
        p_window->append(curr_pin->pin_name);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x67\x61\x74\x65", 4))) + QString::fromUtf8("\x20", 1)));
        p_window->append(curr_pin->gate_name);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x73\x77\x61\x70\x5f\x63\x6f\x64\x65", 9))) + QString::fromUtf8("\x20", 1)));
        java::lang::Integer* gate_swap_code = java::lang::Integer::valueOf(java::fr_num(curr_pin->gate_swap_code));
        p_window->append(gate_swap_code->toString());
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x67\x61\x74\x65\x5f\x70\x69\x6e", 8))) + QString::fromUtf8("\x20", 1)));
        p_window->append(curr_pin->gate_pin_name);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x73\x77\x61\x70\x5f\x63\x6f\x64\x65", 9))) + QString::fromUtf8("\x20", 1)));
        java::lang::Integer* pin_swap_code = java::lang::Integer::valueOf(java::fr_num(curr_pin->gate_pin_swap_code));
        p_window->append(pin_swap_code->toString());
    }
    p_window->newline();
    p_window->newline();
}

LogicalPart_PartPin::LogicalPart_PartPin(int32_t p_pin_no, QString p_pin_name, QString p_gate_name, int32_t p_gate_swap_code, QString p_gate_pin_name, int32_t p_gate_pin_swap_code) {
    (java::fr_assign(this->pin_no, p_pin_no));
    (java::fr_assign(this->pin_name, p_pin_name));
    (java::fr_assign(this->gate_name, p_gate_name));
    (java::fr_assign(this->gate_swap_code, p_gate_swap_code));
    (java::fr_assign(this->gate_pin_name, p_gate_pin_name));
    (java::fr_assign(this->gate_pin_swap_code, p_gate_pin_swap_code));
}

int32_t LogicalPart_PartPin::compareTo(library::LogicalPart_PartPin* p_other) {
    return java::fr_num((this->pin_no - p_other->pin_no));
}
}
