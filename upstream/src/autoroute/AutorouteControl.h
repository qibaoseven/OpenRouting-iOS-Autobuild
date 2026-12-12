#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace autoroute {
class AutorouteControl_ExpansionCostFactor : public virtual java::lang::Object {
public:
    AutorouteControl_ExpansionCostFactor(double p_horizontal, double p_vertical);
    double horizontal = 0;
    double vertical = 0;
    AutorouteControl_ExpansionCostFactor() = default;
    virtual ~AutorouteControl_ExpansionCostFactor() = default;
};
}
