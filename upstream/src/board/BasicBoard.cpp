#include "board/BasicBoard.h"
#include "board/fr_package.h"
#include "board/PolylineTrace.h"
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/RegularTileShape.h"
#include "board/ItemSearchTreesInfo.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"

#include <unordered_set>
#include "geometry/planar/Area.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/TileShape.h"
#include "datastructures/ShapeTree.h"
#include "library/BoardLibrary.h"
#include "library/Padstack.h"
#include "rules/BoardRules.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "datastructures/UndoableObjects.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "rules/BoardRules.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "datastructures/ShapeTree.h"
#include "library/BoardLibrary.h"
#include "library/Padstack.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/PolylineShape.h"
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
BasicBoard::BasicBoard(geometry::planar::IntBox* p_bounding_box, board::LayerStructure* p_layer_structure, java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_outline_cl_class_no, rules::BoardRules* p_rules, board::Communication* p_communication, board::TestLevel* p_test_level) {
    this->update_box = geometry::planar::IntBox::EMPTY;
    this->max_trace_half_width = 1000;
    this->min_trace_half_width = 10000;
    (java::fr_assign(this->layer_structure, p_layer_structure));
    (java::fr_assign(this->rules, p_rules));
    (java::fr_assign(this->library, new library::BoardLibrary()));
    (java::fr_assign(this->item_list, new datastructures::UndoableObjects()));
    (java::fr_assign(this->components, new board::Components()));
    (java::fr_assign(this->communication, p_communication));
    (java::fr_assign(this->bounding_box, p_bounding_box));
    (java::fr_assign(this->test_level, p_test_level));
    (java::fr_assign(this->search_tree_manager, new board::SearchTreeManager(this)));
    p_rules->nets->set_board(java::narrow<board::BasicBoard*>(this));
    this->insert_outline(p_outline_shapes, java::fr_num(p_outline_cl_class_no));
}

BasicBoard::BasicBoard() {
    this->update_box = geometry::planar::IntBox::EMPTY;
    this->max_trace_half_width = 1000;
    this->min_trace_half_width = 10000;
}

board::PolylineTrace* BasicBoard::insert_trace_without_cleaning(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    if ((java::fr_cmp(p_polyline->corner_count(), 2) < 0)) {
        return nullptr;
    }
    board::PolylineTrace* new_trace = java::narrow<board::PolylineTrace*>(new board::PolylineTrace(p_polyline, p_layer, p_half_width, p_net_no_arr, p_clearance_class, 0, 0, p_fixed_state, this));
    if (new_trace->first_corner()->equals(new_trace->last_corner())) {
        if ((java::fr_cmp(p_fixed_state->ordinal(), board::FixedState::USER_FIXED->ordinal()) < 0)) {
            return nullptr;
        }
    }
    this->insert_item(java::narrow<board::Item*>(new_trace));
    if (new_trace->nets_normal()) {
        (java::fr_assign(this->max_trace_half_width, java::lang::Math::max(this->max_trace_half_width, p_half_width)));
        (java::fr_assign(this->min_trace_half_width, java::lang::Math::min(this->min_trace_half_width, p_half_width)));
    }
    return java::narrow<board::PolylineTrace*>(new_trace);
}

void BasicBoard::insert_trace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    board::PolylineTrace* new_trace = java::narrow<board::PolylineTrace*>(this->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(p_polyline), java::fr_num(p_layer), java::fr_num(p_half_width), p_net_no_arr, java::fr_num(p_clearance_class), java::narrow<board::FixedState*>(p_fixed_state)));
    if (java::fr_eq(new_trace, nullptr)) {
        return;
    }
    geometry::planar::IntOctagon* clip_shape = nullptr;
    if ((java::narrow<board::RoutingBoard*>(this) != nullptr)) {
        board::ChangedArea* changed_area = java::narrow<board::ChangedArea*>(java::narrow<board::RoutingBoard*>(this)->changed_area);
        if ((!java::fr_eq(changed_area, nullptr))) {
            (java::fr_assign(clip_shape, changed_area->get_area(java::fr_num(p_layer))));
        }
    }
    new_trace->normalize(java::narrow<geometry::planar::IntOctagon*>(clip_shape));
}

void BasicBoard::insert_trace(java::Array<geometry::planar::Point*> p_points, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    for (int32_t i = 0; (java::fr_cmp(i, p_points.length) < 0); ++i) {
        if (java::fr_eq(p_points[i], nullptr)
                || !static_cast<geometry::planar::TileShape*>(this->bounding_box)->contains(p_points[i])) {
            java::lang::System::out.println(QString::fromUtf8("\x4c\x61\x79\x65\x72\x65\x64\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x74\x72\x61\x63\x65\x3a\x20\x69\x6e\x70\x75\x74\x20\x70\x6f\x69\x6e\x74\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 51));
        }
    }
    geometry::planar::Polyline* poly = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(p_points));
    this->insert_trace(poly, java::fr_num(p_layer), java::fr_num(p_half_width), p_net_no_arr, java::fr_num(p_clearance_class), java::narrow<board::FixedState*>(p_fixed_state));
}

board::Via* BasicBoard::insert_via(library::Padstack* p_padstack, geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state, bool p_attach_allowed) {
    board::Via* new_via = java::narrow<board::Via*>(new board::Via(p_padstack, p_center, p_net_no_arr, p_clearance_class, 0, 0, p_fixed_state, p_attach_allowed, this));
    this->insert_item(java::narrow<board::Item*>(new_via));
    int32_t from_layer = java::fr_num(p_padstack->from_layer());
    int32_t to_layer = java::fr_num(p_padstack->to_layer());
    for (int32_t i = from_layer; (java::fr_cmp(i, to_layer) < 0); ++i) {
        for (auto fr_fe_curr_net_no : java::iterate(p_net_no_arr)) {
            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
            this->split_traces(java::narrow<geometry::planar::Point*>(p_center), java::fr_num(i), java::fr_num(curr_net_no));
        }
        }
    }
    return java::narrow<board::Via*>(new_via);
}

