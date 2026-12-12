#pragma once

#include <cstdint>

namespace board {
class RoutingBoard;
class Item;
class Pin;
}
namespace interactive {
class BoardHandling;
class InteractiveActionThread;
class Settings;
}

namespace autoroute2 {

struct Airline {
    bool valid = false;
    int32_t x0 = 0;
    int32_t y0 = 0;
    int32_t x1 = 0;
    int32_t y1 = 0;
};

Airline current_airline();

bool run_session(interactive::BoardHandling* hdlg, interactive::InteractiveActionThread* thread);

// 1 routed, 2 already connected, 0 not routed.
int route_item(board::RoutingBoard* board, board::Item* item, interactive::Settings* settings,
    int via_costs, interactive::InteractiveActionThread* thread);
int fanout_pin(board::RoutingBoard* board, board::Pin* pin, interactive::Settings* settings,
    int ripup_costs, interactive::InteractiveActionThread* thread);

}
