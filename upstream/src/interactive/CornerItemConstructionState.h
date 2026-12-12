#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class CornerItemConstructionState : public interactive::InteractiveState {
public:
    CornerItemConstructionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* add_corner(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* mouse_moved();
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual void add_corner_for_snap_angle();
    virtual geometry::planar::IntPoint* snap(geometry::planar::IntPoint* p_point);
    java::util::LinkedList<geometry::planar::IntPoint*>* corner_list = nullptr;
    geometry::planar::FloatPoint* snapped_mouse_position = nullptr;
    bool observers_activated = false;
    using interactive::InteractiveState::process_logfile_point;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::draw;
    CornerItemConstructionState();
    virtual ~CornerItemConstructionState() = default;
};
}
