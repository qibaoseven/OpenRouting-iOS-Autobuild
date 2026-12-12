#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/MenuState.h"
namespace interactive {
class RouteMenuState : public interactive::MenuState {
public:
    static interactive::RouteMenuState* get_instance(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    RouteMenuState(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual void display_default_message();
    virtual QString get_help_id();
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::display_default_message;
    RouteMenuState() = default;
    virtual ~RouteMenuState() = default;
};
}