board::Pin* BasicBoard::insert_pin(int32_t p_component_no, int32_t p_pin_no, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    board::Pin* new_pin = java::narrow<board::Pin*>(new board::Pin(p_component_no, p_pin_no, p_net_no_arr, p_clearance_class, 0, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(new_pin));
    return java::narrow<board::Pin*>(new_pin);
}

board::ObstacleArea* BasicBoard::insert_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 42));
        return nullptr;
    }
    board::ObstacleArea* obs = java::narrow<board::ObstacleArea*>(new board::ObstacleArea(p_area, p_layer, geometry::planar::Vector::ZERO, 0, false, p_clearance_class, 0, 0, nullptr, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ObstacleArea*>(obs);
}

board::ObstacleArea* BasicBoard::insert_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 42));
        return nullptr;
    }
    board::ObstacleArea* obs = java::narrow<board::ObstacleArea*>(new board::ObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, p_clearance_class, 0, p_component_no, p_name, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ObstacleArea*>(obs);
}

board::ViaObstacleArea* BasicBoard::insert_via_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x76\x69\x61\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 46));
        return nullptr;
    }
    board::ViaObstacleArea* obs = java::narrow<board::ViaObstacleArea*>(new board::ViaObstacleArea(p_area, p_layer, geometry::planar::Vector::ZERO, 0, false, p_clearance_class, 0, 0, nullptr, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ViaObstacleArea*>(obs);
}

board::ViaObstacleArea* BasicBoard::insert_via_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x76\x69\x61\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 46));
        return nullptr;
    }
    board::ViaObstacleArea* obs = java::narrow<board::ViaObstacleArea*>(new board::ViaObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, p_clearance_class, 0, p_component_no, p_name, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ViaObstacleArea*>(obs);
}

board::ComponentObstacleArea* BasicBoard::insert_component_obstacle(geometry::planar::Area* p_area, int32_t p_layer, int32_t p_clearance_class, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 52));
        return nullptr;
    }
    board::ComponentObstacleArea* obs = java::narrow<board::ComponentObstacleArea*>(new board::ComponentObstacleArea(p_area, p_layer, geometry::planar::Vector::ZERO, 0, false, p_clearance_class, 0, 0, nullptr, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ComponentObstacleArea*>(obs);
}

board::ComponentObstacleArea* BasicBoard::insert_component_obstacle(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_class, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 52));
        return nullptr;
    }
    board::ComponentObstacleArea* obs = java::narrow<board::ComponentObstacleArea*>(new board::ComponentObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, p_clearance_class, 0, p_component_no, p_name, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(obs));
    return java::narrow<board::ComponentObstacleArea*>(obs);
}

board::ComponentOutline* BasicBoard::insert_component_outline(geometry::planar::Area* p_area, bool p_is_front, geometry::planar::Vector* p_translation, double p_rotation_in_degree, int32_t p_component_no, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6f\x75\x74\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 51));
        return nullptr;
    }
    if (!p_area->is_bounded()) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6f\x75\x74\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x6f\x74\x20\x62\x6f\x75\x6e\x64\x65\x64", 58));
        return nullptr;
    }
    board::ComponentOutline* outline = java::narrow<board::ComponentOutline*>(new board::ComponentOutline(p_area, p_is_front, p_translation, p_rotation_in_degree, p_component_no, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(outline));
    return java::narrow<board::ComponentOutline*>(outline);
}

board::ConductionArea* BasicBoard::insert_conduction_area(geometry::planar::Area* p_area, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, bool p_is_obstacle, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x61\x73\x69\x63\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61\x3a\x20\x70\x5f\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 49));
        return nullptr;
    }
    board::ConductionArea* c = java::narrow<board::ConductionArea*>(new board::ConductionArea(p_area, p_layer, geometry::planar::Vector::ZERO, 0, false, p_net_no_arr, p_clearance_class, 0, 0, nullptr, p_is_obstacle, p_fixed_state, this));
    this->insert_item(java::narrow<board::Item*>(c));
    return java::narrow<board::ConductionArea*>(c);
}

board::BoardOutline* BasicBoard::insert_outline(java::Array<geometry::planar::PolylineShape*> p_outline_shapes, int32_t p_clearance_class_no) {
    board::BoardOutline* result = java::narrow<board::BoardOutline*>(new board::BoardOutline(p_outline_shapes, p_clearance_class_no, 0, this));
    this->insert_item(java::narrow<board::Item*>(result));
    return java::narrow<board::BoardOutline*>(result);
}

board::BoardOutline* BasicBoard::get_outline() {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::BoardOutline*>(curr_item) != nullptr)) {
            return java::narrow<board::BoardOutline*>(java::narrow<board::BoardOutline*>(curr_item));
        }
    }
    return nullptr;
}

void BasicBoard::remove_item(board::Item* p_item) {
    if (java::fr_eq(p_item, nullptr)) {
        return;
    }
    this->additional_update_after_change(java::narrow<board::Item*>(p_item));
    search_tree_manager->remove(java::narrow<board::Item*>(p_item));
    item_list->delete_(p_item);
    this->communication->observers->notify_deleted(p_item);
}

board::Item* BasicBoard::get_item(int32_t p_id_no) {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (java::fr_eq(curr_item->get_id_no(), p_id_no)) {
            return java::narrow<board::Item*>(curr_item);
        }
    }
    return nullptr;
}

java::util::Collection<board::Item*>* BasicBoard::get_items() {
    java::util::Collection<board::Item*>* result = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        result->add(curr_item);
    }
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

java::util::Collection<board::Item*>* BasicBoard::get_connectable_items(int32_t p_net_no) {
    java::util::Collection<board::Item*>* result = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (((java::narrow<board::Connectable*>(curr_item) != nullptr) && curr_item->contains_net(java::fr_num(p_net_no)))) {
            result->add(curr_item);
        }
    }
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

int32_t BasicBoard::connectable_item_count(int32_t p_net_no) {
    int32_t result = java::fr_num(0);
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (((java::narrow<board::Connectable*>(curr_item) != nullptr) && curr_item->contains_net(java::fr_num(p_net_no)))) {
            ++result;
        }
    }
    return java::fr_num(result);
}

java::util::Collection<board::Item*>* BasicBoard::get_component_items(int32_t p_component_no) {
    java::util::Collection<board::Item*>* result = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (java::fr_eq(curr_item->get_component_no(), p_component_no)) {
            result->add(curr_item);
        }
    }
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

java::util::Collection<board::Pin*>* BasicBoard::get_component_pins(int32_t p_component_no) {
    java::util::Collection<board::Pin*>* result = java::narrow<java::util::Collection<board::Pin*>*>(new java::util::LinkedList<board::Pin*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::fr_eq(curr_item->get_component_no(), p_component_no) && (java::narrow<board::Pin*>(curr_item) != nullptr))) {
            result->add(java::narrow<board::Pin*>(curr_item));
        }
    }
    return java::narrow<java::util::Collection<board::Pin*>*>(result);
}

