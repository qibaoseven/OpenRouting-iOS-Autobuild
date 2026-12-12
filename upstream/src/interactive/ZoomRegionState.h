#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/SelectRegionState.h"
namespace interactive {
class ZoomRegionState : public interactive::SelectRegionState {
public:
    static interactive::ZoomRegionState* get_instance(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    static interactive::ZoomRegionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    ZoomRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* complete();
    virtual void zoom_region();
    using interactive::InteractiveState::complete;
    ZoomRegionState() = default;
    virtual ~ZoomRegionState() = default;
};
}
