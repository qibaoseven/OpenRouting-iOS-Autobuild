#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/CornerItemConstructionState.h"
namespace interactive {
class HoleConstructionState : public interactive::CornerItemConstructionState {
public:
    static interactive::HoleConstructionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    HoleConstructionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual bool start_ok(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_next_corner);
    virtual interactive::InteractiveState* complete();
    virtual void display_default_message();
    board::ObstacleArea* item_to_modify = nullptr;
    using interactive::CornerItemConstructionState::left_button_clicked;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::display_default_message;
    HoleConstructionState();
    virtual ~HoleConstructionState() = default;
};
}
