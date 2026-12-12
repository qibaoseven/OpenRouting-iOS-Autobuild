#include "designformats/specctra/Wiring.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/Trace.h"
#include "board/PolylineTrace.h"
#include "board/FixedState.h"
#include "board/ItemSelectionFilter.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "board/FixedState.h"
#include "board/PolylineTrace.h"
#include "board/BasicBoard.h"
#include "board/ConductionArea.h"
#include "board/Layer.h"
#include "board/Trace.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ItemSelectionFilter.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/BoardRules.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/UndoableObjects.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Area.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace designformats { namespace specctra {
Wiring::Wiring() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x77\x69\x72\x69\x6e\x67", 6)) {

}

bool Wiring::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 41));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 41));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        bool read_ok = java::fr_num(true);
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::WIRE)) {
                this->read_wire_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA)) {
                (java::fr_assign(read_ok, this->read_via_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par))));
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
        if (!read_ok) {
            return java::fr_num(false);
        }
    }
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    for (int32_t i = 1; (java::fr_cmp(i, board->rules->nets->max_net_no()) <= 0); ++i) {
        board->normalize_traces(i);
    }
    return java::fr_num(true);
}

void Wiring::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x77\x69\x72\x69\x6e\x67", 6));
    java::util::Collection<board::Trace*>* board_wires = java::narrow<java::util::Collection<board::Trace*>*>(p_par->board->get_traces());
    java::util::Iterator<board::Trace*>* it = java::narrow<java::util::Iterator<board::Trace*>*>(board_wires->iterator());
    while (it->hasNext()) {
            Wiring::write_wire_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Trace*>(java::narrow<board::Trace*>(it->next())));
        }
    java::util::Collection<board::Via*>* board_vias = java::narrow<java::util::Collection<board::Via*>*>(p_par->board->get_vias());
    for (auto* fr_fe_curr_via : java::iterate(board_vias)) {
        board::Via* curr_via = java::narrow<board::Via*>(fr_fe_curr_via);
{
        Wiring::write_via_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Via*>(curr_via));
    }
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it2 = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(p_par->board->item_list->start_read_object());
    for (; ; ) {
        java::lang::Object* curr_ob = java::narrow<java::lang::Object*>(p_par->board->item_list->read_object(it2));
        if (java::fr_eq(curr_ob, nullptr)) {
            break;
        }
        if (!(java::narrow<board::ConductionArea*>(curr_ob) != nullptr)) {
            continue;
        }
        board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_ob));
        if (!p_par->board->layer_structure->arr) {
            continue;
        }
        Wiring::write_conduction_area_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_ob)));
    }
    p_par->file->end_scope();
}

