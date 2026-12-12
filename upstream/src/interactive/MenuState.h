#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class MenuState : public interactive::InteractiveState {
public:
    MenuState(interactive::BoardHandling* p_board_handle, interactive::Logfile* p_logfile);
    virtual java::swing::JPopupMenu* get_popup_menu();
    virtual interactive::InteractiveState* select_items(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* swap_pin(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* key_typed(int32_t p_key_char);
    virtual interactive::InteractiveState* complete();
    virtual interactive::InteractiveState* cancel();
    virtual void set_toolbar();
    using interactive::InteractiveState::key_typed;
    using interactive::InteractiveState::get_popup_menu;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::cancel;
    using interactive::InteractiveState::set_toolbar;
    MenuState() = default;
    virtual ~MenuState() = default;
};
}