board::Pin* BasicBoard::get_pin(int32_t p_component_no, int32_t p_pin_no) {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::fr_eq(curr_item->get_component_no(), p_component_no) && (java::narrow<board::Pin*>(curr_item) != nullptr))) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(curr_item));
            if (java::fr_eq(curr_pin->pin_no, p_pin_no)) {
                return java::narrow<board::Pin*>(curr_pin);
            }
        }
    }
    return nullptr;
}

bool BasicBoard::remove_items(java::util::Collection<board::Item*>* p_item_list, bool p_with_delete_fixed) {
    bool result = java::fr_num(true);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((!p_with_delete_fixed && curr_item->is_delete_fixed()) || curr_item->is_user_fixed())) {
                (java::fr_assign(result, false));
            } else {
                this->remove_item(java::narrow<board::Item*>(curr_item));
            }
        }
    return java::fr_num(result);
}

java::util::Collection<board::ConductionArea*>* BasicBoard::get_conduction_areas() {
    java::util::Collection<board::ConductionArea*>* result = java::narrow<java::util::Collection<board::ConductionArea*>*>(new java::util::LinkedList<board::ConductionArea*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
            result->add(java::narrow<board::ConductionArea*>(curr_item));
        }
    }
    return java::narrow<java::util::Collection<board::ConductionArea*>*>(result);
}

java::util::Collection<board::Pin*>* BasicBoard::get_pins() {
    java::util::Collection<board::Pin*>* result = java::narrow<java::util::Collection<board::Pin*>*>(new java::util::LinkedList<board::Pin*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            result->add(java::narrow<board::Pin*>(curr_item));
        }
    }
    return java::narrow<java::util::Collection<board::Pin*>*>(result);
}

java::util::Collection<board::Pin*>* BasicBoard::get_smd_pins() {
    java::util::Collection<board::Pin*>* result = java::narrow<java::util::Collection<board::Pin*>*>(new java::util::LinkedList<board::Pin*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(curr_item));
            if (java::fr_eq(curr_pin->first_layer(), curr_pin->last_layer())) {
                result->add(curr_pin);
            }
        }
    }
    return java::narrow<java::util::Collection<board::Pin*>*>(result);
}

java::util::Collection<board::Via*>* BasicBoard::get_vias() {
    java::util::Collection<board::Via*>* result = java::narrow<java::util::Collection<board::Via*>*>(new java::util::LinkedList<board::Via*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            result->add(java::narrow<board::Via*>(curr_item));
        }
    }
    return java::narrow<java::util::Collection<board::Via*>*>(result);
}

java::util::Collection<board::Trace*>* BasicBoard::get_traces() {
    java::util::Collection<board::Trace*>* result = java::narrow<java::util::Collection<board::Trace*>*>(new java::util::LinkedList<board::Trace*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            result->add(java::narrow<board::Trace*>(curr_item));
        }
    }
    return java::narrow<java::util::Collection<board::Trace*>*>(result);
}

double BasicBoard::cumulative_trace_length() {
    double result = java::fr_num(0);
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        datastructures::UndoableObjects_Storable* curr_item = java::narrow<datastructures::UndoableObjects_Storable*>(item_list->read_object(it));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            (result += java::narrow<board::Trace*>(curr_item)->get_length());
        }
    }
    return java::fr_num(result);
}

bool BasicBoard::combine_traces(int32_t p_net_no) {
    bool result = java::fr_num(false);
    bool something_changed = java::fr_num(true);
    while (something_changed) {
            (java::fr_assign(something_changed, false));
            java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
            std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
            for (; ; ) {
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
                if (java::fr_eq(curr_item, nullptr)) {
                    break;
                }
                if (((((java::fr_cmp(p_net_no, 0) < 0) || curr_item->contains_net(java::fr_num(p_net_no))) && (java::narrow<board::Trace*>(curr_item) != nullptr)) && curr_item->is_on_the_board())) {
                    if (java::narrow<board::Trace*>(curr_item)->combine()) {
                        (java::fr_assign(something_changed, true));
                        (java::fr_assign(result, true));
                        break;
                    }
                }
            }
        }
    return java::fr_num(result);
}

bool BasicBoard::normalize_traces(int32_t p_net_no) {
    bool result = java::fr_num(false);
    bool something_changed = java::fr_num(true);
    board::Item* curr_item = nullptr;
    while (something_changed) {
            (java::fr_assign(something_changed, false));
            java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
            std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
            for (; ; ) {
                try {
                (java::fr_assign(curr_item, java::narrow<board::Item*>(item_list->read_object(it))));
                } catch (java::util::ConcurrentModificationException* e) {
                (java::fr_assign(something_changed, true));
                break;
                }
                if (java::fr_eq(curr_item, nullptr)) {
                    break;
                }
                if (((curr_item->contains_net(java::fr_num(p_net_no)) && (java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) && curr_item->is_on_the_board())) {
                    board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item));
                    if (curr_trace->normalize(java::narrow<geometry::planar::IntOctagon*>(nullptr))) {
                        (java::fr_assign(something_changed, true));
                        (java::fr_assign(result, true));
                    } else                     if ((!curr_trace->is_user_fixed() && this->remove_if_cycle(java::narrow<board::Trace*>(curr_trace)))) {
                        (java::fr_assign(something_changed, true));
                        (java::fr_assign(result, true));
                    }
                }
            }
        }
    return java::fr_num(result);
}

bool BasicBoard::split_traces(geometry::planar::Point* p_location, int32_t p_layer, int32_t p_net_no) {
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->pick_items(java::narrow<geometry::planar::Point*>(p_location), java::fr_num(p_layer), java::narrow<board::ItemSelectionFilter*>(filter)));
    geometry::planar::IntOctagon* location_shape = java::narrow<geometry::planar::IntOctagon*>(geometry::planar::TileShape::get_instance(p_location)->bounding_octagon());
    bool trace_split = java::fr_num(false);
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
        if (curr_trace->contains_net(java::fr_num(p_net_no))) {
            java::util::Collection<board::PolylineTrace*>* split_pieces = java::narrow<java::util::Collection<board::PolylineTrace*>*>(curr_trace->split(location_shape));
            if ((!java::fr_eq(split_pieces->size(), 1))) {
                (java::fr_assign(trace_split, true));
            }
        }
    }
    }
    return java::fr_num(trace_split);
}

