#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/RouteState.h"
namespace interactive {
class StitchRouteState : public interactive::RouteState {
public:
    StitchRouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* add_corner(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* mouse_moved();
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual QString get_help_id();
    virtual void draw(java::awt::Graphics* p_graphics);
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::RouteState::draw;
    using interactive::RouteState::add_corner;
    StitchRouteState() = default;
    virtual ~StitchRouteState() = default;
};
}
