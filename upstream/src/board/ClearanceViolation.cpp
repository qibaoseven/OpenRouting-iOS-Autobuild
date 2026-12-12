#include "board/ClearanceViolation.h"
#include "board/fr_package.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/ConvexShape.h"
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
ClearanceViolation::ClearanceViolation(board::Item* p_first_item, board::Item* p_second_item, geometry::planar::ConvexShape* p_shape, int32_t p_layer) {
    (java::fr_assign(this->first_item, p_first_item));
    (java::fr_assign(this->second_item, p_second_item));
    (java::fr_assign(this->shape, p_shape));
    (java::fr_assign(this->layer, p_layer));
}

void ClearanceViolation::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x5f\x32", 21)));
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)));
    p_window->append(shape->centre_of_gravity());
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x77\x69\x64\x74\x68", 5))) + QString::fromUtf8("\x20", 1)));
    p_window->append((2 * this->shape->smallest_radius()));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72", 5))) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->first_item->board->layer_structure->arr[this->layer]->name);
    p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x62\x65\x74\x77\x65\x65\x6e", 7))));
    p_window->newline();
    p_window->indent();
    first_item->print_info(p_window, p_locale);
    p_window->indent();
    second_item->print_info(p_window, p_locale);
}
}
