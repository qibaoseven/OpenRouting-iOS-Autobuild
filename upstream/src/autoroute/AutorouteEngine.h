#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace autoroute {
class AutorouteEngine_AutorouteResult : public java::lang::Enum {
public:
    static autoroute::AutorouteEngine_AutorouteResult* ALREADY_CONNECTED;
    static autoroute::AutorouteEngine_AutorouteResult* ROUTED;
    static autoroute::AutorouteEngine_AutorouteResult* NOT_ROUTED;
    static autoroute::AutorouteEngine_AutorouteResult* INSERT_ERROR;
    static java::Array<autoroute::AutorouteEngine_AutorouteResult*> values();
    AutorouteEngine_AutorouteResult(QString p_name, int32_t p_ord = 0);
    virtual ~AutorouteEngine_AutorouteResult() = default;
};
}