java::util::Collection<java::util::Collection<board::Item*>*>* BasicBoard::get_connected_sets(int32_t p_net_no) {
    java::util::Collection<java::util::Collection<board::Item*>*>* result = java::narrow<java::util::Collection<java::util::Collection<board::Item*>*>*>(new java::util::LinkedList<java::util::Collection<board::Item*>*>());
    if ((java::fr_cmp(p_net_no, 0) <= 0)) {
        return java::narrow<java::util::Collection<java::util::Collection<board::Item*>*>*>(result);
    }
    java::util::TreeSet<board::Item*>* items_to_handle = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (((java::narrow<board::Connectable*>(curr_item) != nullptr) && curr_item->contains_net(java::fr_num(p_net_no)))) {
            items_to_handle->add(curr_item);
        }
    }
    java::util::Iterator<board::Item*>* it2 = java::narrow<java::util::Iterator<board::Item*>*>(items_to_handle->iterator());
    while (it2->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it2->next()));
            java::util::Collection<board::Item*>* next_connected_set = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_connected_set(java::fr_num(p_net_no)));
            result->add(next_connected_set);
            items_to_handle->removeAll(next_connected_set);
            (java::fr_assign(it2, items_to_handle->iterator()));
        }
    return java::narrow<java::util::Collection<java::util::Collection<board::Item*>*>*>(result);
}

java::util::TreeSet<board::SearchTreeObject*>* BasicBoard::overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer) {
    return java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(this->search_tree_manager->get_default_tree()->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer)));
}

java::util::TreeSet<board::Item*>* BasicBoard::overlapping_items_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class) {
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    return java::narrow<java::util::TreeSet<board::Item*>*>(default_tree->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, java::fr_num(p_clearance_class)));
}

java::util::TreeSet<board::Item*>* BasicBoard::overlapping_items(geometry::planar::Area* p_area, int32_t p_layer) {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::Array<geometry::planar::TileShape*> tile_shapes = p_area->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, tile_shapes.length) < 0); ++i) {
        java::util::TreeSet<board::SearchTreeObject*>* curr_overlaps = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(this->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(tile_shapes[i]), java::fr_num(p_layer)));
        for (auto* fr_fe_curr_overlap : java::iterate(curr_overlaps)) {
            board::SearchTreeObject* curr_overlap = java::narrow<board::SearchTreeObject*>(fr_fe_curr_overlap);
{
            if ((java::narrow<board::Item*>(curr_overlap) != nullptr)) {
                result->add(java::narrow<board::Item*>(curr_overlap));
            }
        }
        }
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool BasicBoard::check_shape(geometry::planar::Area* p_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_class) {
    java::Array<geometry::planar::TileShape*> tiles = p_shape->split_to_convex();
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    for (int32_t i = 0; (java::fr_cmp(i, tiles.length) < 0); ++i) {
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(tiles[i]);
        if (!curr_shape->is_contained_in(this->bounding_box)) {
            return java::fr_num(false);
        }
        java::util::TreeSet<board::SearchTreeObject*>* obstacles = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(new java::util::TreeSet<board::SearchTreeObject*>());
        default_tree->overlapping_objects_with_clearance(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_class), obstacles);
        for (auto* fr_fe_curr_ob : java::iterate(obstacles)) {
            board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(fr_fe_curr_ob);
{
            bool is_obstacle = java::fr_num(true);
            for (int32_t j = 0; (java::fr_cmp(j, p_net_no_arr.length) < 0); ++j) {
                if (!curr_ob->is_obstacle(java::fr_num(p_net_no_arr[j]))) {
                    (java::fr_assign(is_obstacle, false));
                }
            }
            if (is_obstacle) {
                return java::fr_num(false);
            }
        }
        }
    }
    return java::fr_num(true);
}

bool BasicBoard::check_trace_shape(geometry::planar::TileShape* p_shape, int32_t p_layer, java::Array<int32_t> p_net_no_arr, int32_t p_cl_class, java::util::TreeSet<board::Pin*>* p_contact_pins) {
    if (!p_shape->is_contained_in(this->bounding_box)) {
        return java::fr_num(false);
    }
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->search_tree_manager->get_default_tree());
    java::util::Collection<datastructures::ShapeTree_TreeEntry*>* tree_entries = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(new java::util::LinkedList<datastructures::ShapeTree_TreeEntry*>());
    struct DropTreeEntries {
        java::util::Collection<datastructures::ShapeTree_TreeEntry*>* entries;
        ~DropTreeEntries() {
            for (auto* curr_entry : java::iterate(entries))
                delete curr_entry;
            delete entries;
        }
    } drop_tree_entries{tree_entries};
    java::Array<int32_t> ignore_net_nos = java::Array<int32_t>(0);
    if (default_tree->is_clearance_compensation_used()) {
        default_tree->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), ignore_net_nos, tree_entries);
    } else {
        default_tree->overlapping_tree_entries_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), ignore_net_nos, java::fr_num(p_cl_class), tree_entries);
    }
    for (auto* fr_fe_curr_tree_entry : java::iterate(tree_entries)) {
        datastructures::ShapeTree_TreeEntry* curr_tree_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(fr_fe_curr_tree_entry);
{
        if (!(java::narrow<board::Item*>(curr_tree_entry->object) != nullptr)) {
            continue;
        }
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_tree_entry->object));
        if ((!java::fr_eq(p_contact_pins, nullptr))) {
            if (p_contact_pins->contains(curr_item)) {
                continue;
            }
            if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
                return java::fr_num(false);
            }
        }
        bool is_obstacle = java::fr_num(true);
        for (int32_t i = 0; (java::fr_cmp(i, p_net_no_arr.length) < 0); ++i) {
            if (!curr_item->is_trace_obstacle(java::fr_num(p_net_no_arr[i]))) {
                (java::fr_assign(is_obstacle, false));
            }
        }
        if (((is_obstacle && (java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) && (!java::fr_eq(p_contact_pins, nullptr)))) {
            geometry::planar::TileShape* intersection = nullptr;
            for (auto* fr_fe_curr_contact_pin : java::iterate(p_contact_pins)) {
                board::Pin* curr_contact_pin = java::narrow<board::Pin*>(fr_fe_curr_contact_pin);
{
                if (((java::fr_cmp(curr_contact_pin->net_count(), 1) <= 0) || !curr_contact_pin->shares_net(java::narrow<board::Item*>(curr_item)))) {
                    continue;
                }
                if (java::fr_eq(intersection, nullptr)) {
                    geometry::planar::TileShape* obstacle_trace_shape = java::narrow<geometry::planar::TileShape*>(curr_item->get_tile_shape(java::fr_num(curr_tree_entry->shape_index_in_object)));
                    (java::fr_assign(intersection, p_shape->intersection(obstacle_trace_shape)));
                }
                geometry::planar::TileShape* pin_shape = java::narrow<geometry::planar::TileShape*>(curr_contact_pin->get_tile_shape_on_layer(java::fr_num(p_layer)));
                if (pin_shape->contains_approx(java::narrow<geometry::planar::TileShape*>(intersection))) {
                    (java::fr_assign(is_obstacle, false));
                    break;
                }
            }
            }
            if (intersection != nullptr && intersection != p_shape
                    && intersection != geometry::planar::IntOctagon::EMPTY
                    && intersection != geometry::planar::IntBox::EMPTY
                    && intersection != geometry::planar::Simplex::EMPTY)
                delete intersection;
        }
        if (is_obstacle) {
            return java::fr_num(false);
        }
    }
    }
    return java::fr_num(true);
}

