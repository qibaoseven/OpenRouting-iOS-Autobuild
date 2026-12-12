#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class Signum : public virtual java::lang::Object {
public:
    static datastructures::Signum* POSITIVE;
    static datastructures::Signum* NEGATIVE;
    static datastructures::Signum* ZERO;
    static datastructures::Signum* of(double p_value);
    static int32_t as_int(double p_value);
    virtual QString to_string();
    virtual datastructures::Signum* negate();
    Signum(QString p_name);
    QString name{};
    Signum() = default;
    virtual ~Signum() = default;
};
}
