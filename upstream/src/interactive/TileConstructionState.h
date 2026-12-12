#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/CornerItemConstructionState.h"
namespace interactive {
class TileConstructionState : public interactive::CornerItemConstructionState {
public:
    static interactive::TileConstructionState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    TileConstructionState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* complete();
    virtual void remove_concave_corners();
    virtual void remove_concave_corners_at_close();
    virtual void display_default_message();
    using interactive::CornerItemConstructionState::process_logfile_point;
    using interactive::CornerItemConstructionState::left_button_clicked;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::display_default_message;
    TileConstructionState() = default;
    virtual ~TileConstructionState() = default;
};
}
