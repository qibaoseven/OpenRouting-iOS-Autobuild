#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class DragState : public interactive::InteractiveState {
public:
    static interactive::DragState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    DragState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* move_to(geometry::planar::FloatPoint* p_to_location) = 0;
    virtual interactive::InteractiveState* mouse_dragged(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* complete();
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    geometry::planar::FloatPoint* previous_location = nullptr;
    bool something_dragged = false;
    bool observers_activated = false;
    using interactive::InteractiveState::process_logfile_point;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::mouse_dragged;
    DragState();
    virtual ~DragState() = default;
};
}
