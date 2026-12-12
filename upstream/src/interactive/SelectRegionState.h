#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class SelectRegionState : public interactive::InteractiveState {
public:
    SelectRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* button_released();
    virtual interactive::InteractiveState* mouse_dragged(geometry::planar::FloatPoint* p_point);
    virtual void draw(java::awt::Graphics* p_graphics);
    geometry::planar::FloatPoint* corner1 = nullptr;
    geometry::planar::FloatPoint* corner2 = nullptr;
    using interactive::InteractiveState::draw;
    using interactive::InteractiveState::button_released;
    using interactive::InteractiveState::mouse_dragged;
    SelectRegionState();
    virtual ~SelectRegionState() = default;
};
}
