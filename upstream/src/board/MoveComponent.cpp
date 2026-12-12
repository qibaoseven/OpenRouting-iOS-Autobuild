#include "board/MoveComponent.h"
#include "board/fr_package.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"
#include "datastructures/TimeLimit.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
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
int32_t MoveComponent::PULL_TIGHT_TIME_LIMIT = 1000;

int32_t MoveComponent::CHECK_TIME_LIMIT = 3000;

MoveComponent::MoveComponent(board::Item* p_item, geometry::planar::Vector* p_translate_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth) {
    this->all_items_movable = true;
    this->component = nullptr;
    (java::fr_assign(this->translate_vector, p_translate_vector));
    (java::fr_assign(this->max_recursion_depth, p_max_recursion_depth));
    (java::fr_assign(this->max_via_recursion_depth, p_max_via_recursion_depth));
    if ((java::narrow<board::RoutingBoard*>(p_item->board) != nullptr)) {
        (java::fr_assign(this->board, java::narrow<board::RoutingBoard*>(p_item->board)));
    } else {
        (java::fr_assign(this->board, nullptr));
        (java::fr_assign(this->all_items_movable, false));
    }
    java::util::Collection<board::Item*>* item_group_list = nullptr;
    int32_t component_no = java::fr_num(p_item->get_component_no());
    if ((java::fr_cmp(component_no, 0) > 0)) {
        (java::fr_assign(item_group_list, board->get_component_items(java::fr_num(component_no))));
        (java::fr_assign(this->component, this->board->components->get(component_no)));
    } else {
        (java::fr_assign(item_group_list, new java::util::LinkedList<board::Item*>()));
        item_group_list->add(p_item);
    }
    java::util::Collection<geometry::planar::FloatPoint*>* item_centers = java::narrow<java::util::Collection<geometry::planar::FloatPoint*>*>(new java::util::LinkedList<geometry::planar::FloatPoint*>());
    for (auto* fr_fe_curr_item : java::iterate(item_group_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        bool curr_item_movable = java::fr_num((!curr_item->is_user_fixed() && (((java::narrow<board::DrillItem*>(curr_item) != nullptr) || (java::narrow<board::ObstacleArea*>(curr_item) != nullptr)) || (java::narrow<board::ComponentOutline*>(curr_item) != nullptr))));
        if (!curr_item_movable) {
            (java::fr_assign(this->all_items_movable, false));
            return;
        }
        if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
            item_centers->add(java::narrow<board::DrillItem*>(curr_item)->get_center()->to_float());
        }
    }
    }
    double gravity_x = java::fr_num(0);
    double gravity_y = java::fr_num(0);
    for (auto* fr_fe_curr_center : java::iterate(item_centers)) {
        geometry::planar::FloatPoint* curr_center = java::narrow<geometry::planar::FloatPoint*>(fr_fe_curr_center);
{
        (gravity_x += curr_center->x);
        (gravity_y += curr_center->y);
    }
    }
    (gravity_x /= item_centers->size());
    (gravity_y /= item_centers->size());
    geometry::planar::Point* gravity_point = java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::round(gravity_x)), static_cast<int32_t>(java::lang::Math::round(gravity_y))));
    (java::fr_assign(this->item_group_arr, java::Array<board::MoveComponent_SortedItem*>(item_group_list->size())));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_group_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, item_group_arr.length) < 0); ++i) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
        geometry::planar::Point* item_center = nullptr;
        if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
            (java::fr_assign(item_center, java::narrow<board::DrillItem*>(curr_item)->get_center()));
        } else {
            (java::fr_assign(item_center, curr_item->bounding_box()->centre_of_gravity()->round()));
        }
        geometry::planar::Vector* compare_vector = java::narrow<geometry::planar::Vector*>(gravity_point->difference_by(item_center));
        double curr_projection = java::fr_num(compare_vector->scalar_product(this->translate_vector));
        (java::fr_assign(this->item_group_arr[i], new board::MoveComponent_SortedItem(curr_item, curr_projection)));
    }
    java::util::Arrays::sort(this->item_group_arr);
}

MoveComponent::MoveComponent() {
    this->all_items_movable = true;
    this->component = nullptr;
}

bool MoveComponent::check() {
    if (!this->all_items_movable) {
        return java::fr_num(false);
    }
    datastructures::TimeLimit* time_limit = java::narrow<datastructures::TimeLimit*>(new datastructures::TimeLimit(this->CHECK_TIME_LIMIT));
    java::util::Collection<board::Item*>* ignore_items = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, item_group_arr.length) < 0); ++i) {
        bool move_ok;
        if ((java::narrow<board::DrillItem*>(this->item_group_arr[i]->item) != nullptr)) {
            board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(this->item_group_arr[i]->item));
            if ((java::fr_cmp(this->translate_vector->length_approx(), curr_drill_item->min_width()) >= 0)) {
                (java::fr_assign(move_ok, false));
            } else {
                (java::fr_assign(move_ok, board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(curr_drill_item), java::narrow<geometry::planar::Vector*>(this->translate_vector), java::fr_num(this->max_recursion_depth), java::fr_num(this->max_via_recursion_depth), ignore_items, java::narrow<board::RoutingBoard*>(this->board), java::narrow<datastructures::TimeLimit*>(time_limit))));
            }
        } else {
            (java::fr_assign(move_ok, board->check_move_item(java::narrow<board::Item*>(this->item_group_arr[i]->item), java::narrow<geometry::planar::Vector*>(this->translate_vector), ignore_items)));
        }
        if (!move_ok) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool MoveComponent::insert(int32_t p_tidy_width, int32_t p_pull_tight_accuracy) {
    if (!this->all_items_movable) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->component, nullptr))) {
        this->board->components->move(java::fr_num(this->component->no), java::narrow<geometry::planar::Vector*>(this->translate_vector));
        this->board->communication->observers->notify_moved(java::narrow<board::Component*>(this->component));
    }
    for (int32_t i = 0; (java::fr_cmp(i, item_group_arr.length) < 0); ++i) {
        if ((java::narrow<board::DrillItem*>(this->item_group_arr[i]->item) != nullptr)) {
            board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(this->item_group_arr[i]->item));
            bool move_ok = java::fr_num(board->move_drill_item(java::narrow<board::DrillItem*>(curr_drill_item), java::narrow<geometry::planar::Vector*>(this->translate_vector), java::fr_num(this->max_recursion_depth), java::fr_num(this->max_via_recursion_depth), java::fr_num(p_tidy_width), java::fr_num(p_pull_tight_accuracy), java::fr_num(this->PULL_TIGHT_TIME_LIMIT)));
            if (!move_ok) {
                if ((!java::fr_eq(this->component, nullptr))) {
                    this->component->translate_by(java::narrow<geometry::planar::Vector*>(translate_vector->negate()));
                }
                return java::fr_num(false);
            }
        } else {
            this->item_group_arr[i]->item->move_by(java::narrow<geometry::planar::Vector*>(this->translate_vector));
        }
    }
    return java::fr_num(true);
}

MoveComponent_SortedItem::MoveComponent_SortedItem(board::Item* p_item, double p_projection) {
    (java::fr_assign(this->item, p_item));
    (java::fr_assign(this->projection, p_projection));
}

int32_t MoveComponent_SortedItem::compareTo(board::MoveComponent_SortedItem* p_other) {
    return java::fr_num(datastructures::Signum::as_int(java::fr_num((this->projection - p_other->projection))));
}
}
