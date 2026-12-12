#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class FixedState : public java::lang::Enum {
public:
    static board::FixedState* UNFIXED;
    static board::FixedState* SHOVE_FIXED;
    static board::FixedState* USER_FIXED;
    static board::FixedState* SYSTEM_FIXED;
    static java::Array<board::FixedState*> values();
    FixedState(QString p_name, int32_t p_ord = 0);
    virtual ~FixedState() = default;
};
}
