#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Plane : public designformats::specctra::ScopeKeyword {
public:
    Plane();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par, board::ConductionArea* p_conduction);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Plane() = default;
};
}}
