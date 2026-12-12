#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class Net : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    Net(QString p_name, int32_t p_subnet_number, int32_t p_no, rules::Nets* p_net_list, bool p_contains_plane);
    QString toString() override;
    virtual int32_t compareTo(rules::Net* p_other);
    virtual rules::NetClass* get_class();
    virtual void set_class(rules::NetClass* p_rule);
    virtual java::util::Collection<board::Item*>* get_terminal_items();
    virtual java::util::Collection<board::Pin*>* get_pins();
    virtual java::util::Collection<board::Item*>* get_items();
    virtual double get_trace_length();
    virtual int32_t get_via_count();
    virtual void set_contains_plane(bool p_value);
    virtual bool contains_plane();
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    int32_t subnet_number = 0;
    int32_t net_number = 0;
    bool contains_plane_ = false;
    rules::NetClass* net_class = nullptr;
    rules::Nets* net_list = nullptr;
    Net() = default;
    virtual ~Net() = default;
};
}
