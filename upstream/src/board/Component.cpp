#include "board/Component.h"
#include "board/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "library/Package.h"
#include "datastructures/UndoableObjects.h"
#include "library/LogicalPart.h"
#include "library/Package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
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
Component::Component(QString p_name, geometry::planar::Point* p_location, double p_rotation_in_degree, bool p_on_front, library::Package* p_package_front, library::Package* p_package_back, int32_t p_no, bool p_position_fixed) {
    this->logical_part = nullptr;
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->location, p_location));
    (java::fr_assign(this->rotation_in_degree, p_rotation_in_degree));
    while ((java::fr_cmp(this->rotation_in_degree, 360) >= 0)) {
            (this->rotation_in_degree -= 360);
        }
    while ((java::fr_cmp(this->rotation_in_degree, 0) < 0)) {
            (this->rotation_in_degree += 360);
        }
    (java::fr_assign(this->on_front, p_on_front));
    (java::fr_assign(this->lib_package_front, p_package_front));
    (java::fr_assign(this->lib_package_back, p_package_back));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->position_fixed, p_position_fixed));
}

Component::Component() {
    this->logical_part = nullptr;
}

geometry::planar::Point* Component::get_location() {
    return java::narrow<geometry::planar::Point*>(this->location);
}

double Component::get_rotation_in_degree() {
    return java::fr_num(this->rotation_in_degree);
}

bool Component::is_placed() {
    return java::fr_num((!java::fr_eq(this->location, nullptr)));
}

bool Component::placed_on_front() {
    return java::fr_num(this->on_front);
}

void Component::translate_by(geometry::planar::Vector* p_vector) {
    if ((!java::fr_eq(this->location, nullptr))) {
        (java::fr_assign(this->location, location->translate_by(p_vector)));
    }
}

void Component::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    if (java::fr_eq(p_factor, 0)) {
        return;
    }
    (java::fr_assign(this->rotation_in_degree, (this->rotation_in_degree + (p_factor * 90))));
    while ((java::fr_cmp(this->rotation_in_degree, 360) >= 0)) {
            (this->rotation_in_degree -= 360);
        }
    while ((java::fr_cmp(this->rotation_in_degree, 0) < 0)) {
            (this->rotation_in_degree += 360);
        }
    if ((!java::fr_eq(this->location, nullptr))) {
        (java::fr_assign(this->location, this->location->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    }
}

void Component::rotate(double p_angle_in_degree, geometry::planar::IntPoint* p_pole, bool p_flip_style_rotate_first) {
    if (java::fr_eq(p_angle_in_degree, 0)) {
        return;
    }
    double turn_angle = java::fr_num(p_angle_in_degree);
    if ((p_flip_style_rotate_first && !this->placed_on_front())) {
        (java::fr_assign(turn_angle, (360 - p_angle_in_degree)));
    }
    (java::fr_assign(this->rotation_in_degree, (this->rotation_in_degree + turn_angle)));
    while ((java::fr_cmp(this->rotation_in_degree, 360) >= 0)) {
            (this->rotation_in_degree -= 360);
        }
    while ((java::fr_cmp(this->rotation_in_degree, 0) < 0)) {
            (this->rotation_in_degree += 360);
        }
    if ((!java::fr_eq(this->location, nullptr))) {
        (java::fr_assign(this->location, this->location->to_float()->rotate(java::fr_num(java::lang::Math::toRadians(p_angle_in_degree)), java::narrow<geometry::planar::FloatPoint*>(p_pole->to_float()))->round()));
    }
}

void Component::change_side(geometry::planar::IntPoint* p_pole) {
    (java::fr_assign(this->on_front, !this->on_front));
    (java::fr_assign(this->location, this->location->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))));
}

int32_t Component::compareTo(java::lang::Object* p_other) {
    if ((java::narrow<board::Component*>(p_other) != nullptr)) {
        return java::fr_num(this->name.compare(java::narrow<board::Component*>(p_other)->name, Qt::CaseInsensitive));
    }
    return java::fr_num(1);
}

board::Component* Component::clone() {
    board::Component* result = java::narrow<board::Component*>(new board::Component(this->name, this->location, this->rotation_in_degree, this->on_front, this->lib_package_front, this->lib_package_back, this->no, this->position_fixed));
    (java::fr_assign(result->logical_part, this->logical_part));
    return java::narrow<board::Component*>(result);
}

QString Component::toString() {
    return this->name;
}

library::LogicalPart* Component::get_logical_part() {
    return java::narrow<library::LogicalPart*>(this->logical_part);
}

void Component::set_logical_part(library::LogicalPart* p_logical_part) {
    (java::fr_assign(this->logical_part, p_logical_part));
}

void Component::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74", 9)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    if ((!java::fr_eq(this->location, nullptr))) {
        p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)));
        p_window->append(this->location->to_float());
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x72\x6f\x74\x61\x74\x69\x6f\x6e", 8))) + QString::fromUtf8("\x20", 1)));
        p_window->append_without_transforming(java::fr_num(this->rotation_in_degree));
        if (this->on_front) {
            p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x66\x72\x6f\x6e\x74", 5))));
        } else {
            p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x62\x61\x63\x6b", 4))));
        }
    } else {
        p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6e\x6f\x74\x5f\x79\x65\x74\x5f\x70\x6c\x61\x63\x65\x64", 14))));
    }
    p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x70\x61\x63\x6b\x61\x67\x65", 7))));
    library::Package* lib_package = java::narrow<library::Package*>(this->get_package());
    p_window->append(lib_package->name, resources.getString(QString::fromUtf8("\x70\x61\x63\x6b\x61\x67\x65\x5f\x69\x6e\x66\x6f", 12)), java::narrow<board::ObjectInfoPanel_Printable*>(lib_package));
    if ((!java::fr_eq(this->logical_part, nullptr))) {
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74", 12))) + QString::fromUtf8("\x20", 1)));
        p_window->append(this->logical_part->name, resources.getString(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x69\x6e\x66\x6f", 17)), java::narrow<board::ObjectInfoPanel_Printable*>(this->logical_part));
    }
    p_window->newline();
}

library::Package* Component::get_package() {
    library::Package* result = nullptr;
    if (this->on_front) {
        (java::fr_assign(result, this->lib_package_front));
    } else {
        (java::fr_assign(result, this->lib_package_back));
    }
    return java::narrow<library::Package*>(result);
}
}
