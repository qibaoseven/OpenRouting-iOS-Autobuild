#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace library {
class LogicalPart : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    LogicalPart(QString p_name, int32_t p_no, java::Array<library::LogicalPart_PartPin*> p_part_pin_arr);
    virtual int32_t pin_count();
    virtual library::LogicalPart_PartPin* get_pin(int32_t p_no);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    int32_t no = 0;
    java::Array<library::LogicalPart_PartPin*> part_pin_arr{};
    LogicalPart() = default;
    virtual ~LogicalPart() = default;
};
class LogicalPart_PartPin : public virtual java::lang::Object {
public:
    LogicalPart_PartPin(int32_t p_pin_no, QString p_pin_name, QString p_gate_name, int32_t p_gate_swap_code, QString p_gate_pin_name, int32_t p_gate_pin_swap_code);
    virtual int32_t compareTo(library::LogicalPart_PartPin* p_other);
    int32_t pin_no = 0;
    QString pin_name{};
    QString gate_name{};
    int32_t gate_swap_code = 0;
    QString gate_pin_name{};
    int32_t gate_pin_swap_code = 0;
    LogicalPart_PartPin() = default;
    virtual ~LogicalPart_PartPin() = default;
};
}
