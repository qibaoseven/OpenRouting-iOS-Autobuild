#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/SelectRegionState.h"
namespace interactive {
class CutoutRouteState : public interactive::SelectRegionState {
public:
    static interactive::CutoutRouteState* get_instance(java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    static interactive::CutoutRouteState* get_instance(java::util::Collection<board::Item*>* p_item_list, geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    CutoutRouteState(java::util::Collection<board::PolylineTrace*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* complete();
    virtual void cutout_route();
    virtual void draw(java::awt::Graphics* p_graphics);
    java::util::Collection<board::PolylineTrace*>* trace_list = nullptr;
    using interactive::InteractiveState::complete;
    using interactive::SelectRegionState::draw;
    CutoutRouteState() = default;
    virtual ~CutoutRouteState() = default;
};
}
