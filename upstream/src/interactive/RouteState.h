#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class RouteState : public interactive::InteractiveState {
public:
    static interactive::RouteState* get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    RouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    static board::Item* start_ok(geometry::planar::IntPoint* p_location, interactive::BoardHandling* p_hdlg);
    static board::Item* pick_routing_item(geometry::planar::IntPoint* p_location, int32_t p_layer_no, interactive::BoardHandling* p_hdlg);
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual interactive::InteractiveState* add_corner(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* cancel();
    virtual bool change_layer_action(int32_t p_new_layer);
    static java::Array<int32_t> get_route_net_numbers_at_tie_pin(board::Pin* p_pin, int32_t p_layer);
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual void display_default_message();
    interactive::Route* route = nullptr;
    java::util::TreeSet<board::Item*>* routing_target_set = nullptr;
    bool observers_activated = false;
    using interactive::InteractiveState::key_typed;
    using interactive::InteractiveState::change_layer_action;
    using interactive::InteractiveState::process_logfile_point;
    using interactive::InteractiveState::cancel;
    using interactive::InteractiveState::draw;
    using interactive::InteractiveState::display_default_message;
    RouteState();
    virtual ~RouteState() = default;
};
}
