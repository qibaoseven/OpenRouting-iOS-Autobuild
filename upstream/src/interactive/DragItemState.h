#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/DragState.h"
namespace interactive {
class DragItemState : public interactive::DragState {
public:
    DragItemState(board::Item* p_item_to_move, geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual void display_default_message();
    virtual interactive::InteractiveState* move_to(geometry::planar::FloatPoint* p_to_location);
    virtual interactive::InteractiveState* button_released();
    board::Item* item_to_move = nullptr;
    using interactive::InteractiveState::button_released;
    using interactive::DragState::move_to;
    using interactive::InteractiveState::display_default_message;
    DragItemState();
    virtual ~DragItemState() = default;
};
}
