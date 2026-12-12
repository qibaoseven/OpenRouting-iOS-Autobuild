#include "board/AngleRestriction.h"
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
board::AngleRestriction* AngleRestriction::NONE = new board::AngleRestriction(QString::fromUtf8("\x6e\x6f\x6e\x65", 4), 0);

board::AngleRestriction* AngleRestriction::FORTYFIVE_DEGREE = new board::AngleRestriction(QString::fromUtf8("\x34\x35\x20\x64\x65\x67\x72\x65\x65", 9), 1);

board::AngleRestriction* AngleRestriction::NINETY_DEGREE = new board::AngleRestriction(QString::fromUtf8("\x39\x30\x20\x64\x65\x67\x72\x65\x65", 9), 2);

java::Array<board::AngleRestriction*> AngleRestriction::arr({AngleRestriction::NONE, AngleRestriction::FORTYFIVE_DEGREE, AngleRestriction::NINETY_DEGREE});

AngleRestriction::AngleRestriction(QString p_name, int32_t p_no) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
}

QString AngleRestriction::to_string() {
    return this->name;
}

int32_t AngleRestriction::get_no() {
    return java::fr_num(this->no);
}
}
