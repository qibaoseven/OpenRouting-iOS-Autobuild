#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Keyword.h"
namespace designformats { namespace specctra {
class ScopeKeyword : public designformats::specctra::Keyword {
public:
    ScopeKeyword(QString p_name);
    static bool skip_scope(designformats::specctra::Scanner* p_scanner);
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    ScopeKeyword() = default;
    virtual ~ScopeKeyword() = default;
};
}}
