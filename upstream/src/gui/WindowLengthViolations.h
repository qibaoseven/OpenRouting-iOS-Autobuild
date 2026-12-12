#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
namespace gui {
class WindowLengthViolations : public gui::WindowObjectListWithFilter {
public:
    WindowLengthViolations(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    java::util::ResourceBundle resources{};
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowLengthViolations() = default;
    virtual ~WindowLengthViolations() = default;
};
class WindowLengthViolations_LengthViolation : public virtual java::lang::Object {
public:
    gui::WindowLengthViolations* this$0 = nullptr;
    WindowLengthViolations_LengthViolation(gui::WindowLengthViolations* p_this$0, rules::Net* p_net, double p_violation_length);
    virtual int32_t compareTo(gui::WindowLengthViolations_LengthViolation* p_other);
    QString toString() override;
    rules::Net* net = nullptr;
    double violation_length = 0;
    WindowLengthViolations_LengthViolation() = default;
    virtual ~WindowLengthViolations_LengthViolation() = default;
};
}
