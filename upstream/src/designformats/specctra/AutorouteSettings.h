#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class AutorouteSettings : public virtual java::lang::Object {
public:
    static interactive::AutorouteSettings* read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static interactive::AutorouteSettings* read_layer_rule(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, interactive::AutorouteSettings* p_settings);
    static void write_scope(datastructures::IndentFileWriter* p_file, interactive::AutorouteSettings* p_settings, board::LayerStructure* p_layer_structure, datastructures::IdentifierType* p_identifier_type);
    AutorouteSettings() = default;
    virtual ~AutorouteSettings() = default;
};
}}
