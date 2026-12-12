#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Placement : public designformats::specctra::ScopeKeyword {
public:
    Placement();
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    virtual ~Placement() = default;
};
}}
