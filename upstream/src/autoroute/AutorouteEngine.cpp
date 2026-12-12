#include "autoroute/AutorouteEngine.h"

namespace autoroute {
AutorouteEngine_AutorouteResult::AutorouteEngine_AutorouteResult(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

autoroute::AutorouteEngine_AutorouteResult* AutorouteEngine_AutorouteResult::ALREADY_CONNECTED = new AutorouteEngine_AutorouteResult(QString::fromUtf8("ALREADY_CONNECTED"), 0);

autoroute::AutorouteEngine_AutorouteResult* AutorouteEngine_AutorouteResult::ROUTED = new AutorouteEngine_AutorouteResult(QString::fromUtf8("ROUTED"), 1);

autoroute::AutorouteEngine_AutorouteResult* AutorouteEngine_AutorouteResult::NOT_ROUTED = new AutorouteEngine_AutorouteResult(QString::fromUtf8("NOT_ROUTED"), 2);

autoroute::AutorouteEngine_AutorouteResult* AutorouteEngine_AutorouteResult::INSERT_ERROR = new AutorouteEngine_AutorouteResult(QString::fromUtf8("INSERT_ERROR"), 3);

java::Array<autoroute::AutorouteEngine_AutorouteResult*> AutorouteEngine_AutorouteResult::values() {
    java::Array<autoroute::AutorouteEngine_AutorouteResult*> a(4);
    a[0] = ALREADY_CONNECTED;
    a[1] = ROUTED;
    a[2] = NOT_ROUTED;
    a[3] = INSERT_ERROR;
    return a;
}
}
