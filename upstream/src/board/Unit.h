#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class Unit : public java::lang::Enum {
public:
    static board::Unit* MIL;
    static board::Unit* INCH;
    static board::Unit* MM;
    static board::Unit* UM;
    static constexpr double INCH_TO_MM = 25.4;
    static java::Array<board::Unit*> values();
    Unit(QString p_name, int32_t p_ord = 0);
    static double scale(double p_value, board::Unit* p_from_unit, board::Unit* p_to_unit);
    static board::Unit* from_string(QString p_string);
    QString toString() override;
    virtual ~Unit() = default;
};
}
