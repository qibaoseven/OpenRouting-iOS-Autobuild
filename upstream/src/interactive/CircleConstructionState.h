#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class CircleConstructionState : public interactive::InteractiveState {
public:
    static interactive::CircleConstructionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    CircleConstructionState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* mouse_moved();
    virtual interactive::InteractiveState* complete();
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual void display_default_message();
    geometry::planar::FloatPoint* circle_center = nullptr;
    double circle_radius = 0;
    bool observers_activated = false;
    using interactive::InteractiveState::process_logfile_point;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::draw;
    using interactive::InteractiveState::display_default_message;
    CircleConstructionState();
    virtual ~CircleConstructionState() = default;
};
}
