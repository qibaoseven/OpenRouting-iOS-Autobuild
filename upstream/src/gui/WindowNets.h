#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
namespace gui {
class WindowNets : public gui::WindowObjectListWithFilter {
public:
    WindowNets(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    java::util::ResourceBundle resources{};
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowNets() = default;
    virtual ~WindowNets() = default;
};
class WindowNets_AssignClassListener : public virtual java::lang::Object {
public:
    gui::WindowNets* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNets_AssignClassListener(gui::WindowNets* p_this$0);
    WindowNets_AssignClassListener() = default;
    virtual ~WindowNets_AssignClassListener() = default;
};
class WindowNets_FilterIncompletesListener : public virtual java::lang::Object {
public:
    gui::WindowNets* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNets_FilterIncompletesListener(gui::WindowNets* p_this$0);
    WindowNets_FilterIncompletesListener() = default;
    virtual ~WindowNets_FilterIncompletesListener() = default;
};
}
