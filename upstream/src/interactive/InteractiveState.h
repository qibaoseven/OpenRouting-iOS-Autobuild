#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class InteractiveState : public virtual java::lang::Object {
public:
    InteractiveState(interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual void draw(java::awt::Graphics* p_graphics);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* button_released();
    virtual interactive::InteractiveState* mouse_moved();
    virtual interactive::InteractiveState* mouse_dragged(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* mouse_pressed(geometry::planar::FloatPoint* p_point);
    virtual interactive::InteractiveState* mouse_wheel_moved(int32_t p_rotation);
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual interactive::InteractiveState* complete();
    virtual interactive::InteractiveState* cancel();
    virtual bool change_layer_action(int32_t p_new_layer);
    virtual interactive::InteractiveState* process_logfile_point(geometry::planar::FloatPoint* p_point);
    virtual void display_default_message();
    virtual QString get_help_id();
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual void set_toolbar();
    interactive::BoardHandling* hdlg = nullptr;
    interactive::InteractiveState* return_state = nullptr;
    interactive::Logfile* logfile = nullptr;
    java::util::ResourceBundle resources{};
    InteractiveState() = default;
    virtual ~InteractiveState() = default;
};
}
