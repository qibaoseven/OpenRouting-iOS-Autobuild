#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/SelectRegionState.h"
namespace interactive {
class SelectItemsInRegionState : public interactive::SelectRegionState {
public:
    static interactive::SelectItemsInRegionState* get_instance(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    static interactive::SelectItemsInRegionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    SelectItemsInRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* complete();
    virtual void select_all_in_region();
    using interactive::InteractiveState::complete;
    SelectItemsInRegionState() = default;
    virtual ~SelectItemsInRegionState() = default;
};
}