void Wiring::write_via_scope(designformats::specctra::WriteScopeParameter* p_par, board::Via* p_via) {
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(p_via->get_padstack());
    geometry::planar::FloatPoint* via_location = java::narrow<geometry::planar::FloatPoint*>(p_via->get_center()->to_float());
    java::Array<double> via_coor = p_par->coordinate_transform->board_to_dsn(via_location);
    int32_t net_no;
    rules::Net* via_net = nullptr;
    if ((java::fr_cmp(p_via->net_count(), 0) > 0)) {
        (java::fr_assign(net_no, p_via->get_net_no(0)));
        (java::fr_assign(via_net, p_par->board->rules->nets->get(net_no)));
    } else {
        (java::fr_assign(net_no, 0));
        (java::fr_assign(via_net, nullptr));
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x76\x69\x61\x20", 4));
    p_par->identifier_type->write(via_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    for (int32_t i = 0; (java::fr_cmp(i, via_coor.length) < 0); ++i) {
        p_par->file->write(QString::fromUtf8("\x20", 1));
        p_par->file->write(java::lang::Double::toString(via_coor[i]));
    }
    if ((!java::fr_eq(via_net, nullptr))) {
        Wiring::write_net(java::narrow<rules::Net*>(via_net), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    designformats::specctra::Rule::write_item_clearance_class(p_par->board->rules->clearance_matrix->get_name(java::fr_num(p_via->clearance_class_no())), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    Wiring::write_fixed_state(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<board::FixedState*>(p_via->get_fixed_state()));
    p_par->file->end_scope();
}

void Wiring::write_wire_scope(designformats::specctra::WriteScopeParameter* p_par, board::Trace* p_wire) {
    if (!(java::narrow<board::PolylineTrace*>(p_wire) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x77\x72\x69\x74\x65\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x74\x72\x61\x63\x65\x20\x74\x79\x70\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 55));
        return;
    }
    board::PolylineTrace* curr_wire = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(p_wire));
    int32_t layer_no = java::fr_num(curr_wire->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[layer_no]);
    designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, layer_no, board_layer->is_signal));
    double wire_width = java::fr_num(p_par->coordinate_transform->board_to_dsn((2 * curr_wire->get_half_width())));
    rules::Net* wire_net = nullptr;
    if ((java::fr_cmp(curr_wire->net_count(), 0) > 0)) {
        (java::fr_assign(wire_net, p_par->board->rules->nets->get(curr_wire->get_net_no(0))));
    }
    if (java::fr_eq(wire_net, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x77\x72\x69\x74\x65\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 38));
        return;
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x77\x69\x72\x65", 4));
    if (p_par->compat_mode) {
        java::Array<geometry::planar::Point*> corner_arr = curr_wire->polyline()->corner_arr();
        java::Array<geometry::planar::FloatPoint*> float_corner_arr = java::Array<geometry::planar::FloatPoint*>(corner_arr.length);
        for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
            (java::fr_assign(float_corner_arr[i], corner_arr[i]->to_float()));
        }
        java::Array<double> coors = p_par->coordinate_transform->board_to_dsn(float_corner_arr);
        designformats::specctra::PolygonPath* curr_path = java::narrow<designformats::specctra::PolygonPath*>(new designformats::specctra::PolygonPath(curr_layer, wire_width, coors));
        curr_path->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    } else {
        java::Array<double> coors = p_par->coordinate_transform->board_to_dsn(curr_wire->polyline()->arr);
        designformats::specctra::PolylinePath* curr_path = java::narrow<designformats::specctra::PolylinePath*>(new designformats::specctra::PolylinePath(curr_layer, wire_width, coors));
        curr_path->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    Wiring::write_net(java::narrow<rules::Net*>(wire_net), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    designformats::specctra::Rule::write_item_clearance_class(p_par->board->rules->clearance_matrix->get_name(java::fr_num(p_wire->clearance_class_no())), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    Wiring::write_fixed_state(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<board::FixedState*>(curr_wire->get_fixed_state()));
    p_par->file->end_scope();
}

void Wiring::write_conduction_area_scope(designformats::specctra::WriteScopeParameter* p_par, board::ConductionArea* p_conduction_area) {
    int32_t net_count = java::fr_num(p_conduction_area->net_count());
    if (((java::fr_cmp(net_count, 0) <= 0) || (java::fr_cmp(net_count, 1) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x77\x72\x69\x74\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x65\x74\x20\x63\x6f\x75\x6e\x74", 39));
        return;
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(p_par->board->rules->nets->get(p_conduction_area->get_net_no(0)));
    geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(p_conduction_area->get_area());
    int32_t layer_no = java::fr_num(p_conduction_area->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[layer_no]);
    designformats::specctra::Layer* conduction_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, layer_no, board_layer->is_signal));
    geometry::planar::Shape* boundary_shape = nullptr;
    java::Array<geometry::planar::Shape*> holes;
    if ((java::narrow<geometry::planar::Shape*>(curr_area) != nullptr)) {
        (java::fr_assign(boundary_shape, java::narrow<geometry::planar::Shape*>(curr_area)));
        (java::fr_assign(holes, java::Array<geometry::planar::Shape*>(0)));
    } else {
        (java::fr_assign(boundary_shape, curr_area->get_border()));
        (java::fr_assign(holes, curr_area->get_holes()));
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x77\x69\x72\x65\x20", 5));
    designformats::specctra::Shape* dsn_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(boundary_shape), java::narrow<designformats::specctra::Layer*>(conduction_layer)));
    if ((!java::fr_eq(dsn_shape, nullptr))) {
        dsn_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
        designformats::specctra::Shape* dsn_hole = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(holes[i]), java::narrow<designformats::specctra::Layer*>(conduction_layer)));
        dsn_hole->write_hole_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    Wiring::write_net(java::narrow<rules::Net*>(curr_net), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    designformats::specctra::Rule::write_item_clearance_class(p_par->board->rules->clearance_matrix->get_name(java::fr_num(p_conduction_area->clearance_class_no())), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    p_par->file->end_scope();
}

void Wiring::write_net(rules::Net* p_net, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28", 1));
    designformats::specctra::Net::write_net_id(java::narrow<rules::Net*>(p_net), java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<datastructures::IdentifierType*>(p_identifier_type));
    p_file->write(QString::fromUtf8("\x29", 1));
}

void Wiring::write_fixed_state(datastructures::IndentFileWriter* p_file, board::FixedState* p_fixed_state) {
    if (java::fr_eq(p_fixed_state, board::FixedState::UNFIXED)) {
        return;
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x74\x79\x70\x65\x20", 6));
    if (java::fr_eq(p_fixed_state, board::FixedState::SHOVE_FIXED)) {
        p_file->write(QString::fromUtf8("\x73\x68\x6f\x76\x65\x5f\x66\x69\x78\x65\x64\x29", 12));
    } else     if (java::fr_eq(p_fixed_state, board::FixedState::SYSTEM_FIXED)) {
        p_file->write(QString::fromUtf8("\x66\x69\x78\x29", 4));
    } else {
        p_file->write(QString::fromUtf8("\x70\x72\x6f\x74\x65\x63\x74\x29", 8));
    }
}

board::Item* Wiring::read_wire_scope(designformats::specctra::ReadScopeParameter* p_par) {
    designformats::specctra::Net_Id* net_id = nullptr;
    QString clearance_class_name = nullptr;
    board::FixedState* fixed = java::narrow<board::FixedState*>(board::FixedState::UNFIXED);
    designformats::specctra::Path* path = nullptr;
    designformats::specctra::Shape* border_shape = nullptr;
    java::util::Collection<designformats::specctra::Shape*>* hole_list = java::narrow<java::util::Collection<designformats::specctra::Shape*>*>(new java::util::LinkedList<designformats::specctra::Shape*>());
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 46));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 46));
            return nullptr;
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYGON_PATH)) {
                (java::fr_assign(path, designformats::specctra::Shape::read_polygon_path_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYLINE_PATH)) {
                (java::fr_assign(path, designformats::specctra::Shape::read_polyline_path_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::RECTANGLE)) {
                (java::fr_assign(border_shape, designformats::specctra::Shape::read_rectangle_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYGON)) {
                (java::fr_assign(border_shape, designformats::specctra::Shape::read_polygon_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CIRCLE)) {
                (java::fr_assign(border_shape, designformats::specctra::Shape::read_circle_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::WINDOW)) {
                designformats::specctra::Shape* hole_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure)));
                hole_list->add(hole_shape);
                try {
                (java::fr_assign(next_token, p_par->scanner->next_token()));
                } catch (java::io::IOException* e) {
                java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 46));
                return nullptr;
                }
                if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                    java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
                    return nullptr;
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::NET)) {
                (java::fr_assign(net_id, this->read_net_id(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                (java::fr_assign(clearance_class_name, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::TYPE)) {
                (java::fr_assign(fixed, this->calc_fixed(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    if ((java::fr_eq(path, nullptr) && java::fr_eq(border_shape, nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x68\x61\x70\x65\x20\x6d\x69\x73\x73\x69\x6e\x67", 37));
        return nullptr;
    }
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    rules::NetClass* net_class = java::narrow<rules::NetClass*>(board->rules->get_default_net_class());
    java::util::Collection<rules::Net*>* found_nets = java::narrow<java::util::Collection<rules::Net*>*>(this->get_subnets(java::narrow<designformats::specctra::Net_Id*>(net_id), java::narrow<rules::BoardRules*>(board->rules)));
    java::Array<int32_t> net_no_arr = java::Array<int32_t>(found_nets->size());
    int32_t curr_index = java::fr_num(0);
    for (auto* fr_fe_curr_net : java::iterate(found_nets)) {
        rules::Net* curr_net = java::narrow<rules::Net*>(fr_fe_curr_net);
{
        (java::fr_assign(net_no_arr[curr_index], curr_net->net_number));
        (java::fr_assign(net_class, curr_net->get_class()));
        ++curr_index;
    }
    }
    int32_t clearance_class_no = java::fr_num(-1);
    if ((!java::fr_eq(clearance_class_name, nullptr))) {
        (java::fr_assign(clearance_class_no, board->rules->clearance_matrix->get_no(clearance_class_name)));
    }
    int32_t layer_no;
    int32_t half_width;
    if ((!java::fr_eq(path, nullptr))) {
        (java::fr_assign(layer_no, path->layer->no));
        (java::fr_assign(half_width, static_cast<int32_t>(java::lang::Math::round(p_par->coordinate_transform->dsn_to_board((path->width / 2))))));
    } else {
        (java::fr_assign(layer_no, border_shape->layer->no));
        (java::fr_assign(half_width, 0));
    }
    if (((java::fr_cmp(layer_no, 0) < 0) || (java::fr_cmp(layer_no, board->get_layer_count()) >= 0))) {
        java::lang::System::out.print(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6c\x61\x79\x65\x72\x20", 41));
        if ((!java::fr_eq(path, nullptr))) {
            java::lang::System::out.println(path->layer->name);
        } else {
            java::lang::System::out.println(border_shape->layer->name);
        }
        return nullptr;
    }
    geometry::planar::IntBox* bounding_box = java::narrow<geometry::planar::IntBox*>(board->get_bounding_box());
    board::Item* result = nullptr;
    if ((!java::fr_eq(border_shape, nullptr))) {
        if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
            (java::fr_assign(clearance_class_no, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA))));
        }
        java::util::Collection<designformats::specctra::Shape*>* area = java::narrow<java::util::Collection<designformats::specctra::Shape*>*>(new java::util::LinkedList<designformats::specctra::Shape*>());
        area->add(border_shape);
        area->addAll(hole_list);
        geometry::planar::Area* conduction_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board(area, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
        (java::fr_assign(result, board->insert_conduction_area(conduction_area, layer_no, net_no_arr, clearance_class_no, false, fixed)));
    } else     if ((java::narrow<designformats::specctra::PolygonPath*>(path) != nullptr)) {
        if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
            (java::fr_assign(clearance_class_no, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::TRACE))));
        }
        java::Array<geometry::planar::IntPoint*> corner_arr = java::Array<geometry::planar::IntPoint*>((path->coordinate_arr.length / 2));
        java::Array<double> curr_point = java::Array<double>(2);
        for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
            (java::fr_assign(curr_point[0], path->coordinate_arr[(2 * i)]));
            (java::fr_assign(curr_point[1], path->coordinate_arr[((2 * i) + 1)]));
            geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_par->coordinate_transform->dsn_to_board(curr_point));
            if (java::fr_eq(curr_corner, nullptr)
                    || !bounding_box->contains(curr_corner)) {
                delete curr_corner;
                java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x77\x69\x72\x65\x20\x63\x6f\x72\x6e\x65\x72\x20\x6f\x75\x74\x73\x69\x64\x65\x20\x62\x6f\x61\x72\x64", 49));
                return nullptr;
            }
            (java::fr_assign(corner_arr[i], curr_corner->round()));
            delete curr_corner;
        }
        geometry::planar::Polyline* trace_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(corner_arr));
        (java::fr_assign(result, board->insert_trace_without_cleaning(trace_polyline, layer_no, half_width, net_no_arr, clearance_class_no, fixed)));
    } else     if ((java::narrow<designformats::specctra::PolylinePath*>(path) != nullptr)) {
        if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
            (java::fr_assign(clearance_class_no, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::TRACE))));
        }
        java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>((path->coordinate_arr.length / 4));
        java::Array<double> curr_point = java::Array<double>(2);
        for (int32_t i = 0; (java::fr_cmp(i, line_arr.length) < 0); ++i) {
            (java::fr_assign(curr_point[0], path->coordinate_arr[(4 * i)]));
            (java::fr_assign(curr_point[1], path->coordinate_arr[((4 * i) + 1)]));
            geometry::planar::FloatPoint* curr_a = java::narrow<geometry::planar::FloatPoint*>(p_par->coordinate_transform->dsn_to_board(curr_point));
            (java::fr_assign(curr_point[0], path->coordinate_arr[((4 * i) + 2)]));
            (java::fr_assign(curr_point[1], path->coordinate_arr[((4 * i) + 3)]));
            geometry::planar::FloatPoint* curr_b = java::narrow<geometry::planar::FloatPoint*>(p_par->coordinate_transform->dsn_to_board(curr_point));
            (java::fr_assign(line_arr[i], new geometry::planar::Line(curr_a->round(), curr_b->round())));
            delete curr_a;
            delete curr_b;
        }
        geometry::planar::Polyline* trace_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
        (java::fr_assign(result, board->insert_trace_without_cleaning(trace_polyline, layer_no, half_width, net_no_arr, clearance_class_no, fixed)));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x50\x61\x74\x68\x20\x73\x75\x62\x63\x6c\x61\x73\x73", 48));
        return nullptr;
    }
    if (((!java::fr_eq(result, nullptr)) && java::fr_eq(result->net_count(), 0))) {
        this->try_correct_net(java::narrow<board::Item*>(result));
    }
    return java::narrow<board::Item*>(result);
}

