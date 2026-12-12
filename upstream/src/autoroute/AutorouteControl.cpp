#include "autoroute/AutorouteControl.h"

namespace autoroute {
AutorouteControl_ExpansionCostFactor::AutorouteControl_ExpansionCostFactor(double p_horizontal, double p_vertical) {
    (java::fr_assign(this->horizontal, p_horizontal));
    (java::fr_assign(this->vertical, p_vertical));
}
}
