#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class PlaceControl : public designformats::specctra::ScopeKeyword {
public:
    PlaceControl();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static bool read_flip_style_rotate_first(designformats::specctra::Scanner* p_scanner);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~PlaceControl() = default;
};
}}