void Wiring::try_correct_net(board::Item* p_item) {
    if (!(java::narrow<board::Trace*>(p_item) != nullptr)) {
        return;
    }
    board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(p_item));
    java::util::TreeSet<board::Item*>* contacts = java::narrow<java::util::TreeSet<board::Item*>*>(curr_trace->get_normal_contacts(java::narrow<geometry::planar::Point*>(curr_trace->first_corner()), java::fr_num(true)));
    contacts->addAll(curr_trace->get_normal_contacts(java::narrow<geometry::planar::Point*>(curr_trace->last_corner()), java::fr_num(true)));
    int32_t corrected_net_no = java::fr_num(0);
    for (auto* fr_fe_curr_contact : java::iterate(contacts)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (java::fr_eq(curr_contact->net_count(), 1)) {
            (java::fr_assign(corrected_net_no, curr_contact->get_net_no(java::fr_num(0))));
            break;
        }
    }
    }
    if ((!java::fr_eq(corrected_net_no, 0))) {
        p_item->assign_net_no(java::fr_num(corrected_net_no));
    }
}

java::util::Collection<rules::Net*>* Wiring::get_subnets(designformats::specctra::Net_Id* p_net_id, rules::BoardRules* p_rules) {
    java::util::Collection<rules::Net*>* found_nets = java::narrow<java::util::Collection<rules::Net*>*>(new java::util::LinkedList<rules::Net*>());
    if ((!java::fr_eq(p_net_id, nullptr))) {
        if ((java::fr_cmp(p_net_id->subnet_number, 0) > 0)) {
            rules::Net* found_net = java::narrow<rules::Net*>(p_rules->nets->get(p_net_id->name, java::fr_num(p_net_id->subnet_number)));
            if ((!java::fr_eq(found_net, nullptr))) {
                found_nets->add(found_net);
            }
        } else {
            (java::fr_assign(found_nets, p_rules->nets->get(p_net_id->name)));
        }
    }
    return java::narrow<java::util::Collection<rules::Net*>*>(found_nets);
}

