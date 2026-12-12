#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/CornerItemConstructionState.h"
namespace interactive {
class PolygonShapeConstructionState : public interactive::CornerItemConstructionState {
public:
    static interactive::PolygonShapeConstructionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    PolygonShapeConstructionState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* complete();
    virtual void display_default_message();
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::display_default_message;
    PolygonShapeConstructionState() = default;
    virtual ~PolygonShapeConstructionState() = default;
};
}
