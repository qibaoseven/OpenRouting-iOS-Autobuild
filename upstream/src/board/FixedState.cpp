#include "board/FixedState.h"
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
FixedState::FixedState(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::FixedState* FixedState::UNFIXED = new FixedState(QString::fromUtf8("UNFIXED"), 0);

board::FixedState* FixedState::SHOVE_FIXED = new FixedState(QString::fromUtf8("SHOVE_FIXED"), 1);

board::FixedState* FixedState::USER_FIXED = new FixedState(QString::fromUtf8("USER_FIXED"), 2);

board::FixedState* FixedState::SYSTEM_FIXED = new FixedState(QString::fromUtf8("SYSTEM_FIXED"), 3);

java::Array<board::FixedState*> FixedState::values() {
    java::Array<board::FixedState*> a(4);
    a[0] = UNFIXED;
    a[1] = SHOVE_FIXED;
    a[2] = USER_FIXED;
    a[3] = SYSTEM_FIXED;
    return a;
}
}