bool Wiring::read_via_scope(designformats::specctra::ReadScopeParameter* p_par) {
    try {
    board::FixedState* fixed = java::narrow<board::FixedState*>(board::FixedState::UNFIXED);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_par->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x61\x6d\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 45));
        return java::fr_num(false);
    }
    QString padstack_name = java::as_string(next_token);
    java::Array<double> location = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return java::fr_num(false);
        }
    }
    designformats::specctra::Net_Id* net_id = nullptr;
    QString clearance_class_name = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 45));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::NET)) {
                (java::fr_assign(net_id, this->read_net_id(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                (java::fr_assign(clearance_class_name, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::TYPE)) {
                (java::fr_assign(fixed, this->calc_fixed(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    library::Padstack* curr_padstack = java::narrow<library::Padstack*>(board->library->padstacks->get(padstack_name));
    if (java::fr_eq(curr_padstack, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x76\x69\x61\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 45));
        return java::fr_num(false);
    }
    rules::NetClass* net_class = java::narrow<rules::NetClass*>(board->rules->get_default_net_class());
    java::util::Collection<rules::Net*>* found_nets = java::narrow<java::util::Collection<rules::Net*>*>(this->get_subnets(java::narrow<designformats::specctra::Net_Id*>(net_id), java::narrow<rules::BoardRules*>(board->rules)));
    if (((!java::fr_eq(net_id, nullptr)) && found_nets->isEmpty())) {
        java::lang::System::out.print(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x65\x74\x20\x77\x69\x74\x68\x20\x6e\x61\x6d\x65\x20", 37));
        java::lang::System::out.print(net_id->name);
        java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 10));
    }
    java::Array<int32_t> net_no_arr = java::Array<int32_t>(found_nets->size());
    int32_t curr_index = java::fr_num(0);
    for (auto* fr_fe_curr_net : java::iterate(found_nets)) {
        rules::Net* curr_net = java::narrow<rules::Net*>(fr_fe_curr_net);
{
        (java::fr_assign(net_no_arr[curr_index], curr_net->net_number));
        (java::fr_assign(net_class, curr_net->get_class()));
    }
    }
    int32_t clearance_class_no = java::fr_num(-1);
    if ((!java::fr_eq(clearance_class_name, nullptr))) {
        (java::fr_assign(clearance_class_no, board->rules->clearance_matrix->get_no(clearance_class_name)));
    }
    if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
        (java::fr_assign(clearance_class_no, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA))));
    }
    geometry::planar::IntPoint* board_location = java::narrow<geometry::planar::IntPoint*>(p_par->coordinate_transform->dsn_to_board(location)->round());
    if (this->via_exists(java::narrow<geometry::planar::IntPoint*>(board_location), java::narrow<library::Padstack*>(curr_padstack), net_no_arr, java::narrow<board::BasicBoard*>(board))) {
        java::lang::System::out.print(QString::fromUtf8("\x4d\x75\x6c\x74\x69\x70\x6c\x65\x20\x76\x69\x61\x20\x73\x6b\x69\x70\x70\x65\x64\x20\x61\x74\x20\x28", 25));
        // Clang sees this as ambiguous between jcompat's QString + int32_t and
        // Qt's own QString overloads, so convert the numbers explicitly.
        java::lang::System::out.println(QString::number(board_location->x) + QString::fromUtf8("\x2c\x20", 2)
            + QString::number(board_location->y) + QString::fromUtf8("\x29", 1));
    } else {
        bool attach_allowed = java::fr_num((p_par->via_at_smd_allowed && curr_padstack->attach_allowed));
        board->insert_via(curr_padstack, board_location, net_no_arr, clearance_class_no, fixed, attach_allowed);
    }
    return java::fr_num(true);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 45));
    return java::fr_num(false);
    }
}

