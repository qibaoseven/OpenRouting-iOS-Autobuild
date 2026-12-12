#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class CopyItemState : public interactive::InteractiveState {
public:
    static interactive::CopyItemState* get_instance(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    CopyItemState(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* mouse_moved();
    virtual void change_position(geometry::planar::FloatPoint* p_new_position);
    virtual bool change_layer_action(int32_t p_new_layer);
    virtual void insert();
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_location);
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual java::swing::JPopupMenu* get_popup_menu();
    static library::Padstack* change_padstack_layers(library::Padstack* p_old_padstack, int32_t p_new_layer, board::RoutingBoard* p_board, java::util::TreeMap<library::Padstack*, library::Padstack*>* p_padstack_pairs);
    java::util::Collection<board::Item*>* item_list = nullptr;
    geometry::planar::Point* start_position = nullptr;
    geometry::planar::Point* current_position = nullptr;
    int32_t current_layer = 0;
    bool layer_changed = false;
    geometry::planar::Point* previous_position = nullptr;
    using interactive::InteractiveState::change_layer_action;
    using interactive::InteractiveState::process_logfile_point;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::mouse_moved;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::draw;
    CopyItemState() = default;
    virtual ~CopyItemState() = default;
};
}
