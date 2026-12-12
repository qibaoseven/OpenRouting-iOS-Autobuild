#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/DragState.h"
namespace interactive {
class MakeSpaceState : public interactive::DragState {
public:
    MakeSpaceState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* move_to(geometry::planar::FloatPoint* p_to_location);
    virtual interactive::InteractiveState* button_released();
    virtual void draw(java::awt::Graphics* p_graphics);
    interactive::Route* route = nullptr;
    using interactive::InteractiveState::button_released;
    using interactive::InteractiveState::draw;
    using interactive::DragState::move_to;
    MakeSpaceState() = default;
    virtual ~MakeSpaceState() = default;
};
}
