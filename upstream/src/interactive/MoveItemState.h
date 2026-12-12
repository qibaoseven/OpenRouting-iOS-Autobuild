#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class MoveItemState : public interactive::InteractiveState {
public:
    static interactive::MoveItemState* get_instance(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    MoveItemState(geometry::planar::FloatPoint* p_location, java::util::TreeSet<board::Item*>* p_item_list, java::util::TreeSet<board::Component*>* p_component_list, board::Component* p_first_component, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual void add_to_net_items_list(board::Item* p_item, int32_t p_net_no);
    virtual interactive::InteractiveState* mouse_moved();
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* complete();
    virtual interactive::InteractiveState* cancel();
    virtual interactive::InteractiveState* mouse_wheel_moved(int32_t p_rotation);
    virtual void move(geometry::planar::FloatPoint* p_new_position);
    virtual geometry::planar::Vector* adjust_to_placement_grid(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor);
    virtual void rotate(double p_angle_in_degree);
    virtual void turn_45_degree(int32_t p_factor);
    virtual void change_placement_side();
    virtual void reset_rotation();
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual QString get_help_id();
    virtual void draw(java::awt::Graphics* p_graphics);
    java::util::TreeSet<board::Item*>* item_list = nullptr;
    java::util::TreeSet<board::Component*>* component_list = nullptr;
    board::Component* grid_snap_component = nullptr;
    geometry::planar::IntPoint* current_position = nullptr;
    geometry::planar::IntPoint* previous_position = nullptr;
    java::util::Collection<board::ClearanceViolation*>* clearance_violations = nullptr;
    java::util::Collection<interactive::MoveItemState_NetItems*>* net_items_list = nullptr;
    bool observers_activated = false;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::mouse_wheel_moved;
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::cancel;
    using interactive::InteractiveState::draw;
    using interactive::InteractiveState::key_typed;
    using interactive::InteractiveState::process_logfile_point;
    MoveItemState();
    virtual ~MoveItemState() = default;
};
class MoveItemState_NetItems : public virtual java::lang::Object {
public:
    MoveItemState_NetItems(int32_t p_net_no, java::util::Collection<board::Item*>* p_items);
    int32_t net_no = 0;
    java::util::Collection<board::Item*>* items = nullptr;
    MoveItemState_NetItems() = default;
    virtual ~MoveItemState_NetItems() = default;
};
}
