#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/MenuState.h"
namespace interactive {
class DragMenuState : public interactive::MenuState {
public:
    static interactive::DragMenuState* get_instance(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    DragMenuState(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* mouse_pressed(geometry::planar::FloatPoint* p_point);
    virtual QString get_help_id();
    using interactive::InteractiveState::mouse_pressed;
    using interactive::InteractiveState::get_help_id;
    DragMenuState() = default;
    virtual ~DragMenuState() = default;
};
}