bool BasicBoard::check_polyline_trace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_pen_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class) {
    board::Trace* tmp_trace = java::narrow<board::Trace*>(new board::PolylineTrace(p_polyline, p_layer, p_pen_half_width, p_net_no_arr, p_clearance_class, 0, 0, board::FixedState::UNFIXED, this));
    java::util::TreeSet<board::Pin*>* contact_pins = java::narrow<java::util::TreeSet<board::Pin*>*>(tmp_trace->touching_pins_at_end_corners());
    for (int32_t i = 0; (java::fr_cmp(i, tmp_trace->tile_shape_count()) < 0); ++i) {
        if (!this->check_trace_shape(java::narrow<geometry::planar::TileShape*>(tmp_trace->get_tile_shape(java::fr_num(i))), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_clearance_class), contact_pins)) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

int32_t BasicBoard::get_layer_count() {
    return java::fr_num(this->layer_structure->arr.length);
}

void BasicBoard::draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    if (java::fr_eq(p_graphics_context, nullptr)) {
        return;
    }
    for (int32_t curr_priority = boardgraphics::Drawable::MIN_DRAW_PRIORITY; (java::fr_cmp(curr_priority, boardgraphics::Drawable::MIDDLE_DRAW_PRIORITY) <= 0); ++curr_priority) {
        java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
        std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
        for (; ; ) {
            try {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
            if (java::fr_eq(curr_item, nullptr)) {
                break;
            }
            if (java::fr_eq(curr_item->get_draw_priority(), curr_priority)) {
                curr_item->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
            }
            } catch (java::util::ConcurrentModificationException* e) {
            return;
            }
        }
    }
}

java::util::TreeSet<board::Item*>* BasicBoard::pick_items(geometry::planar::Point* p_location, int32_t p_layer, board::ItemSelectionFilter* p_filter) {
    geometry::planar::TileShape* point_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(p_location));
    java::util::Collection<board::SearchTreeObject*>* overlaps = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(this->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(point_shape), java::fr_num(p_layer)));
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_object : java::iterate(overlaps)) {
        board::SearchTreeObject* curr_object = java::narrow<board::SearchTreeObject*>(fr_fe_curr_object);
{
        if ((java::narrow<board::Item*>(curr_object) != nullptr)) {
            result->add(java::narrow<board::Item*>(curr_object));
        }
    }
    }
    if ((!java::fr_eq(p_filter, nullptr))) {
        (java::fr_assign(result, p_filter->filter(result)));
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool BasicBoard::contains(geometry::planar::Point* p_point) {
    return java::fr_num(p_point->is_contained_in(java::narrow<geometry::planar::IntBox*>(this->bounding_box)));
}

int32_t BasicBoard::clearance_value(int32_t p_class_1, int32_t p_class_2, int32_t p_layer) {
    if ((java::fr_eq(this->rules, nullptr) || java::fr_eq(rules->clearance_matrix, nullptr))) {
        return java::fr_num(0);
    }
    return java::fr_num(this->rules->clearance_matrix->value(java::fr_num(p_class_1), java::fr_num(p_class_2), java::fr_num(p_layer)));
}

int32_t BasicBoard::get_max_trace_half_width() {
    return java::fr_num(this->max_trace_half_width);
}

int32_t BasicBoard::get_min_trace_half_width() {
    return java::fr_num(this->min_trace_half_width);
}

geometry::planar::IntBox* BasicBoard::get_bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(this->bounding_box);
}

geometry::planar::IntBox* BasicBoard::get_bounding_box(java::util::Collection<board::Item*>* p_item_list) {
    geometry::planar::IntBox* result = java::narrow<geometry::planar::IntBox*>(geometry::planar::IntBox::EMPTY);
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        (java::fr_assign(result, result->union_(curr_item->bounding_box())));
    }
    }
    return java::narrow<geometry::planar::IntBox*>(result);
}

void BasicBoard::reset_graphics_update_box() {
    (java::fr_assign(this->update_box, geometry::planar::IntBox::EMPTY));
}

geometry::planar::IntBox* BasicBoard::get_graphics_update_box() {
    return java::narrow<geometry::planar::IntBox*>(this->update_box);
}

void BasicBoard::join_graphics_update_box(geometry::planar::IntBox* p_box) {
    if (java::fr_eq(this->update_box, nullptr)) {
        this->reset_graphics_update_box();
    }
    (java::fr_assign(this->update_box, update_box->union_(p_box)));
}

void BasicBoard::start_notify_observers() {
    if ((!java::fr_eq(this->communication->observers, nullptr))) {
        this->communication->observers->activate();
    }
}

void BasicBoard::end_notify_observers() {
    if ((!java::fr_eq(this->communication->observers, nullptr))) {
        this->communication->observers->deactivate();
    }
}

bool BasicBoard::observers_active() {
    bool result;
    if ((!java::fr_eq(this->communication->observers, nullptr))) {
        (java::fr_assign(result, this->communication->observers->is_active()));
    } else {
        (java::fr_assign(result, false));
    }
    return java::fr_num(result);
}

