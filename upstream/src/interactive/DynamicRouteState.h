#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/RouteState.h"
namespace interactive {
class DynamicRouteState : public interactive::RouteState {
public:
    DynamicRouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* mouse_moved();
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual QString get_help_id();
    using interactive::RouteState::key_typed;
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::get_popup_menu;
    DynamicRouteState() = default;
    virtual ~DynamicRouteState() = default;
};
}
