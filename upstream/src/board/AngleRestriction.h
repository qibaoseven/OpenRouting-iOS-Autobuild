#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class AngleRestriction : public virtual java::lang::Object {
public:
    static board::AngleRestriction* NONE;
    static board::AngleRestriction* FORTYFIVE_DEGREE;
    static board::AngleRestriction* NINETY_DEGREE;
    static java::Array<board::AngleRestriction*> arr;
    virtual QString to_string();
    virtual int32_t get_no();
    AngleRestriction(QString p_name, int32_t p_no);
    QString name{};
    int32_t no = 0;
    AngleRestriction() = default;
    virtual ~AngleRestriction() = default;
};
}
