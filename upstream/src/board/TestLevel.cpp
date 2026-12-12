#include "board/TestLevel.h"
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
TestLevel::TestLevel(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::TestLevel* TestLevel::RELEASE_VERSION = new TestLevel(QString::fromUtf8("RELEASE_VERSION"), 0);

board::TestLevel* TestLevel::CRITICAL_DEBUGGING_OUTPUT = new TestLevel(QString::fromUtf8("CRITICAL_DEBUGGING_OUTPUT"), 1);

board::TestLevel* TestLevel::ALL_DEBUGGING_OUTPUT = new TestLevel(QString::fromUtf8("ALL_DEBUGGING_OUTPUT"), 2);

java::Array<board::TestLevel*> TestLevel::values() {
    java::Array<board::TestLevel*> a(3);
    a[0] = RELEASE_VERSION;
    a[1] = CRITICAL_DEBUGGING_OUTPUT;
    a[2] = ALL_DEBUGGING_OUTPUT;
    return a;
}
}
