#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class SessionToEagle : public virtual java::lang::Object {
public:
    static bool get_instance(java::io::InputStream* p_session, java::io::OutputStream* p_output_stream, board::BasicBoard* p_board);
    SessionToEagle(designformats::specctra::Scanner* p_scanner, java::io::OutputStreamWriter* p_out_file, board::BasicBoard* p_board, board::Unit* p_unit, double p_session_file_scale_dominator, double p_board_scale_factor);
    virtual bool process_session_scope();
    virtual bool process_placement_scope();
    virtual bool process_component_placement();
    virtual bool process_routes_scope();
    virtual bool process_network_scope();
    virtual bool process_net_scope();
    virtual bool process_wire_scope(QString p_net_name);
    virtual bool process_via_scope(QString p_net_name);
    virtual QString get_eagle_layer_string(int32_t p_layer_no);
    virtual bool process_swapped_pins();
    virtual bool process_swapped_pins(int32_t p_component_no);
    virtual void write_pin_swap(board::Pin* p_pin_1, board::Pin* p_pin_2);
    designformats::specctra::Scanner* scanner = nullptr;
    java::io::OutputStreamWriter* out_file = nullptr;
    board::BasicBoard* board = nullptr;
    designformats::specctra::LayerStructure* specctra_layer_structure = nullptr;
    board::Unit* unit = nullptr;
    double session_file_scale_denominator = 0;
    double board_scale_factor = 0;
    SessionToEagle() = default;
    virtual ~SessionToEagle() = default;
};
class SessionToEagle_PinInfo : public virtual java::lang::Object {
public:
    SessionToEagle_PinInfo(board::Pin* p_pin);
    board::Pin* pin = nullptr;
    board::Pin* curr_changed_to = nullptr;
    SessionToEagle_PinInfo() = default;
    virtual ~SessionToEagle_PinInfo() = default;
};
}}