board::Connectable* BasicBoard::make_conductive(board::ObstacleArea* p_area, int32_t p_net_no) {
    board::Item* new_item = nullptr;
    geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(p_area->get_relative_area());
    int32_t layer = java::fr_num(p_area->get_layer());
    board::FixedState* fixed_state = java::narrow<board::FixedState*>(p_area->get_fixed_state());
    geometry::planar::Vector* translation = java::narrow<geometry::planar::Vector*>(p_area->get_translation());
    double rotation = java::fr_num(p_area->get_rotation_in_degree());
    bool side_changed = java::fr_num(p_area->get_side_changed());
    java::Array<int32_t> net_no_arr = java::Array<int32_t>(1);
    (java::fr_assign(net_no_arr[0], p_net_no));
    (java::fr_assign(new_item, new board::ConductionArea(curr_area, layer, translation, rotation, side_changed, net_no_arr, p_area->clearance_class_no(), 0, p_area->get_component_no(), p_area->name, true, fixed_state, this)));
    this->remove_item(java::narrow<board::Item*>(p_area));
    this->insert_item(java::narrow<board::Item*>(new_item));
    return java::narrow<board::Connectable*>(java::narrow<board::Connectable*>(new_item));
}

void BasicBoard::insert_item(board::Item* p_item) {
    if (java::fr_eq(p_item, nullptr)) {
        return;
    }
    if ((((java::fr_eq(this->rules, nullptr) || java::fr_eq(rules->clearance_matrix, nullptr)) || (java::fr_cmp(p_item->clearance_class_no(), 0) < 0)) || (java::fr_cmp(p_item->clearance_class_no(), this->rules->clearance_matrix->get_class_count()) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x61\x79\x65\x72\x65\x64\x42\x6f\x61\x72\x64\x2e\x69\x6e\x73\x65\x72\x74\x5f\x69\x74\x65\x6d\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x20\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 57));
        p_item->set_clearance_class_no(java::fr_num(0));
    }
    (java::fr_assign(p_item->board, this));
    item_list->insert(java::narrow<datastructures::UndoableObjects_Storable*>(p_item));
    search_tree_manager->insert(java::narrow<board::Item*>(p_item));
    this->communication->observers->notify_new(p_item);
    this->additional_update_after_change(java::narrow<board::Item*>(p_item));
}

void BasicBoard::additional_update_after_change(board::Item* p_item) {

}

bool BasicBoard::undo(java::util::TreeSet<java::lang::Integer*>* p_changed_nets) {
    this->components->undo(java::narrow<board::BoardObservers*>(this->communication->observers));
    java::util::Collection<datastructures::UndoableObjects_Storable*>* cancelled_objects = java::narrow<java::util::Collection<datastructures::UndoableObjects_Storable*>*>(new java::util::LinkedList<datastructures::UndoableObjects_Storable*>());
    java::util::Collection<datastructures::UndoableObjects_Storable*>* restored_objects = java::narrow<java::util::Collection<datastructures::UndoableObjects_Storable*>*>(new java::util::LinkedList<datastructures::UndoableObjects_Storable*>());
    bool result = java::fr_num(item_list->undo(cancelled_objects, restored_objects));
    java::util::Iterator<datastructures::UndoableObjects_Storable*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_Storable*>*>(cancelled_objects->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<datastructures::UndoableObjects_Storable*>(it->next())));
            search_tree_manager->remove(java::narrow<board::Item*>(curr_item));
            this->communication->observers->notify_deleted(curr_item);
            if ((!java::fr_eq(p_changed_nets, nullptr))) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    p_changed_nets->add(java::lang::Integer::valueOf(curr_item->get_net_no(java::fr_num(i))));
                }
            }
        }
    delete it;
    (java::fr_assign(it, restored_objects->iterator()));
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<datastructures::UndoableObjects_Storable*>(it->next())));
            (java::fr_assign(curr_item->board, this));
            search_tree_manager->insert(java::narrow<board::Item*>(curr_item));
            this->communication->observers->notify_new(curr_item);
            if ((!java::fr_eq(p_changed_nets, nullptr))) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    p_changed_nets->add(java::lang::Integer::valueOf(curr_item->get_net_no(java::fr_num(i))));
                }
            }
        }
    delete it;
    delete cancelled_objects;
    delete restored_objects;
    return java::fr_num(result);
}

bool BasicBoard::redo(java::util::TreeSet<java::lang::Integer*>* p_changed_nets) {
    this->components->redo(java::narrow<board::BoardObservers*>(this->communication->observers));
    java::util::Collection<datastructures::UndoableObjects_Storable*>* cancelled_objects = java::narrow<java::util::Collection<datastructures::UndoableObjects_Storable*>*>(new java::util::LinkedList<datastructures::UndoableObjects_Storable*>());
    java::util::Collection<datastructures::UndoableObjects_Storable*>* restored_objects = java::narrow<java::util::Collection<datastructures::UndoableObjects_Storable*>*>(new java::util::LinkedList<datastructures::UndoableObjects_Storable*>());
    bool result = java::fr_num(item_list->redo(cancelled_objects, restored_objects));
    java::util::Iterator<datastructures::UndoableObjects_Storable*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_Storable*>*>(cancelled_objects->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<datastructures::UndoableObjects_Storable*>(it->next())));
            search_tree_manager->remove(java::narrow<board::Item*>(curr_item));
            this->communication->observers->notify_deleted(curr_item);
            if ((!java::fr_eq(p_changed_nets, nullptr))) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    p_changed_nets->add(curr_item->get_net_no(java::fr_num(i)));
                }
            }
        }
    delete it;
    (java::fr_assign(it, restored_objects->iterator()));
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<datastructures::UndoableObjects_Storable*>(it->next())));
            (java::fr_assign(curr_item->board, this));
            search_tree_manager->insert(java::narrow<board::Item*>(curr_item));
            this->communication->observers->notify_new(curr_item);
            if ((!java::fr_eq(p_changed_nets, nullptr))) {
                for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                    p_changed_nets->add(curr_item->get_net_no(java::fr_num(i)));
                }
            }
        }
    delete it;
    delete cancelled_objects;
    delete restored_objects;
    return java::fr_num(result);
}

void BasicBoard::generate_snapshot() {
    item_list->generate_snapshot();
    components->generate_snapshot();
}

bool BasicBoard::pop_snapshot() {
    return java::fr_num(item_list->pop_snapshot());
}

