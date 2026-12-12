#include "board/PrintableShape.h"
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"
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
PrintableShape::PrintableShape(java::util::Locale p_locale) {
    (java::fr_assign(this->locale, p_locale));
}

PrintableShape_Circle::PrintableShape_Circle(geometry::planar::FloatPoint* p_center, double p_radius, java::util::Locale p_locale) : board::PrintableShape(p_locale) {
    (java::fr_assign(this->center, p_center));
    (java::fr_assign(this->radius, p_radius));
}

QString PrintableShape_Circle::toString() {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), this->locale);
    QString result = (resources.getString(QString::fromUtf8("\x63\x69\x72\x63\x6c\x65", 6)) + QString::fromUtf8("\x3a\x20", 2));
    if (((!java::fr_eq(center->x, 0)) || (!java::fr_eq(center->y, 0)))) {
        QString center_string = ((resources.getString(QString::fromUtf8("\x63\x65\x6e\x74\x65\x72", 6)) + QString::fromUtf8("\x20\x3d", 2)) + center->to_string(java::fr_deref(this->locale)));
        (result += center_string);
    }
    java::text::NumberFormat* nf = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(this->locale));
    nf->setMaximumFractionDigits(4);
    QString radius_string = ((resources.getString(QString::fromUtf8("\x72\x61\x64\x69\x75\x73", 6)) + QString::fromUtf8("\x20\x3d\x20", 3)) + nf->format(static_cast<float>(this->radius)));
    (result += radius_string);
    return result;
}

PrintableShape_Rectangle::PrintableShape_Rectangle(geometry::planar::FloatPoint* p_lower_left, geometry::planar::FloatPoint* p_upper_right, java::util::Locale p_locale) : board::PrintableShape(p_locale) {
    (java::fr_assign(this->lower_left, p_lower_left));
    (java::fr_assign(this->upper_right, p_upper_right));
}

QString PrintableShape_Rectangle::toString() {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), this->locale);
    QString result = ((((((((resources.getString(QString::fromUtf8("\x72\x65\x63\x74\x61\x6e\x67\x6c\x65", 9)) + QString::fromUtf8("\x3a\x20", 2)) + resources.getString(QString::fromUtf8("\x6c\x6f\x77\x65\x72\x5f\x6c\x65\x66\x74", 10))) + QString::fromUtf8("\x20\x3d\x20", 3)) + lower_left->to_string(java::fr_deref(this->locale))) + QString::fromUtf8("\x2c\x20", 2)) + resources.getString(QString::fromUtf8("\x75\x70\x70\x65\x72\x5f\x72\x69\x67\x68\x74", 11))) + QString::fromUtf8("\x20\x3d\x20", 3)) + upper_right->to_string(java::fr_deref(this->locale)));
    return result;
}

PrintableShape_Polygon::PrintableShape_Polygon(java::Array<geometry::planar::FloatPoint*> p_corners, java::util::Locale p_locale) : board::PrintableShape(p_locale) {
    (java::fr_assign(this->corner_arr, p_corners));
}

QString PrintableShape_Polygon::toString() {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), this->locale);
    QString result = (resources.getString(QString::fromUtf8("\x70\x6f\x6c\x79\x67\x6f\x6e", 7)) + QString::fromUtf8("\x3a\x20", 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        if ((java::fr_cmp(i, 0) > 0)) {
            (result += QString::fromUtf8("\x2c\x20", 2));
        }
        (result += this->corner_arr[i]->to_string(java::fr_deref(this->locale)));
    }
    return result;
}
}
