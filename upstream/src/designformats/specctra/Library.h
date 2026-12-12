#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Library : public designformats::specctra::ScopeKeyword {
public:
    Library();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    static void write_padstack_scope(designformats::specctra::WriteScopeParameter* p_par, library::Padstack* p_padstack);
    static bool read_padstack_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, designformats::specctra::CoordinateTransform* p_coordinate_transform, library::Padstacks* p_board_padstacks);
    virtual void generate_missing_keepout_names(QString p_keepout_type, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_keepout_list);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Library() = default;
};
}}
