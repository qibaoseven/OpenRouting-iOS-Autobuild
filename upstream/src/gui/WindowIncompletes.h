#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
namespace gui {
class WindowIncompletes : public gui::WindowObjectListWithFilter {
public:
    WindowIncompletes(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowIncompletes() = default;
    virtual ~WindowIncompletes() = default;
};
}
