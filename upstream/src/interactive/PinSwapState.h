#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/InteractiveState.h"
namespace interactive {
class PinSwapState : public interactive::InteractiveState {
public:
    static interactive::InteractiveState* get_instance(board::Pin* p_pin_to_swap, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    PinSwapState(board::Pin* p_pin_to_swap, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    virtual interactive::InteractiveState* left_button_clicked(geometry::planar::FloatPoint* p_location);
    virtual interactive::InteractiveState* complete();
    virtual void draw(java::awt::Graphics* p_graphics);
    board::Pin* from_pin = nullptr;
    board::Pin* to_pin = nullptr;
    java::util::TreeSet<board::Pin*>* swappable_pins = nullptr;
    using interactive::InteractiveState::left_button_clicked;
    using interactive::InteractiveState::complete;
    using interactive::InteractiveState::draw;
    PinSwapState();
    virtual ~PinSwapState() = default;
};
}
