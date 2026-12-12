#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
#include "board/ObjectInfoPanel.h"
namespace gui {
class WindowClearanceViolations : public gui::WindowObjectListWithFilter {
public:
    WindowClearanceViolations(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    virtual QString item_info(board::Item* p_item);
    java::util::ResourceBundle resources{};
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowClearanceViolations() = default;
    virtual ~WindowClearanceViolations() = default;
};
class WindowClearanceViolations_ViolationInfo : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    gui::WindowClearanceViolations* this$0 = nullptr;
    WindowClearanceViolations_ViolationInfo(gui::WindowClearanceViolations* p_this$0, board::ClearanceViolation* p_violation);
    QString toString() override;
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual int32_t compareTo(gui::WindowClearanceViolations_ViolationInfo* p_other);
    board::ClearanceViolation* violation = nullptr;
    geometry::planar::FloatPoint* location = nullptr;
    WindowClearanceViolations_ViolationInfo() = default;
    virtual ~WindowClearanceViolations_ViolationInfo() = default;
};
}
