#include "board/BoardObserverAdaptor.h"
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
BoardObserverAdaptor::BoardObserverAdaptor() {
    this->active = false;
}

void BoardObserverAdaptor::notify_deleted(board::Item* p_item) {

}

void BoardObserverAdaptor::notify_changed(board::Item* p_item) {

}

void BoardObserverAdaptor::notify_new(board::Item* p_item) {

}

void BoardObserverAdaptor::notify_moved(board::Component* p_component) {

}

void BoardObserverAdaptor::activate() {
    (java::fr_assign(this->active, true));
}

void BoardObserverAdaptor::deactivate() {
    (java::fr_assign(this->active, false));
}

bool BoardObserverAdaptor::is_active() {
    return java::fr_num(this->active);
}
}
