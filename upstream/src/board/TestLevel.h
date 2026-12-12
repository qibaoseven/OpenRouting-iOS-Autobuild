#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class TestLevel : public java::lang::Enum {
public:
    static board::TestLevel* RELEASE_VERSION;
    static board::TestLevel* CRITICAL_DEBUGGING_OUTPUT;
    static board::TestLevel* ALL_DEBUGGING_OUTPUT;
    static java::Array<board::TestLevel*> values();
    TestLevel(QString p_name, int32_t p_ord = 0);
    virtual ~TestLevel() = default;
};
}
