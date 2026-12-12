#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class SelectedItemState : public interactive::InteractiveState {
public:
    static interactive::SelectedItemState* get_instance(java::util::TreeSet<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    SelectedItemState(java::util::TreeSet<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual java::util::Collection<board::Item*>* get_item_list();
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* mouse_dragged(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual void fix_items();
    virtual void unfix_items();
    virtual interactive::InteractiveState* assign_items_to_new_net();
    virtual interactive::InteractiveState* assign_items_to_new_group();
    virtual interactive::InteractiveState* delete_items();
    virtual interactive::InteractiveState* cutout_items();
    virtual interactive::InteractiveState* autoroute(datastructures::Stoppable* p_stoppable_thread);
    virtual interactive::InteractiveState* fanout(datastructures::Stoppable* p_stoppable_thread);
    virtual interactive::InteractiveState* pull_tight(datastructures::Stoppable* p_stoppable_thread);
    virtual interactive::InteractiveState* assign_clearance_class(int32_t p_cl_class_index);
    virtual interactive::InteractiveState* extent_to_whole_nets();
    virtual interactive::InteractiveState* extent_to_whole_components();
    virtual interactive::InteractiveState* extent_to_whole_connected_sets();
    virtual interactive::InteractiveState* extent_to_whole_connections();
    virtual interactive::InteractiveState* toggle_select(geometry::planar::FloatPoint* p_point);
    virtual void toggle_clearance_violations();
    virtual interactive::InteractiveState* filter();
    virtual interactive::SelectedItemState* info();
    virtual QString get_help_id();
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual void set_toolbar();
    virtual void display_default_message();
    java::util::TreeSet<board::Item*>* item_list = nullptr;
    interactive::ClearanceViolations* clearance_violations = nullptr;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::get_help_id;
    using interactive::InteractiveState::draw;
    using interactive::InteractiveState::key_typed;
    using interactive::InteractiveState::display_default_message;
    using interactive::InteractiveState::mouse_dragged;
    using interactive::InteractiveState::set_toolbar;
    SelectedItemState();
    virtual ~SelectedItemState() = default;
};
}
