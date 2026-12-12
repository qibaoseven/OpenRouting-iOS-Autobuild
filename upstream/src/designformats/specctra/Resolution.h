#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Resolution : public designformats::specctra::ScopeKeyword {
public:
    Resolution();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(datastructures::IndentFileWriter* p_file, board::Communication* p_board_communication);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Resolution() = default;
};
}}
