#include "board/Components.h"
#include "board/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "library/Package.h"
#include "datastructures/UndoableObjects.h"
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

#include <memory>

namespace board {
Components::Components() {
    this->undo_list = new datastructures::UndoableObjects();
    this->component_arr = new java::util::Vector<board::Component*>();
    this->flip_style_rotate_first = false;
}

board::Component* Components::add(QString p_name, geometry::planar::Point* p_location, double p_rotation_in_degree, bool p_on_front, library::Package* p_package_front, library::Package* p_package_back, bool p_position_fixed) {
    board::Component* new_component = java::narrow<board::Component*>(new board::Component(p_name, p_location, p_rotation_in_degree, p_on_front, p_package_front, p_package_back, (component_arr->size() + 1), p_position_fixed));
    component_arr->add(new_component);
    undo_list->insert(java::narrow<datastructures::UndoableObjects_Storable*>(new_component));
    return java::narrow<board::Component*>(new_component);
}

board::Component* Components::add(geometry::planar::Point* p_location, double p_rotation, bool p_on_front, library::Package* p_package) {
    QString component_name = (QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x23", 10) + java::lang::Integer::valueOf((component_arr->size() + 1))->toString());
    return java::narrow<board::Component*>(this->add(component_name, java::narrow<geometry::planar::Point*>(p_location), java::fr_num(p_rotation), java::fr_num(p_on_front), java::narrow<library::Package*>(p_package), java::narrow<library::Package*>(p_package), java::fr_num(false)));
}

board::Component* Components::get(QString p_name) {
    java::util::Iterator<board::Component*>* it = java::narrow<java::util::Iterator<board::Component*>*>(component_arr->iterator());
    while (it->hasNext()) {
            board::Component* curr = java::narrow<board::Component*>(java::narrow<board::Component*>(it->next()));
            if (((curr->name) == (p_name))) {
                return java::narrow<board::Component*>(curr);
            }
        }
    return nullptr;
}

board::Component* Components::get(int32_t p_component_no) {
    board::Component* result = java::narrow<board::Component*>(component_arr->elementAt((p_component_no - 1)));
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(result->no, p_component_no)))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x2e\x67\x65\x74\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x75\x6d\x62\x65\x72", 45));
    }
    return java::narrow<board::Component*>(result);
}

int32_t Components::count() {
    return java::fr_num(component_arr->size());
}

void Components::generate_snapshot() {
    this->undo_list->generate_snapshot();
}

bool Components::undo(board::BoardObservers* p_observers) {
    if (!this->undo_list->undo(nullptr, nullptr)) {
        return java::fr_num(false);
    }
    this->restore_component_arr_from_undo_list(java::narrow<board::BoardObservers*>(p_observers));
    return java::fr_num(true);
}

bool Components::redo(board::BoardObservers* p_observers) {
    if (!this->undo_list->redo(nullptr, nullptr)) {
        return java::fr_num(false);
    }
    this->restore_component_arr_from_undo_list(java::narrow<board::BoardObservers*>(p_observers));
    return java::fr_num(true);
}

void Components::restore_component_arr_from_undo_list(board::BoardObservers* p_observers) {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->undo_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Component* curr_component = java::narrow<board::Component*>(java::narrow<board::Component*>(this->undo_list->read_object(it)));
        if (java::fr_eq(curr_component, nullptr)) {
            break;
        }
        this->component_arr->setElementAt(curr_component, (curr_component->no - 1));
        p_observers->notify_moved(java::narrow<board::Component*>(curr_component));
    }
}

void Components::move(int32_t p_component_no, geometry::planar::Vector* p_vector) {
    board::Component* curr_component = java::narrow<board::Component*>(this->get(p_component_no));
    this->undo_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(curr_component));
    curr_component->translate_by(java::narrow<geometry::planar::Vector*>(p_vector));
}

void Components::turn_90_degree(int32_t p_component_no, int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    board::Component* curr_component = java::narrow<board::Component*>(this->get(p_component_no));
    this->undo_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(curr_component));
    curr_component->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole));
}

void Components::rotate(int32_t p_component_no, double p_rotation_in_degree, geometry::planar::IntPoint* p_pole) {
    board::Component* curr_component = java::narrow<board::Component*>(this->get(p_component_no));
    this->undo_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(curr_component));
    curr_component->rotate(java::fr_num(p_rotation_in_degree), java::narrow<geometry::planar::IntPoint*>(p_pole), java::fr_num(this->flip_style_rotate_first));
}

void Components::change_side(int32_t p_component_no, geometry::planar::IntPoint* p_pole) {
    board::Component* curr_component = java::narrow<board::Component*>(this->get(p_component_no));
    this->undo_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(curr_component));
    curr_component->change_side(java::narrow<geometry::planar::IntPoint*>(p_pole));
}

void Components::set_flip_style_rotate_first(bool p_value) {
    (java::fr_assign(this->flip_style_rotate_first, p_value));
}

bool Components::get_flip_style_rotate_first() {
    return java::fr_num(this->flip_style_rotate_first);
}
}
