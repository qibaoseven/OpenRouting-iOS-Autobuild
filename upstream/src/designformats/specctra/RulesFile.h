#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class RulesFile : public virtual java::lang::Object {
public:
    static void write(interactive::BoardHandling* p_board_handling, java::io::OutputStream* p_output_stream, QString p_design_name);
    static bool read(java::io::InputStream* p_input_stream, QString p_design_name, interactive::BoardHandling* p_board_handling);
    static void write_rules(designformats::specctra::WriteScopeParameter* p_par, QString p_design_name);
    static void add_rules(java::util::Collection<designformats::specctra::Rule*>* p_rules, board::BasicBoard* p_board, QString p_layer_name);
    static bool add_layer_rules(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board);
    static bool read_via_info(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board);
    static bool read_via_rule(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board);
    static bool read_net_class(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, board::BasicBoard* p_board);
    RulesFile() = default;
    virtual ~RulesFile() = default;
};
}}
