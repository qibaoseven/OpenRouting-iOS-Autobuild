#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/MenuState.h"
namespace interactive {
class SelectMenuState : public interactive::MenuState {
public:
    static interactive::SelectMenuState* get_instance(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    SelectMenuState(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* mouse_dragged(geometry::planar::FloatPoint* p_point);
    virtual void display_default_message();
    virtual QString get_help_id();
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_dragged;
    using interactive::InteractiveState::display_default_message;
    SelectMenuState() = default;
    virtual ~SelectMenuState() = default;
};
}