void BasicBoard::free_dropped_items() {
    if (item_list->dropped.empty() && retired_tree_infos.empty() && retired_polylines.empty())
        return;
    std::vector<datastructures::UndoableObjects_Storable*> dropped(item_list->dropped.begin(), item_list->dropped.end());
    item_list->dropped.clear();
    std::unordered_set<datastructures::UndoableObjects_Storable*> held;
    item_list->collect_referenced(held);
    if (!retired_tree_infos.empty()) {
        std::unordered_set<geometry::planar::TileShape*> live_shapes;
        for (datastructures::UndoableObjects_Storable* obj : held) {
            auto* item = dynamic_cast<board::Item*>(obj);
            if (item == nullptr || item->search_trees_info == nullptr)
                continue;
            for (auto* info : java::iterate(item->search_trees_info->tree_list)) {
                for (int32_t i = 0; i < info->precalculated_tree_shapes.length; ++i)
                    live_shapes.insert(info->precalculated_tree_shapes[i]);
            }
        }
        // a leaf may keep a tree shape as its bounding shape, also after the leaf moved to a cut piece
        for (auto* tree : java::iterate(search_tree_manager->compensated_search_trees)) {
            std::vector<datastructures::ShapeTree_TreeNode*> stack;
            if (tree->root != nullptr)
                stack.push_back(tree->root);
            while (!stack.empty()) {
                datastructures::ShapeTree_TreeNode* node = stack.back();
                stack.pop_back();
                if (node->bounding_shape != nullptr)
                    live_shapes.insert(node->bounding_shape);
                if (auto* inner = dynamic_cast<datastructures::ShapeTree_InnerNode*>(node)) {
                    if (inner->first_child != nullptr)
                        stack.push_back(inner->first_child);
                    if (inner->second_child != nullptr)
                        stack.push_back(inner->second_child);
                }
            }
        }
        // shapes derived from one another share lines and corner points
        std::unordered_set<const void*> gone;
        auto shape_lines = [](geometry::planar::TileShape* p_shape) -> java::Array<geometry::planar::Line*> {
            if (auto* oct = java::narrow<geometry::planar::IntOctagon*>(p_shape)) {
                if (oct->precalculated_to_simplex != nullptr && oct->precalculated_to_simplex != geometry::planar::Simplex::EMPTY)
                    return oct->precalculated_to_simplex->arr;
            } else if (auto* simplex = java::narrow<geometry::planar::Simplex*>(p_shape)) {
                return simplex->arr;
            }
            return java::Array<geometry::planar::Line*>(0);
        };
        for (geometry::planar::TileShape* shape : live_shapes) {
            if (auto* box = java::narrow<geometry::planar::IntBox*>(shape)) {
                gone.insert(box->ll);
                gone.insert(box->ur);
            }
            java::Array<geometry::planar::Line*> lines = shape_lines(shape);
            for (int32_t i = 0; i < lines.length; ++i) {
                gone.insert(lines[i]);
                gone.insert(lines[i]->a);
                gone.insert(lines[i]->b);
                gone.insert(lines[i]->dir);
            }
        }
        auto drop = [&](auto* p_object) {
            if (p_object != nullptr && gone.insert(p_object).second)
                delete p_object;
        };
        auto drop_line = [&](geometry::planar::Line* p_line) {
            if (p_line == nullptr || !gone.insert(p_line).second)
                return;
            drop(p_line->a);
            drop(p_line->b);
            drop(p_line->dir);
            delete p_line;
        };
        auto drop_shape = [&](geometry::planar::TileShape* p_shape) {
            if (p_shape == geometry::planar::IntOctagon::EMPTY || p_shape == geometry::planar::IntBox::EMPTY || p_shape == geometry::planar::Simplex::EMPTY)
                return;
            java::Array<geometry::planar::Line*> lines = shape_lines(p_shape);
            for (int32_t i = 0; i < lines.length; ++i)
                drop_line(lines[i]);
            if (auto* oct = java::narrow<geometry::planar::IntOctagon*>(p_shape)) {
                if (geometry::planar::Simplex* cached = oct->precalculated_to_simplex; cached != nullptr && cached != geometry::planar::Simplex::EMPTY) {
                    oct->precalculated_to_simplex = nullptr;
                    cached->delete_precalculated();
                    delete cached;
                }
            } else if (auto* box = java::narrow<geometry::planar::IntBox*>(p_shape)) {
                drop(box->ll);
                drop(box->ur);
            } else if (auto* simplex = java::narrow<geometry::planar::Simplex*>(p_shape)) {
                simplex->delete_precalculated();
            }
            delete p_shape;
        };
        std::unordered_set<geometry::planar::TileShape*> freed_shapes;
        std::unordered_set<board::ItemSearchTreesInfo*> freed_infos;
        for (board::ItemSearchTreesInfo* retired : retired_tree_infos) {
            if (!freed_infos.insert(retired).second)
                continue;
            for (auto* info : java::iterate(retired->tree_list)) {
                for (int32_t i = 0; i < info->precalculated_tree_shapes.length; ++i) {
                    geometry::planar::TileShape* shape = info->precalculated_tree_shapes[i];
                    if (shape != nullptr && live_shapes.count(shape) == 0 && freed_shapes.insert(shape).second) {
                        // a leaf of a simplex keeps the cached bounding octagon of that simplex
                        if (auto* simplex = java::narrow<geometry::planar::Simplex*>(shape)) {
                            if (live_shapes.count(simplex->precalculated_bounding_octagon) != 0)
                                simplex->precalculated_bounding_octagon = nullptr;
                        }
                        drop_shape(shape);
                    }
                }
                delete info;
            }
            delete retired->tree_list;
            delete retired;
        }
        retired_tree_infos.clear();
    }
    // undo clones share the polyline of their original, joined polylines share lines
    std::unordered_set<geometry::planar::Polyline*> kept_lines;
    std::unordered_set<geometry::planar::Line*> kept_line_objs;
    std::unordered_set<geometry::planar::Point*> kept_points{geometry::planar::Point::ZERO};
    for (datastructures::UndoableObjects_Storable* obj : held) {
        if (auto* drill = dynamic_cast<board::DrillItem*>(obj))
            kept_points.insert(drill->DrillItem::get_center());
        if (auto* trace = dynamic_cast<board::PolylineTrace*>(obj)) {
            kept_lines.insert(trace->lines);
            if (trace->lines != nullptr) {
                for (int32_t i = 0; i < trace->lines->precalculated_corners.length; ++i)
                    kept_points.insert(trace->lines->precalculated_corners[i]);
                for (int32_t i = 0; i < trace->lines->arr.length; ++i) {
                    geometry::planar::Line* line = trace->lines->arr[i];
                    kept_line_objs.insert(line);
                    if (line != nullptr) {
                        kept_points.insert(line->a);
                        kept_points.insert(line->b);
                    }
                }
            }
        }
    }
    std::unordered_set<geometry::planar::Polyline*> freed_lines;
    std::unordered_set<geometry::planar::Line*> freed_line_objs;
    // lines and their opposite() copies share end points, new lines may use cached polyline corners
    std::unordered_set<geometry::planar::Point*> freed_points;
    std::unordered_set<geometry::planar::Point*> shell_points;
    auto note_point = [&](geometry::planar::Point* p_point) {
        if (kept_points.count(p_point) == 0 && shell_points.count(p_point) == 0)
            freed_points.insert(p_point);
    };
    auto free_lines = [&](geometry::planar::Polyline* p_lines) {
        if (p_lines == nullptr || kept_lines.count(p_lines) != 0 || !freed_lines.insert(p_lines).second)
            return;
        for (int32_t i = 0; i < p_lines->arr.length; ++i) {
            geometry::planar::Line* line = p_lines->arr[i];
            if (line == nullptr || kept_line_objs.count(line) != 0 || !freed_line_objs.insert(line).second)
                continue;
            note_point(line->a);
            note_point(line->b);
            delete line->dir;
            delete line;
        }
        for (int32_t i = 0; i < p_lines->precalculated_corners.length; ++i) {
            geometry::planar::Point* corner = p_lines->precalculated_corners[i];
            if (corner == nullptr)
                continue;
            if (kept_points.count(corner) != 0 || !shell_points.insert(corner).second)
                p_lines->precalculated_corners[i] = nullptr;
            else
                freed_points.erase(corner);
        }
        geometry::planar::free_polyline_shell(p_lines);
    };
    for (geometry::planar::Polyline* lines : retired_polylines)
        free_lines(lines);
    retired_polylines.clear();
    for (datastructures::UndoableObjects_Storable* obj : dropped) {
        auto* trace = dynamic_cast<board::PolylineTrace*>(obj);
        if (trace == nullptr || held.count(obj) != 0 || trace->is_on_the_board())
            continue;
        free_lines(trace->lines);
        delete trace;
    }
    freed_points.erase(nullptr);
    for (geometry::planar::Point* point : freed_points)
        delete point;
}

