#include "gui/WindowClearanceViolations.h"
#include "gui/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/ClearanceViolation.h"
#include "interactive/ClearanceViolations.h"
#include "board/ClearanceViolation.h"
#include "board/ViaObstacleArea.h"
#include "board/ConductionArea.h"
#include "board/Component.h"
#include "board/ObstacleArea.h"
#include "board/Pin.h"
#include "board/Layer.h"
#include "board/Trace.h"
#include "board/LayerStructure.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ObjectInfoPanel.h"
#include "board/BoardOutline.h"
#include "board/ComponentObstacleArea.h"
#include "geometry/planar/FloatPoint.h"
#include "interactive/BoardHandling.h"
#include "interactive/ClearanceViolations.h"
#include "geometry/planar/ConvexShape.h"

namespace gui {
WindowClearanceViolations::WindowClearanceViolations(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x43\x6c\x65\x61\x72\x61\x6e\x63\x65\x56\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 39), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    this->list_empty_message->setText(resources.getString(QString::fromUtf8("\x6c\x69\x73\x74\x5f\x65\x6d\x70\x74\x79\x5f\x6d\x65\x73\x73\x61\x67\x65", 18)));
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x43\x6c\x65\x61\x72\x61\x6e\x63\x65\x56\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 36));
}

void WindowClearanceViolations::fill_list() {
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
    interactive::ClearanceViolations* clearance_violations = java::narrow<interactive::ClearanceViolations*>(new interactive::ClearanceViolations(board_handling->get_routing_board()->get_items()));
    java::util::TreeSet<gui::WindowClearanceViolations_ViolationInfo*>* sorted_set = java::narrow<java::util::TreeSet<gui::WindowClearanceViolations_ViolationInfo*>*>(new java::util::TreeSet<gui::WindowClearanceViolations_ViolationInfo*>());
    for (auto* fr_fe_curr_violation : java::iterate(clearance_violations->list)) {
        board::ClearanceViolation* curr_violation = java::narrow<board::ClearanceViolation*>(fr_fe_curr_violation);
{
        sorted_set->add(new gui::WindowClearanceViolations_ViolationInfo(this, curr_violation));
    }
    }
    for (auto* fr_fe_curr_violation : java::iterate(sorted_set)) {
        gui::WindowClearanceViolations_ViolationInfo* curr_violation = java::narrow<gui::WindowClearanceViolations_ViolationInfo*>(fr_fe_curr_violation);
{
        this->add_to_list(curr_violation);
    }
    }
    this->list->setVisibleRowCount(java::lang::Math::min(sorted_set->size(), DEFAULT_TABLE_SIZE));
}

void WindowClearanceViolations::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_violations = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_violations->size(), 0) <= 0)) {
        return;
    }
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_violations->size()) < 0); ++i) {
        board::ClearanceViolation* curr_violation = java::narrow<board::ClearanceViolation*>(java::narrow<gui::WindowClearanceViolations_ViolationInfo*>(selected_violations->get(i))->violation);
        selected_items->add(curr_violation->first_item);
        selected_items->add(curr_violation->second_item);
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
    board_handling->select_items(selected_items);
    board_handling->toggle_selected_item_violations();
    board_handling->zoom_selection();
}

QString WindowClearanceViolations::item_info(board::Item* p_item) {
    QString result;
    if ((java::narrow<board::Pin*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x70\x69\x6e", 3))));
    } else     if ((java::narrow<board::Via*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x76\x69\x61", 3))));
    } else     if ((java::narrow<board::Trace*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65", 5))));
    } else     if ((java::narrow<board::ConductionArea*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61", 15))));
    } else     if ((java::narrow<board::ObstacleArea*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7))));
    } else     if ((java::narrow<board::ViaObstacleArea*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11))));
    } else     if ((java::narrow<board::ComponentObstacleArea*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6b\x65\x65\x70\x6f\x75\x74", 17))));
    } else     if ((java::narrow<board::BoardOutline*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x62\x6f\x61\x72\x64\x5f\x6f\x75\x74\x6c\x69\x6e\x65", 13))));
    } else {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x75\x6e\x6b\x6e\x6f\x77\x6e", 7))));
    }
    return result;
}

WindowClearanceViolations_ViolationInfo::WindowClearanceViolations_ViolationInfo(gui::WindowClearanceViolations* p_this$0, board::ClearanceViolation* p_violation) : this$0(p_this$0) {
    (java::fr_assign(this->violation, p_violation));
    geometry::planar::FloatPoint* board_location = java::narrow<geometry::planar::FloatPoint*>(p_violation->shape->centre_of_gravity());
    (java::fr_assign(this->location, this$0->board_frame->board_panel->board_handling->coordinate_transform->board_to_user(board_location)));
}

QString WindowClearanceViolations_ViolationInfo::toString() {
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->layer_structure);
    QString result = ((((((((((this$0->item_info(violation->first_item) + QString::fromUtf8("\x20\x2d\x20", 3)) + this$0->item_info(violation->second_item)) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)) + location->to_string(java::fr_deref(this$0->board_frame->get_locale()))) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)) + layer_structure->arr[violation->layer]->name);
    return result;
}

void WindowClearanceViolations_ViolationInfo::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    this->violation->print_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
}

int32_t WindowClearanceViolations_ViolationInfo::compareTo(gui::WindowClearanceViolations_ViolationInfo* p_other) {
    if ((java::fr_cmp(this->location->x, p_other->location->x) > 0)) {
        return java::fr_num(1);
    }
    if ((java::fr_cmp(this->location->x, p_other->location->x) < 0)) {
        return java::fr_num(-1);
    }
    if ((java::fr_cmp(this->location->y, p_other->location->y) > 0)) {
        return java::fr_num(1);
    }
    if ((java::fr_cmp(this->location->y, p_other->location->y) < 0)) {
        return java::fr_num(-1);
    }
    return java::fr_num((this->violation->layer - p_other->violation->layer));
}
}