bool Wiring::via_exists(geometry::planar::IntPoint* p_location, library::Padstack* p_padstack, java::Array<int32_t> p_net_no_arr, board::BasicBoard* p_board) {
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::VIAS));
    int32_t from_layer = java::fr_num(p_padstack->from_layer());
    int32_t to_layer = java::fr_num(p_padstack->to_layer());
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->pick_items(java::narrow<geometry::planar::Point*>(p_location), java::fr_num(p_padstack->from_layer()), java::narrow<board::ItemSelectionFilter*>(filter)));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        board::Via* curr_via = java::narrow<board::Via*>(java::narrow<board::Via*>(curr_item));
        if ((((curr_via->nets_equal(p_net_no_arr) && curr_via->get_center()->equals(p_location)) && java::fr_eq(curr_via->first_layer(), from_layer)) && java::fr_eq(curr_via->last_layer(), to_layer))) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

board::FixedState* Wiring::calc_fixed(designformats::specctra::Scanner* p_scanner) {
    try {
    board::FixedState* result = java::narrow<board::FixedState*>(board::FixedState::UNFIXED);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::SHOVE_FIXED)) {
        (java::fr_assign(result, board::FixedState::SHOVE_FIXED));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::FIX)) {
        (java::fr_assign(result, board::FixedState::SYSTEM_FIXED));
    } else     if ((!java::fr_eq(next_token, designformats::specctra::Keyword::NORMAL))) {
        (java::fr_assign(result, board::FixedState::USER_FIXED));
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x69\x73\x5f\x66\x69\x78\x65\x64\x3a\x20\x29\x20\x65\x78\x70\x65\x63\x74\x65\x64", 27));
        return java::narrow<board::FixedState*>(board::FixedState::UNFIXED);
    }
    return java::narrow<board::FixedState*>(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x69\x73\x5f\x66\x69\x78\x65\x64\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 39));
    return java::narrow<board::FixedState*>(board::FixedState::UNFIXED);
    }
}

designformats::specctra::Net_Id* Wiring::read_net_id(designformats::specctra::Scanner* p_scanner) {
    try {
    int32_t subnet_number = java::fr_num(0);
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x3a\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x69\x64\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 35));
        return nullptr;
    }
    QString net_name = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(subnet_number, java::narrow<java::lang::Integer*>(next_token)));
        (java::fr_assign(next_token, p_scanner->next_token()));
    }
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x72\x69\x6e\x67\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x69\x64\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 44));
    }
    return java::narrow<designformats::specctra::Net_Id*>(new designformats::specctra::Net_Id(net_name, subnet_number));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return nullptr;
    }
}
}}
