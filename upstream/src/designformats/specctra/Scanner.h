#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Scanner : public virtual java::lang::Object {
public:
    virtual java::lang::Object* next_token() = 0;
    virtual void yybegin(int32_t p_new_state) = 0;
    virtual ~Scanner() = default;
};
}}