board::Trace* BasicBoard::get_trace_tail(geometry::planar::Point* p_location, int32_t p_layer, java::Array<int32_t> p_net_no_arr) {
    geometry::planar::IntBox* point_shape = geometry::planar::TileShape::get_instance(p_location);
    java::util::Collection<board::SearchTreeObject*>* found_items = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(this->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(point_shape), java::fr_num(p_layer)));
    // an IntPoint's surrounding box uses the point itself as both corners
    if (point_shape->ll == p_location)
        delete point_shape;
    else
        geometry::planar::free_offset_shape(point_shape);
    std::unique_ptr<java::util::Collection<board::SearchTreeObject*>> found_owner(found_items);
    std::unique_ptr<java::util::Iterator<board::SearchTreeObject*>> it(found_items->iterator());
    while (it->hasNext()) {
            board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
            if ((java::narrow<board::Trace*>(curr_ob) != nullptr)) {
                board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_ob));
                if (!curr_trace->nets_equal(p_net_no_arr)) {
                    continue;
                }
                if (curr_trace->first_corner()->equals(p_location)) {
                    std::unique_ptr<java::util::Collection<board::Item*>> contacts(curr_trace->get_start_contacts());
                    if (java::fr_eq(contacts->size(), 0)) {
                        return java::narrow<board::Trace*>(curr_trace);
                    }
                }
                if (curr_trace->last_corner()->equals(p_location)) {
                    std::unique_ptr<java::util::Collection<board::Item*>> contacts(curr_trace->get_end_contacts());
                    if (java::fr_eq(contacts->size(), 0)) {
                        return java::narrow<board::Trace*>(curr_trace);
                    }
                }
            }
        }
    return nullptr;
}

bool BasicBoard::remove_if_cycle(board::Trace* p_trace) {
    if (!p_trace->is_on_the_board()) {
        return java::fr_num(false);
    }
    if (!p_trace->is_cycle()) {
        return java::fr_num(false);
    }
    java::Array<int8_t> tail_at_endpoint_before = nullptr;
    java::Array<geometry::planar::Point*> end_corners = nullptr;
    int32_t curr_layer = java::fr_num(p_trace->get_layer());
    java::Array<int32_t> curr_net_no_arr = p_trace->net_no_arr;
    (java::fr_assign(end_corners, java::Array<geometry::planar::Point*>(2)));
    (java::fr_assign(end_corners[0], p_trace->first_corner()));
    (java::fr_assign(end_corners[1], p_trace->last_corner()));
    (java::fr_assign(tail_at_endpoint_before, java::Array<bool>(2)));
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        board::Trace* tail = java::narrow<board::Trace*>(this->get_trace_tail(java::narrow<geometry::planar::Point*>(end_corners[i]), java::fr_num(curr_layer), curr_net_no_arr));
        (java::fr_assign(tail_at_endpoint_before[i], (!java::fr_eq(tail, nullptr))));
    }
    java::util::TreeSet<board::Item*>* connection_items = java::narrow<java::util::TreeSet<board::Item*>*>(p_trace->get_connection_items());
    this->remove_items(connection_items, java::fr_num(false));
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        if (!tail_at_endpoint_before[i]) {
            board::Trace* tail = java::narrow<board::Trace*>(this->get_trace_tail(java::narrow<geometry::planar::Point*>(end_corners[i]), java::fr_num(curr_layer), curr_net_no_arr));
            if ((!java::fr_eq(tail, nullptr))) {
                this->remove_items(tail->get_connection_items(), java::fr_num(false));
            }
        }
    }
    return java::fr_num(true);
}

board::TestLevel* BasicBoard::get_test_level() {
    return java::narrow<board::TestLevel*>(this->test_level);
}

void BasicBoard::set_test_level(board::TestLevel* p_value) {
    (java::fr_assign(this->test_level, p_value));
}

void BasicBoard::readObject(java::io::ObjectInputStream* p_stream) {
    p_stream->defaultReadObject();
    (java::fr_assign(this->search_tree_manager, new board::SearchTreeManager(this)));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(this->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            (java::fr_assign(curr_item->board, this));
            search_tree_manager->insert(java::narrow<board::Item*>(curr_item));
        }
}
}
