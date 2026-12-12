#include "board/Unit.h"
#include "board/fr_package.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
Unit::Unit(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::Unit* Unit::MIL = new Unit(QString::fromUtf8("\x6d\x69\x6c", 3), 0);

board::Unit* Unit::INCH = new Unit(QString::fromUtf8("\x69\x6e\x63\x68", 4), 1);

board::Unit* Unit::MM = new Unit(QString::fromUtf8("\x6d\x6d", 2), 2);

board::Unit* Unit::UM = new Unit(QString::fromUtf8("\x75\x6d", 2), 3);

QString Unit::toString() {
    return this->name;
}

double Unit::scale(double p_value, board::Unit* p_from_unit, board::Unit* p_to_unit) {
    double result;
    if (java::fr_eq(p_from_unit, p_to_unit)) {
        (java::fr_assign(result, p_value));
    } else     if (java::fr_eq(p_from_unit, INCH)) {
        if (java::fr_eq(p_to_unit, MIL)) {
            (java::fr_assign(result, (p_value * 1000.0)));
        } else         if (java::fr_eq(p_to_unit, MM)) {
            (java::fr_assign(result, (p_value * INCH_TO_MM)));
        } else {
            (java::fr_assign(result, ((p_value * INCH_TO_MM) * 1000.0)));
        }
    } else     if (java::fr_eq(p_from_unit, MIL)) {
        if (java::fr_eq(p_to_unit, INCH)) {
            (java::fr_assign(result, (p_value / 1000.0)));
        } else         if (java::fr_eq(p_to_unit, MM)) {
            (java::fr_assign(result, (p_value * INCH_TO_MM)));
        } else {
            (java::fr_assign(result, ((p_value * INCH_TO_MM) * 1000.0)));
        }
    } else     if (java::fr_eq(p_from_unit, MM)) {
        if (java::fr_eq(p_to_unit, INCH)) {
            (java::fr_assign(result, (p_value / INCH_TO_MM)));
        } else         if (java::fr_eq(p_to_unit, UM)) {
            (java::fr_assign(result, (p_value * 1000)));
        } else {
            (java::fr_assign(result, ((p_value * 1000.0) / INCH_TO_MM)));
        }
    } else {
        if (java::fr_eq(p_to_unit, INCH)) {
            (java::fr_assign(result, (p_value / (INCH_TO_MM * 1000.0))));
        } else         if (java::fr_eq(p_to_unit, MM)) {
            (java::fr_assign(result, (p_value / 1000.0)));
        } else {
            (java::fr_assign(result, (p_value / INCH_TO_MM)));
        }
    }
    return result;
}

board::Unit* Unit::from_string(QString p_string) {
    board::Unit* result = nullptr;
    if (java::fr_eq(p_string.compare(QString::fromUtf8("\x6d\x69\x6c", 3), Qt::CaseInsensitive), 0)) {
        (java::fr_assign(result, MIL));
    } else     if (java::fr_eq(p_string.compare(QString::fromUtf8("\x69\x6e\x63\x68", 4), Qt::CaseInsensitive), 0)) {
        (java::fr_assign(result, INCH));
    } else     if (java::fr_eq(p_string.compare(QString::fromUtf8("\x6d\x6d", 2), Qt::CaseInsensitive), 0)) {
        (java::fr_assign(result, MM));
    } else     if (java::fr_eq(p_string.compare(QString::fromUtf8("\x75\x6d", 2), Qt::CaseInsensitive), 0)) {
        (java::fr_assign(result, UM));
    } else {
        (java::fr_assign(result, nullptr));
    }
    return result;
}

java::Array<board::Unit*> Unit::values() {
    java::Array<board::Unit*> a(4);
    a[0] = MIL;
    a[1] = INCH;
    a[2] = MM;
    a[3] = UM;
    return a;
}
}
