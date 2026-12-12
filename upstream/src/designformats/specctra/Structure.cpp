#include "designformats/specctra/Structure.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Point.h"
#include "datastructures/UndoableObjects.h"
#include "rules/BoardRules.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/UndoableObjects.h"
#include "board/FixedState.h"
#include "board/TestLevel.h"
#include "board/FixedState.h"
#include "board/BasicBoard.h"
#include "board/Communication.h"
#include "board/Communication.h"
#include "board/ViaObstacleArea.h"
#include "board/AngleRestriction.h"
#include "board/ConductionArea.h"
#include "board/ObstacleArea.h"
#include "board/Layer.h"
#include "board/RoutingBoard.h"
#include "board/LayerStructure.h"
#include "board/TestLevel.h"
#include "board/Via.h"
#include "board/BoardOutline.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/UndoableObjects.h"
#include "library/BoardLibrary.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/PolylineShape.h"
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
Structure::Structure() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x73\x74\x72\x75\x63\x74\x75\x72\x65", 9)) {

}

bool Structure::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    designformats::specctra::Structure_BoardConstructionInfo* board_construction_info = java::narrow<designformats::specctra::Structure_BoardConstructionInfo*>(new designformats::specctra::Structure_BoardConstructionInfo());
    bool flip_style_rotate_first = java::fr_num(false);
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* keepout_list = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* via_keepout_list = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* place_keepout_list = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
        java::lang::System::out.println(e);
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 44));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        bool read_ok = java::fr_num(true);
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::BOUNDARY)) {
                this->read_boundary_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::Structure_BoardConstructionInfo*>(board_construction_info));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER)) {
                (java::fr_assign(read_ok, this->read_layer_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::Structure_BoardConstructionInfo*>(board_construction_info), p_par->string_quote)));
                if ((!java::fr_eq(p_par->layer_structure, nullptr))) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA)) {
                (java::fr_assign(p_par->via_padstack_names, this->read_via_padstacks(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                board_construction_info->default_rules->addAll(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::KEEPOUT)) {
                if (java::fr_eq(p_par->layer_structure, nullptr)) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                }
                keepout_list->add(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::fr_num(false)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_KEEPOUT)) {
                if (java::fr_eq(p_par->layer_structure, nullptr)) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                }
                via_keepout_list->add(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::fr_num(false)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLACE_KEEPOUT)) {
                if (java::fr_eq(p_par->layer_structure, nullptr)) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                }
                place_keepout_list->add(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::fr_num(false)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLANE_SCOPE)) {
                if (java::fr_eq(p_par->layer_structure, nullptr)) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                }
                designformats::specctra::Keyword::PLANE_SCOPE->read_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::AUTOROUTE_SETTINGS)) {
                if (java::fr_eq(p_par->layer_structure, nullptr)) {
                    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(board_construction_info->layer_info)));
                    (java::fr_assign(p_par->autoroute_settings, designformats::specctra::AutorouteSettings::read_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure))));
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CONTROL)) {
                (java::fr_assign(read_ok, this->read_control_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::FLIP_STYLE)) {
                (java::fr_assign(flip_style_rotate_first, designformats::specctra::PlaceControl::read_flip_style_rotate_first(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::SNAP_ANGLE)) {
                board::AngleRestriction* snap_angle = java::narrow<board::AngleRestriction*>(this->read_snap_angle(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
                if ((!java::fr_eq(snap_angle, nullptr))) {
                    (java::fr_assign(p_par->snap_angle, snap_angle));
                }
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
        if (!read_ok) {
            return java::fr_num(false);
        }
    }
    bool result = java::fr_num(true);
    if (java::fr_eq(p_par->board_handling->get_routing_board(), nullptr)) {
        (java::fr_assign(result, this->create_board(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par), java::narrow<designformats::specctra::Structure_BoardConstructionInfo*>(board_construction_info))));
    }
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    if (java::fr_eq(board, nullptr)) {
        return java::fr_num(false);
    }
    if (flip_style_rotate_first) {
        board->components->set_flip_style_rotate_first(java::fr_num(true));
    }
    board::FixedState* fixed_state = nullptr;
    if (java::fr_eq(board->get_test_level(), board::TestLevel::RELEASE_VERSION)) {
        (java::fr_assign(fixed_state, board::FixedState::SYSTEM_FIXED));
    } else {
        (java::fr_assign(fixed_state, board::FixedState::USER_FIXED));
    }
    for (auto* fr_fe_curr_area : java::iterate(keepout_list)) {
        designformats::specctra::Shape_ReadAreaScopeResult* curr_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(fr_fe_curr_area);
{
        if (!this->insert_keepout(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(curr_area), java::narrow<designformats::specctra::ReadScopeParameter*>(p_par), java::narrow<designformats::specctra::Structure_KeepoutType*>(designformats::specctra::Structure_KeepoutType::keepout), java::narrow<board::FixedState*>(fixed_state))) {
            return java::fr_num(false);
        }
    }
    }
    for (auto* fr_fe_curr_area : java::iterate(via_keepout_list)) {
        designformats::specctra::Shape_ReadAreaScopeResult* curr_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(fr_fe_curr_area);
{
        if (!this->insert_keepout(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(curr_area), java::narrow<designformats::specctra::ReadScopeParameter*>(p_par), java::narrow<designformats::specctra::Structure_KeepoutType*>(designformats::specctra::Structure_KeepoutType::via_keepout), java::narrow<board::FixedState*>(board::FixedState::SYSTEM_FIXED))) {
            return java::fr_num(false);
        }
    }
    }
    for (auto* fr_fe_curr_area : java::iterate(place_keepout_list)) {
        designformats::specctra::Shape_ReadAreaScopeResult* curr_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(fr_fe_curr_area);
{
        if (!this->insert_keepout(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(curr_area), java::narrow<designformats::specctra::ReadScopeParameter*>(p_par), java::narrow<designformats::specctra::Structure_KeepoutType*>(designformats::specctra::Structure_KeepoutType::place_keepout), java::narrow<board::FixedState*>(board::FixedState::SYSTEM_FIXED))) {
            return java::fr_num(false);
        }
    }
    }
    java::util::Iterator<designformats::specctra::ReadScopeParameter_PlaneInfo*>* it = java::narrow<java::util::Iterator<designformats::specctra::ReadScopeParameter_PlaneInfo*>*>(p_par->plane_list->iterator());
    while (it->hasNext()) {
            designformats::specctra::ReadScopeParameter_PlaneInfo* plane_info = java::narrow<designformats::specctra::ReadScopeParameter_PlaneInfo*>(java::narrow<designformats::specctra::ReadScopeParameter_PlaneInfo*>(it->next()));
            designformats::specctra::Net_Id* net_id = java::narrow<designformats::specctra::Net_Id*>(new designformats::specctra::Net_Id(plane_info->net_name, 1));
            if (!p_par->netlist->contains(java::narrow<designformats::specctra::Net_Id*>(net_id))) {
                designformats::specctra::Net* new_net = java::narrow<designformats::specctra::Net*>(p_par->netlist->add_net(java::narrow<designformats::specctra::Net_Id*>(net_id)));
                if ((!java::fr_eq(new_net, nullptr))) {
                    board->rules->nets->add(new_net->id->name, java::fr_num(new_net->id->subnet_number), java::fr_num(true));
                }
            }
            rules::Net* curr_net = java::narrow<rules::Net*>(board->rules->nets->get(plane_info->net_name, java::fr_num(1)));
            if (java::fr_eq(curr_net, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 31));
                continue;
            }
            geometry::planar::Area* plane_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board(plane_info->area->shape_list, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
            designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Shape*>(plane_info->area->shape_list->iterator()->next())->layer);
            if ((java::fr_cmp(curr_layer->no, 0) >= 0)) {
                int32_t clearance_class_no;
                if ((!java::fr_eq(plane_info->area->clearance_class_name, nullptr))) {
                    (java::fr_assign(clearance_class_no, board->rules->clearance_matrix->get_no(plane_info->area->clearance_class_name)));
                    if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
                        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
                        (java::fr_assign(clearance_class_no, rules::BoardRules::clearance_class_none()));
                    }
                } else {
                    (java::fr_assign(clearance_class_no, curr_net->get_class()->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA))));
                }
                java::Array<int32_t> net_numbers = java::Array<int32_t>(1);
                (java::fr_assign(net_numbers[0], curr_net->net_number));
                board->insert_conduction_area(plane_area, curr_layer->no, net_numbers, clearance_class_no, false, board::FixedState::SYSTEM_FIXED);
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65", 39));
                return java::fr_num(false);
            }
        }
    this->insert_missing_power_planes(board_construction_info->layer_info, java::narrow<designformats::specctra::NetList*>(p_par->netlist), java::narrow<board::BasicBoard*>(board));
    p_par->board_handling->initialize_manual_trace_half_widths();
    if ((!java::fr_eq(p_par->autoroute_settings, nullptr))) {
        (java::fr_assign(p_par->board_handling->settings->autoroute_settings, p_par->autoroute_settings));
    }
    return java::fr_num(result);
}

void Structure::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x73\x74\x72\x75\x63\x74\x75\x72\x65", 9));
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x62\x6f\x75\x6e\x64\x61\x72\x79", 8));
    geometry::planar::IntBox* bounds = java::narrow<geometry::planar::IntBox*>(p_par->board->get_bounding_box());
    java::Array<double> rect_coor = p_par->coordinate_transform->board_to_dsn(bounds);
    designformats::specctra::Rectangle* bounding_rectangle = java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(designformats::specctra::Layer::PCB, rect_coor));
    bounding_rectangle->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    p_par->file->end_scope();
    datastructures::UndoableObjects_Storable* curr_ob = nullptr;
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(p_par->board->item_list->start_read_object());
    for (; ; ) {
        (java::fr_assign(curr_ob, p_par->board->item_list->read_object(it)));
        if (java::fr_eq(curr_ob, nullptr)) {
            break;
        }
        if ((java::narrow<board::BoardOutline*>(curr_ob) != nullptr)) {
            break;
        }
    }
    if (java::fr_eq(curr_ob, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x77\x72\x69\x74\x65\x5f\x73\x63\x6f\x70\x65\x3b\x20\x6f\x75\x74\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 40));
        return;
    }
    board::BoardOutline* outline = java::narrow<board::BoardOutline*>(java::narrow<board::BoardOutline*>(curr_ob));
    for (int32_t i = 0; (java::fr_cmp(i, outline->shape_count()) < 0); ++i) {
        designformats::specctra::Shape* outline_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(outline->get_shape(java::fr_num(i))), java::narrow<designformats::specctra::Layer*>(designformats::specctra::Layer::SIGNAL)));
        p_par->file->start_scope();
        p_par->file->write(QString::fromUtf8("\x62\x6f\x75\x6e\x64\x61\x72\x79", 8));
        outline_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
        p_par->file->end_scope();
    }
    Structure::write_snap_angle(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<board::AngleRestriction*>(p_par->board->rules->get_trace_angle_restriction()));
    Structure::write_via_padstacks(java::narrow<library::BoardLibrary*>(p_par->board->library), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    Structure::write_control_scope(java::narrow<rules::BoardRules*>(p_par->board->rules), java::narrow<datastructures::IndentFileWriter*>(p_par->file));
    Structure::write_default_rules(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    designformats::specctra::AutorouteSettings::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<interactive::AutorouteSettings*>(p_par->autoroute_settings), java::narrow<board::LayerStructure*>(p_par->board->layer_structure), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    (java::fr_assign(it, p_par->board->item_list->start_read_object()));
    for (; ; ) {
        (java::fr_assign(curr_ob, p_par->board->item_list->read_object(it)));
        if (java::fr_eq(curr_ob, nullptr)) {
            break;
        }
        if (!(java::narrow<board::ObstacleArea*>(curr_ob) != nullptr)) {
            continue;
        }
        board::ObstacleArea* curr_keepout = java::narrow<board::ObstacleArea*>(java::narrow<board::ObstacleArea*>(curr_ob));
        if ((!java::fr_eq(curr_keepout->get_component_no(), 0))) {
            continue;
        }
        if ((java::narrow<board::ConductionArea*>(curr_keepout) != nullptr)) {
            continue;
        }
        Structure::write_keepout_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::ObstacleArea*>(curr_keepout));
    }
    (java::fr_assign(it, p_par->board->item_list->start_read_object()));
    for (; ; ) {
        (java::fr_assign(curr_ob, p_par->board->item_list->read_object(it)));
        if (java::fr_eq(curr_ob, nullptr)) {
            break;
        }
        if (!(java::narrow<board::ConductionArea*>(curr_ob) != nullptr)) {
            continue;
        }
        board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_ob));
        if (p_par->board->layer_structure->arr[curr_area->get_layer()]->is_signal) {
            continue;
        }
        designformats::specctra::Plane::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_ob)));
    }
    p_par->file->end_scope();
}

void Structure::write_default_rules(designformats::specctra::WriteScopeParameter* p_par) {
    designformats::specctra::Rule::write_default_rule(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(0));
    for (int32_t i = 0; (java::fr_cmp(i, p_par->board->layer_structure->arr.length) < 0); ++i) {
        bool write_layer_rule = java::fr_num(((!java::fr_eq(p_par->board->rules->get_default_net_class()->get_trace_half_width(java::fr_num(i)), p_par->board->rules->get_default_net_class()->get_trace_half_width(java::fr_num(0)))) || !Structure::clearance_equals(java::narrow<rules::ClearanceMatrix*>(p_par->board->rules->clearance_matrix), java::fr_num(i), java::fr_num(0))));
        designformats::specctra::Layer::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(i), java::fr_num(write_layer_rule));
    }
}

void Structure::write_via_padstacks(library::BoardLibrary* p_library, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x76\x69\x61", 4));
    for (int32_t i = 0; (java::fr_cmp(i, p_library->via_padstack_count()) < 0); ++i) {
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(p_library->get_via_padstack(i));
        if ((!java::fr_eq(curr_padstack, nullptr))) {
            p_file->write(QString::fromUtf8("\x20", 1));
            p_identifier_type->write(curr_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x77\x72\x69\x74\x65\x5f\x76\x69\x61\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x73\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x69\x73\x20\x6e\x75\x6c\x6c", 47));
        }
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}

void Structure::write_control_scope(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x63\x6f\x6e\x74\x72\x6f\x6c", 7));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x76\x69\x61\x5f\x61\x74\x5f\x73\x6d\x64\x20", 12));
    bool via_at_smd_allowed = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, p_rules->via_infos->count()) < 0); ++i) {
        if (p_rules->via_infos->get(i)->attach_smd_allowed()) {
            (java::fr_assign(via_at_smd_allowed, true));
            break;
        }
    }
    if (via_at_smd_allowed) {
        p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
    } else {
        p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
    }
    p_file->end_scope();
}

void Structure::write_keepout_scope(designformats::specctra::WriteScopeParameter* p_par, board::ObstacleArea* p_keepout) {
    geometry::planar::Area* keepout_area = java::narrow<geometry::planar::Area*>(p_keepout->get_area());
    int32_t layer_no = java::fr_num(p_keepout->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[layer_no]);
    designformats::specctra::Layer* keepout_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, layer_no, board_layer->is_signal));
    geometry::planar::Shape* boundary_shape = nullptr;
    java::Array<geometry::planar::Shape*> holes;
    if ((java::narrow<geometry::planar::Shape*>(keepout_area) != nullptr)) {
        (java::fr_assign(boundary_shape, java::narrow<geometry::planar::Shape*>(keepout_area)));
        (java::fr_assign(holes, java::Array<geometry::planar::Shape*>(0)));
    } else {
        (java::fr_assign(boundary_shape, keepout_area->get_border()));
        (java::fr_assign(holes, keepout_area->get_holes()));
    }
    p_par->file->start_scope();
    if ((java::narrow<board::ViaObstacleArea*>(p_keepout) != nullptr)) {
        p_par->file->write(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11));
    } else {
        p_par->file->write(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7));
    }
    designformats::specctra::Shape* dsn_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(boundary_shape), java::narrow<designformats::specctra::Layer*>(keepout_layer)));
    if ((!java::fr_eq(dsn_shape, nullptr))) {
        dsn_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
        designformats::specctra::Shape* dsn_hole = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(holes[i]), java::narrow<designformats::specctra::Layer*>(keepout_layer)));
        dsn_hole->write_hole_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    if ((java::fr_cmp(p_keepout->clearance_class_no(), 0) > 0)) {
        designformats::specctra::Rule::write_item_clearance_class(p_par->board->rules->clearance_matrix->get_name(java::fr_num(p_keepout->clearance_class_no())), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    p_par->file->end_scope();
}

bool Structure::read_boundary_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info) {
    designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(nullptr)));
    try {
    java::lang::Object* prev_token = nullptr;
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                (java::fr_assign(p_board_construction_info->outline_clearance_class_name, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            }
        }
        (java::fr_assign(prev_token, next_token));
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x75\x6e\x64\x61\x72\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 53));
    return java::fr_num(false);
    }
    if (java::fr_eq(curr_shape, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x75\x6e\x64\x61\x72\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 44));
        return java::fr_num(true);
    }
    if (java::fr_eq(curr_shape->layer, designformats::specctra::Layer::PCB)) {
        if (java::fr_eq(p_board_construction_info->bounding_shape, nullptr)) {
            (java::fr_assign(p_board_construction_info->bounding_shape, curr_shape));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x75\x6e\x64\x61\x72\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x65\x78\x61\x63\x74\x20\x31\x20\x62\x6f\x75\x6e\x64\x69\x6e\x67\x5f\x73\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 62));
        }
    } else     if (java::fr_eq(curr_shape->layer, designformats::specctra::Layer::SIGNAL)) {
        p_board_construction_info->outline_shapes->add(curr_shape);
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x75\x6e\x64\x61\x72\x79\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6c\x61\x79\x65\x72", 47));
    }
    return java::fr_num(true);
}

bool Structure::read_layer_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info, QString p_string_quote) {
    try {
    bool layer_ok = java::fr_num(true);
    bool is_signal = java::fr_num(true);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return java::fr_num(false);
    }
    java::util::Collection<QString>* net_names = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    QString layer_string = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    while ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            if ((!java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET))) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x28\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
                return java::fr_num(false);
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::TYPE)) {
                (java::fr_assign(next_token, p_scanner->next_token()));
                if (java::fr_eq(next_token, designformats::specctra::Keyword::POWER)) {
                    (java::fr_assign(is_signal, false));
                } else                 if ((!java::fr_eq(next_token, designformats::specctra::Keyword::SIGNAL))) {
                    java::lang::System::out.print(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x6b\x6e\x6f\x77\x6e\x20\x6c\x61\x79\x65\x72\x20\x74\x79\x70\x65\x20", 47));
                    if (java::is_string(next_token)) {
                        java::lang::System::out.print(java::as_string(next_token));
                    }
                    java::lang::System::out.println();
                    (java::fr_assign(layer_ok, false));
                }
                (java::fr_assign(next_token, p_scanner->next_token()));
                if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x29\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                java::util::Collection<designformats::specctra::Rule*>* curr_rules = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                p_board_construction_info->layer_dependent_rules->add(new designformats::specctra::Structure_LayerRule(layer_string, curr_rules));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::USE_NET)) {
                for (; ; ) {
                    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
                    (java::fr_assign(next_token, p_scanner->next_token()));
                    if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
                        break;
                    }
                    if (java::is_string(next_token)) {
                        net_names->add(java::as_string(next_token));
                    } else {
                        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
                    }
                }
            } else {
                Structure::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
    if (layer_ok) {
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(layer_string, p_board_construction_info->found_layer_count, is_signal, net_names));
        p_board_construction_info->layer_info->add(curr_layer);
        ++p_board_construction_info->found_layer_count;
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4c\x61\x79\x65\x72\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 40));
    java::lang::System::out.println(e);
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

java::util::Collection<QString>* Structure::read_via_padstacks(designformats::specctra::Scanner* p_scanner) {
    try {
    java::util::Collection<QString>* normal_vias = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    java::util::Collection<QString>* spare_vias = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::SPARE)) {
                (java::fr_assign(spare_vias, Structure::read_via_padstacks(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                Structure::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        } else         if (java::is_string(next_token)) {
            normal_vias->add(java::as_string(next_token));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 44));
            return nullptr;
        }
    }
    normal_vias->addAll(spare_vias);
    return java::narrow<java::util::Collection<QString>*>(normal_vias);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    return nullptr;
    }
}

bool Structure::read_control_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x74\x72\x6f\x6c\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 52));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x74\x72\x6f\x6c\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 52));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_AT_SMD)) {
                (java::fr_assign(p_par->via_at_smd_allowed, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else {
                Structure::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    return java::fr_num(true);
}

board::AngleRestriction* Structure::read_snap_angle(designformats::specctra::Scanner* p_scanner) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    board::AngleRestriction* snap_angle = nullptr;
    if (java::fr_eq(next_token, designformats::specctra::Keyword::NINETY_DEGREE)) {
        (java::fr_assign(snap_angle, board::AngleRestriction::NINETY_DEGREE));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::FORTYFIVE_DEGREE)) {
        (java::fr_assign(snap_angle, board::AngleRestriction::FORTYFIVE_DEGREE));
    } else     if (java::fr_eq(next_token, designformats::specctra::Keyword::NONE)) {
        (java::fr_assign(snap_angle, board::AngleRestriction::NONE));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x74\x6f\x6b\x65\x6e", 49));
        return nullptr;
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x5f\x73\x63\x6f\x70\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
        return nullptr;
    }
    return java::narrow<board::AngleRestriction*>(snap_angle);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 48));
    return nullptr;
    }
}

void Structure::write_snap_angle(datastructures::IndentFileWriter* p_file, board::AngleRestriction* p_angle_restriction) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65\x20", 11));
    p_file->new_line();
    if (java::fr_eq(p_angle_restriction, board::AngleRestriction::NINETY_DEGREE)) {
        p_file->write(QString::fromUtf8("\x6e\x69\x6e\x65\x74\x79\x5f\x64\x65\x67\x72\x65\x65", 13));
    } else     if (java::fr_eq(p_angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE)) {
        p_file->write(QString::fromUtf8("\x66\x6f\x72\x74\x79\x66\x69\x76\x65\x5f\x64\x65\x67\x72\x65\x65", 16));
    } else {
        p_file->write(QString::fromUtf8("\x6e\x6f\x6e\x65", 4));
    }
    p_file->end_scope();
}

bool Structure::create_board(designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info) {
    int32_t layer_count = java::fr_num(p_board_construction_info->layer_info->size());
    if (java::fr_eq(layer_count, 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x63\x72\x65\x61\x74\x65\x5f\x62\x6f\x61\x72\x64\x3a\x20\x6c\x61\x79\x65\x72\x73\x20\x6d\x69\x73\x73\x69\x6e\x67\x20\x69\x6e\x20\x73\x74\x72\x75\x63\x74\x75\x72\x65\x20\x73\x63\x6f\x70\x65", 57));
        return java::fr_num(false);
    }
    if (java::fr_eq(p_board_construction_info->bounding_shape, nullptr)) {
        if (p_board_construction_info->outline_shapes->isEmpty()) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x63\x72\x65\x61\x74\x65\x5f\x62\x6f\x61\x72\x64\x3a\x20\x6f\x75\x74\x6c\x69\x6e\x65\x20\x6d\x69\x73\x73\x69\x6e\x67", 39));
            (java::fr_assign(p_par->board_outline_ok, false));
            return java::fr_num(false);
        }
        java::util::Iterator<designformats::specctra::Shape*>* it = java::narrow<java::util::Iterator<designformats::specctra::Shape*>*>(p_board_construction_info->outline_shapes->iterator());
        designformats::specctra::Rectangle* bounding_box = java::narrow<designformats::specctra::Rectangle*>(java::narrow<designformats::specctra::Shape*>(it->next())->bounding_box());
        while (it->hasNext()) {
                (java::fr_assign(bounding_box, bounding_box->union_(java::narrow<designformats::specctra::Shape*>(it->next())->bounding_box())));
            }
        (java::fr_assign(p_board_construction_info->bounding_shape, bounding_box));
    }
    designformats::specctra::Rectangle* bounding_box = java::narrow<designformats::specctra::Rectangle*>(p_board_construction_info->bounding_shape->bounding_box());
    java::Array<board::Layer*> board_layer_arr = java::Array<board::Layer*>(layer_count);
    java::util::Iterator<designformats::specctra::Layer*>* it = java::narrow<java::util::Iterator<designformats::specctra::Layer*>*>(p_board_construction_info->layer_info->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, layer_count) < 0); ++i) {
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Layer*>(it->next()));
        if (((java::fr_cmp(curr_layer->no, 0) < 0) || (java::fr_cmp(curr_layer->no, layer_count) >= 0))) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x63\x72\x65\x61\x74\x65\x5f\x62\x6f\x61\x72\x64\x3a\x20\x69\x6c\x6c\x65\x67\x61\x6c\x20\x6c\x61\x79\x65\x72\x20\x6e\x75\x6d\x62\x65\x72", 44));
            return java::fr_num(false);
        }
        (java::fr_assign(board_layer_arr[i], new board::Layer(curr_layer->name, curr_layer->is_signal)));
    }
    board::LayerStructure* board_layer_structure = java::narrow<board::LayerStructure*>(new board::LayerStructure(board_layer_arr));
    (java::fr_assign(p_par->layer_structure, new designformats::specctra::LayerStructure(p_board_construction_info->layer_info)));
    int32_t scale_factor = java::fr_num(java::lang::Math::max(p_par->resolution, 1));
    double max_coor = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(max_coor, java::lang::Math::max(max_coor, java::lang::Math::abs((bounding_box->coor[i] * p_par->resolution)))));
    }
    if (java::fr_eq(max_coor, 0)) {
        (java::fr_assign(p_par->board_outline_ok, false));
        return java::fr_num(false);
    }
    while ((java::fr_cmp((5 * max_coor), geometry::planar::Limits::CRIT_INT) >= 0)) {
            (scale_factor /= 10);
            (max_coor /= 10);
        }
    (java::fr_assign(p_par->coordinate_transform, new designformats::specctra::CoordinateTransform(scale_factor, 0, 0)));
    geometry::planar::IntBox* bounds = java::narrow<geometry::planar::IntBox*>(java::narrow<geometry::planar::IntBox*>(bounding_box->transform_to_board(java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform))));
    (java::fr_assign(bounds, bounds->offset(java::fr_num(1000))));
    java::util::Collection<geometry::planar::PolylineShape*>* board_outline_shapes = java::narrow<java::util::Collection<geometry::planar::PolylineShape*>*>(new java::util::LinkedList<geometry::planar::PolylineShape*>());
    for (auto* fr_fe_curr_shape : java::iterate(p_board_construction_info->outline_shapes)) {
        designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(fr_fe_curr_shape);
{
        if ((java::narrow<designformats::specctra::PolygonPath*>(curr_shape) != nullptr)) {
            designformats::specctra::PolygonPath* curr_path = java::narrow<designformats::specctra::PolygonPath*>(java::narrow<designformats::specctra::PolygonPath*>(curr_shape));
            if ((!java::fr_eq(curr_path->width, 0))) {
                (java::fr_assign(curr_shape, new designformats::specctra::PolygonPath(curr_path->layer, 0, curr_path->coordinate_arr)));
            }
        }
        geometry::planar::PolylineShape* curr_board_shape = java::narrow<geometry::planar::PolylineShape*>(java::narrow<geometry::planar::PolylineShape*>(curr_shape->transform_to_board(java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform))));
        if ((java::fr_cmp(curr_board_shape->dimension(), 0) > 0)) {
            board_outline_shapes->add(curr_board_shape);
        }
    }
    }
    if (board_outline_shapes->isEmpty()) {
        geometry::planar::PolylineShape* curr_board_shape = java::narrow<geometry::planar::PolylineShape*>(java::narrow<geometry::planar::PolylineShape*>(p_board_construction_info->bounding_shape->transform_to_board(java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform))));
        board_outline_shapes->add(curr_board_shape);
    }
    java::util::Collection<geometry::planar::PolylineShape*>* hole_shapes = java::narrow<java::util::Collection<geometry::planar::PolylineShape*>*>(this->separate_holes(board_outline_shapes));
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(rules::ClearanceMatrix::get_default_instance(board_layer_structure, 0));
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(new rules::BoardRules(board_layer_structure, clearance_matrix));
    board::Communication_SpecctraParserInfo* specctra_parser_info = java::narrow<board::Communication_SpecctraParserInfo*>(new board::Communication_SpecctraParserInfo(p_par->string_quote, p_par->host_cad, p_par->host_version, p_par->constants, p_par->write_resolution, p_par->dsn_file_generated_by_host));
    board::Communication* board_communication = java::narrow<board::Communication*>(new board::Communication(p_par->unit, p_par->resolution, specctra_parser_info, p_par->coordinate_transform, p_par->item_id_no_generator, p_par->observers));
    java::Array<geometry::planar::PolylineShape*> outline_shape_arr = java::Array<geometry::planar::PolylineShape*>(board_outline_shapes->size());
    java::util::Iterator<geometry::planar::PolylineShape*>* it2 = java::narrow<java::util::Iterator<geometry::planar::PolylineShape*>*>(board_outline_shapes->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, outline_shape_arr.length) < 0); ++i) {
        (java::fr_assign(outline_shape_arr[i], java::narrow<geometry::planar::PolylineShape*>(it2->next())));
    }
    this->update_board_rules(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par), java::narrow<designformats::specctra::Structure_BoardConstructionInfo*>(p_board_construction_info), java::narrow<rules::BoardRules*>(board_rules));
    board_rules->set_trace_angle_restriction(java::narrow<board::AngleRestriction*>(p_par->snap_angle));
    p_par->board_handling->create_board(java::narrow<geometry::planar::IntBox*>(bounds), java::narrow<board::LayerStructure*>(board_layer_structure), outline_shape_arr, p_board_construction_info->outline_clearance_class_name, java::narrow<rules::BoardRules*>(board_rules), java::narrow<board::Communication*>(board_communication), java::narrow<board::TestLevel*>(p_par->test_level));
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board());
    for (auto* fr_fe_curr_outline_hole : java::iterate(hole_shapes)) {
        geometry::planar::PolylineShape* curr_outline_hole = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_outline_hole);
{
        for (int32_t i = 0; (java::fr_cmp(i, board_layer_structure->arr.length) < 0); ++i) {
            board->insert_obstacle(java::narrow<geometry::planar::Area*>(curr_outline_hole), java::fr_num(i), java::fr_num(0), java::narrow<board::FixedState*>(board::FixedState::SYSTEM_FIXED));
        }
    }
    }
    return java::fr_num(true);
}

void Structure::insert_missing_power_planes(java::util::Collection<designformats::specctra::Layer*>* p_layer_info, designformats::specctra::NetList* p_netlist, board::BasicBoard* p_board) {
    java::util::Collection<board::ConductionArea*>* conduction_areas = java::narrow<java::util::Collection<board::ConductionArea*>*>(p_board->get_conduction_areas());
    for (auto* fr_fe_curr_layer : java::iterate(p_layer_info)) {
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(fr_fe_curr_layer);
{
        if (curr_layer->is_signal) {
            continue;
        }
        bool conduction_area_found = java::fr_num(false);
        for (auto* fr_fe_curr_conduction_area : java::iterate(conduction_areas)) {
            board::ConductionArea* curr_conduction_area = java::narrow<board::ConductionArea*>(fr_fe_curr_conduction_area);
{
            if (java::fr_eq(curr_conduction_area->get_layer(), curr_layer->no)) {
                (java::fr_assign(conduction_area_found, true));
                break;
            }
        }
        }
        if ((!conduction_area_found && !curr_layer->net_names->isEmpty())) {
            QString curr_net_name = curr_layer->net_names->iterator()->next();
            designformats::specctra::Net_Id* curr_net_id = java::narrow<designformats::specctra::Net_Id*>(new designformats::specctra::Net_Id(curr_net_name, 1));
            if (!p_netlist->contains(java::narrow<designformats::specctra::Net_Id*>(curr_net_id))) {
                designformats::specctra::Net* new_net = java::narrow<designformats::specctra::Net*>(p_netlist->add_net(java::narrow<designformats::specctra::Net_Id*>(curr_net_id)));
                if ((!java::fr_eq(new_net, nullptr))) {
                    p_board->rules->nets->add(new_net->id->name, java::fr_num(new_net->id->subnet_number), java::fr_num(true));
                }
            }
            rules::Net* curr_net = java::narrow<rules::Net*>(p_board->rules->nets->get(curr_net_id->name, java::fr_num(curr_net_id->subnet_number)));
{
                if (java::fr_eq(curr_net, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6d\x69\x73\x73\x69\x6e\x67\x5f\x70\x6f\x77\x65\x72\x5f\x70\x6c\x61\x6e\x65\x73\x3a\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 52));
                    continue;
                }
            }
            java::Array<int32_t> net_numbers = java::Array<int32_t>(1);
            (java::fr_assign(net_numbers[0], curr_net->net_number));
            p_board->insert_conduction_area(java::narrow<geometry::planar::Area*>(p_board->bounding_box), java::fr_num(curr_layer->no), net_numbers, java::fr_num(rules::BoardRules::clearance_class_none()), java::fr_num(false), java::narrow<board::FixedState*>(board::FixedState::SYSTEM_FIXED));
        }
    }
    }
}

java::util::Collection<geometry::planar::PolylineShape*>* Structure::separate_holes(java::util::Collection<geometry::planar::PolylineShape*>* p_outline_shapes) {
    java::Array<designformats::specctra::Structure_OutlineShape*> shape_arr = java::Array<designformats::specctra::Structure_OutlineShape*>(p_outline_shapes->size());
    java::util::Iterator<geometry::planar::PolylineShape*>* it = java::narrow<java::util::Iterator<geometry::planar::PolylineShape*>*>(p_outline_shapes->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, shape_arr.length) < 0); ++i) {
        (java::fr_assign(shape_arr[i], new designformats::specctra::Structure_OutlineShape(java::narrow<geometry::planar::PolylineShape*>(it->next()))));
    }
    for (int32_t i = 0; (java::fr_cmp(i, shape_arr.length) < 0); ++i) {
        designformats::specctra::Structure_OutlineShape* curr_shape = java::narrow<designformats::specctra::Structure_OutlineShape*>(shape_arr[i]);
        for (int32_t j = 0; (java::fr_cmp(j, shape_arr.length) < 0); ++j) {
            designformats::specctra::Structure_OutlineShape* other_shape = java::narrow<designformats::specctra::Structure_OutlineShape*>(shape_arr[j]);
            if ((java::fr_eq(i, j) || other_shape->is_hole)) {
                continue;
            }
            if (!other_shape->bounding_box->contains(java::narrow<geometry::planar::RegularTileShape*>(curr_shape->bounding_box))) {
                continue;
            }
            (java::fr_assign(curr_shape->is_hole, other_shape->contains_all_corners(java::narrow<designformats::specctra::Structure_OutlineShape*>(curr_shape))));
        }
    }
    java::util::Collection<geometry::planar::PolylineShape*>* hole_list = java::narrow<java::util::Collection<geometry::planar::PolylineShape*>*>(new java::util::LinkedList<geometry::planar::PolylineShape*>());
    for (int32_t i = 0; (java::fr_cmp(i, shape_arr.length) < 0); ++i) {
        if (shape_arr[i]->is_hole) {
            p_outline_shapes->remove(shape_arr[i]->shape);
            hole_list->add(shape_arr[i]->shape);
        }
    }
    return java::narrow<java::util::Collection<geometry::planar::PolylineShape*>*>(hole_list);
}

void Structure::update_board_rules(designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_BoardConstructionInfo* p_board_construction_info, rules::BoardRules* p_board_rules) {
    bool smd_to_turn_gap_found = java::fr_num(false);
    java::util::Iterator<designformats::specctra::Rule*>* it = java::narrow<java::util::Iterator<designformats::specctra::Rule*>*>(p_board_construction_info->default_rules->iterator());
    while (it->hasNext()) {
            designformats::specctra::Rule* curr_ob = java::narrow<designformats::specctra::Rule*>(java::narrow<designformats::specctra::Rule*>(it->next()));
            if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_ob) != nullptr)) {
                designformats::specctra::Rule_ClearanceRule* curr_rule = java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_ob));
                if (Structure::set_clearance_rule(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule), java::fr_num(-1), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform), java::narrow<rules::BoardRules*>(p_board_rules), p_par->string_quote)) {
                    (java::fr_assign(smd_to_turn_gap_found, true));
                }
            }
        }
    (java::fr_assign(it, p_board_construction_info->default_rules->iterator()));
    while (it->hasNext()) {
            java::lang::Object* curr_ob = java::narrow<java::lang::Object*>(java::narrow<designformats::specctra::Rule*>(it->next()));
            if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob) != nullptr)) {
                double wire_width = java::fr_num(java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob)->value);
                int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round((p_par->coordinate_transform->dsn_to_board(wire_width) / 2))));
                p_board_rules->set_default_trace_half_widths(java::fr_num(trace_halfwidth));
            }
        }
    java::util::Iterator<designformats::specctra::Structure_LayerRule*>* it3 = java::narrow<java::util::Iterator<designformats::specctra::Structure_LayerRule*>*>(p_board_construction_info->layer_dependent_rules->iterator());
    while (it3->hasNext()) {
            designformats::specctra::Structure_LayerRule* layer_rule = java::narrow<designformats::specctra::Structure_LayerRule*>(java::narrow<designformats::specctra::Structure_LayerRule*>(it3->next()));
            int32_t layer_no = java::fr_num(p_par->layer_structure->get_no(layer_rule->layer_name));
            if ((java::fr_cmp(layer_no, 0) < 0)) {
                continue;
            }
            java::util::Iterator<designformats::specctra::Rule*>* it2 = java::narrow<java::util::Iterator<designformats::specctra::Rule*>*>(layer_rule->rule->iterator());
            while (it2->hasNext()) {
                    designformats::specctra::Rule* curr_ob = java::narrow<designformats::specctra::Rule*>(java::narrow<designformats::specctra::Rule*>(it2->next()));
                    if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob) != nullptr)) {
                        double wire_width = java::fr_num(java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob)->value);
                        int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round((p_par->coordinate_transform->dsn_to_board(wire_width) / 2))));
                        p_board_rules->set_default_trace_half_width(java::fr_num(layer_no), java::fr_num(trace_halfwidth));
                    } else                     if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_ob) != nullptr)) {
                        designformats::specctra::Rule_ClearanceRule* curr_rule = java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_ob));
                        Structure::set_clearance_rule(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule), java::fr_num(layer_no), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform), java::narrow<rules::BoardRules*>(p_board_rules), p_par->string_quote);
                    }
                }
        }
    if (!smd_to_turn_gap_found) {
        p_board_rules->set_pin_edge_to_turn_dist(java::fr_num(p_board_rules->get_min_trace_half_width()));
    }
}

bool Structure::set_clearance_rule(designformats::specctra::Rule_ClearanceRule* p_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform, rules::BoardRules* p_board_rules, QString p_string_quote) {
    bool result = java::fr_num(false);
    int32_t curr_clearance = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(p_rule->value))));
    if (p_rule->clearance_class_pairs->isEmpty()) {
        if ((java::fr_cmp(p_layer_no, 0) < 0)) {
            p_board_rules->clearance_matrix->set_default_value(java::fr_num(curr_clearance));
        } else {
            p_board_rules->clearance_matrix->set_default_value(java::fr_num(p_layer_no), java::fr_num(curr_clearance));
        }
        return java::fr_num(result);
    }
    if (Structure::contains_wire_clearance_pair(p_rule->clearance_class_pairs)) {
        Structure::create_default_clearance_classes(java::narrow<rules::BoardRules*>(p_board_rules));
    }
    java::util::Iterator<QString>* it = java::narrow<java::util::Iterator<QString>*>(p_rule->clearance_class_pairs->iterator());
    while (it->hasNext()) {
            QString curr_string = it->next();
            if ((curr_string.compare(QString::fromUtf8("\x73\x6d\x64\x5f\x74\x6f\x5f\x74\x75\x72\x6e\x5f\x67\x61\x70", 15), Qt::CaseInsensitive) == 0)) {
                p_board_rules->set_pin_edge_to_turn_dist(java::fr_num(curr_clearance));
                (java::fr_assign(result, true));
                continue;
            }
            java::Array<QString> curr_pair;
            if (curr_string.startsWith(p_string_quote)) {
                (java::fr_assign(curr_string, curr_string.mid(p_string_quote.length())));
                (java::fr_assign(curr_pair, java::lang::str_split(curr_string, p_string_quote, 2)));
                if (((!java::fr_eq(curr_pair.length, 2)) || !curr_pair[1].startsWith(QString::fromUtf8("\x5f", 1)))) {
                    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x73\x65\x74\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x27\x5f\x27\x20\x65\x78\x70\x72\x63\x74\x65\x64", 42));
                    continue;
                }
                (java::fr_assign(curr_pair[1], curr_pair[1].mid(1)));
            } else {
                (java::fr_assign(curr_pair, java::lang::str_split(curr_string, QString::fromUtf8("\x5f", 1), 2)));
                if ((!java::fr_eq(curr_pair.length, 2))) {
                    continue;
                }
            }
            if ((curr_pair[1].startsWith(p_string_quote) && curr_pair[1].endsWith(p_string_quote))) {
                (java::fr_assign(curr_pair[1], curr_pair[1].mid(1, ((curr_pair[1].length() - 1))-(1))));
            } else {
                java::Array<QString> tmp_pair = java::lang::str_split(curr_pair[1], QString::fromUtf8("\x5f", 1), 2);
                if ((!java::fr_eq(tmp_pair.length, 1))) {
                    continue;
                }
            }
            int32_t first_class_no;
            if (((curr_pair[0]) == (QString::fromUtf8("\x77\x69\x72\x65", 4)))) {
                (java::fr_assign(first_class_no, 1));
            } else {
                (java::fr_assign(first_class_no, p_board_rules->clearance_matrix->get_no(curr_pair[0])));
            }
            if ((java::fr_cmp(first_class_no, 0) < 0)) {
                (java::fr_assign(first_class_no, Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), curr_pair[0])));
            }
            int32_t second_class_no;
            if (((curr_pair[1]) == (QString::fromUtf8("\x77\x69\x72\x65", 4)))) {
                (java::fr_assign(second_class_no, 1));
            } else {
                (java::fr_assign(second_class_no, p_board_rules->clearance_matrix->get_no(curr_pair[1])));
            }
            if ((java::fr_cmp(second_class_no, 0) < 0)) {
                (java::fr_assign(second_class_no, Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), curr_pair[1])));
            }
            if ((java::fr_cmp(p_layer_no, 0) < 0)) {
                p_board_rules->clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(curr_clearance));
                p_board_rules->clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(curr_clearance));
            } else {
                p_board_rules->clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
                p_board_rules->clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
            }
        }
    return java::fr_num(result);
}

bool Structure::contains_wire_clearance_pair(java::util::Collection<QString>* p_clearance_pairs) {
    for (auto fr_fe_curr_pair : java::iterate(p_clearance_pairs)) {
        QString curr_pair = java::narrow<QString>(fr_fe_curr_pair);
{
        if ((curr_pair.startsWith(QString::fromUtf8("\x77\x69\x72\x65\x5f", 5)) || curr_pair.endsWith(QString::fromUtf8("\x5f\x77\x69\x72\x65", 5)))) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

void Structure::create_default_clearance_classes(rules::BoardRules* p_board_rules) {
    Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), QString::fromUtf8("\x76\x69\x61", 3));
    Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), QString::fromUtf8("\x73\x6d\x64", 3));
    Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), QString::fromUtf8("\x70\x69\x6e", 3));
    Structure::append_clearance_class(java::narrow<rules::BoardRules*>(p_board_rules), QString::fromUtf8("\x61\x72\x65\x61", 4));
}

int32_t Structure::append_clearance_class(rules::BoardRules* p_board_rules, QString p_name) {
    p_board_rules->clearance_matrix->append_class(p_name);
    int32_t result = java::fr_num(p_board_rules->clearance_matrix->get_no(p_name));
    rules::NetClass* default_net_class = java::narrow<rules::NetClass*>(p_board_rules->get_default_net_class());
    if (((p_name) == (QString::fromUtf8("\x76\x69\x61", 3)))) {
        default_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA), java::fr_num(result));
    } else     if (((p_name) == (QString::fromUtf8("\x70\x69\x6e", 3)))) {
        default_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::PIN), java::fr_num(result));
    } else     if (((p_name) == (QString::fromUtf8("\x73\x6d\x64", 3)))) {
        default_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::SMD), java::fr_num(result));
    } else     if (((p_name) == (QString::fromUtf8("\x61\x72\x65\x61", 4)))) {
        default_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA), java::fr_num(result));
    }
    return java::fr_num(result);
}

bool Structure::clearance_equals(rules::ClearanceMatrix* p_cl_matrix, int32_t p_layer_1, int32_t p_layer_2) {
    if (java::fr_eq(p_layer_1, p_layer_2)) {
        return java::fr_num(true);
    }
    for (int32_t i = 1; (java::fr_cmp(i, p_cl_matrix->get_class_count()) < 0); ++i) {
        for (int32_t j = i; (java::fr_cmp(j, p_cl_matrix->get_class_count()) < 0); ++j) {
            if ((!java::fr_eq(p_cl_matrix->value(java::fr_num(i), java::fr_num(j), java::fr_num(p_layer_1)), p_cl_matrix->value(java::fr_num(i), java::fr_num(j), java::fr_num(p_layer_2))))) {
                return java::fr_num(false);
            }
        }
    }
    return java::fr_num(true);
}

bool Structure::insert_keepout(designformats::specctra::Shape_ReadAreaScopeResult* p_area, designformats::specctra::ReadScopeParameter* p_par, designformats::specctra::Structure_KeepoutType* p_keepout_type, board::FixedState* p_fixed_state) {
    geometry::planar::Area* keepout_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board(p_area->shape_list, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
    if ((java::fr_cmp(keepout_area->dimension(), 2) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6b\x65\x65\x70\x6f\x75\x74\x3a\x20\x6b\x65\x65\x70\x6f\x75\x74\x20\x69\x73\x20\x6e\x6f\x74\x20\x61\x6e\x20\x61\x72\x65\x61", 48));
        return java::fr_num(true);
    }
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board());
    if (java::fr_eq(board, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6b\x65\x65\x70\x6f\x75\x74\x3a\x20\x62\x6f\x61\x72\x64\x20\x6e\x6f\x74\x20\x69\x6e\x69\x74\x69\x61\x6c\x69\x7a\x65\x64", 47));
        return java::fr_num(false);
    }
    designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Shape*>(p_area->shape_list->iterator()->next())->layer);
    if (java::fr_eq(curr_layer, designformats::specctra::Layer::SIGNAL)) {
        for (int32_t i = 0; (java::fr_cmp(i, board->get_layer_count()) < 0); ++i) {
            if (p_par->layer_structure->arr[i]->is_signal) {
                Structure::insert_keepout(java::narrow<board::BasicBoard*>(board), java::narrow<geometry::planar::Area*>(keepout_area), java::fr_num(i), p_area->clearance_class_name, java::narrow<designformats::specctra::Structure_KeepoutType*>(p_keepout_type), java::narrow<board::FixedState*>(p_fixed_state));
            }
        }
    } else     if ((java::fr_cmp(curr_layer->no, 0) >= 0)) {
        Structure::insert_keepout(java::narrow<board::BasicBoard*>(board), java::narrow<geometry::planar::Area*>(keepout_area), java::fr_num(curr_layer->no), p_area->clearance_class_name, java::narrow<designformats::specctra::Structure_KeepoutType*>(p_keepout_type), java::narrow<board::FixedState*>(p_fixed_state));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6b\x65\x65\x70\x6f\x75\x74\x3a\x20\x75\x6e\x6b\x6e\x6f\x77\x6e\x20\x6c\x61\x79\x65\x72\x20\x6e\x61\x6d\x65", 44));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

void Structure::insert_keepout(board::BasicBoard* p_board, geometry::planar::Area* p_area, int32_t p_layer, QString p_clearance_class_name, designformats::specctra::Structure_KeepoutType* p_keepout_type, board::FixedState* p_fixed_state) {
    int32_t clearance_class_no;
    if (java::fr_eq(p_clearance_class_name, nullptr)) {
        (java::fr_assign(clearance_class_no, p_board->rules->get_default_net_class()->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA))));
    } else {
        (java::fr_assign(clearance_class_no, p_board->rules->clearance_matrix->get_no(p_clearance_class_name)));
        if ((java::fr_cmp(clearance_class_no, 0) < 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x4b\x65\x65\x70\x6f\x75\x74\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6c\x65\x65\x70\x6f\x75\x74\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 49));
            (java::fr_assign(clearance_class_no, rules::BoardRules::clearance_class_none()));
        }
    }
    if (java::fr_eq(p_keepout_type, designformats::specctra::Structure_KeepoutType::via_keepout)) {
        p_board->insert_via_obstacle(java::narrow<geometry::planar::Area*>(p_area), java::fr_num(p_layer), java::fr_num(clearance_class_no), java::narrow<board::FixedState*>(p_fixed_state));
    } else     if (java::fr_eq(p_keepout_type, designformats::specctra::Structure_KeepoutType::place_keepout)) {
        p_board->insert_component_obstacle(java::narrow<geometry::planar::Area*>(p_area), java::fr_num(p_layer), java::fr_num(clearance_class_no), java::narrow<board::FixedState*>(p_fixed_state));
    } else {
        p_board->insert_obstacle(java::narrow<geometry::planar::Area*>(p_area), java::fr_num(p_layer), java::fr_num(clearance_class_no), java::narrow<board::FixedState*>(p_fixed_state));
    }
}

Structure_KeepoutType::Structure_KeepoutType(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

designformats::specctra::Structure_KeepoutType* Structure_KeepoutType::keepout = new Structure_KeepoutType(QString::fromUtf8("keepout"), 0);

designformats::specctra::Structure_KeepoutType* Structure_KeepoutType::via_keepout = new Structure_KeepoutType(QString::fromUtf8("via_keepout"), 1);

designformats::specctra::Structure_KeepoutType* Structure_KeepoutType::place_keepout = new Structure_KeepoutType(QString::fromUtf8("place_keepout"), 2);

java::Array<designformats::specctra::Structure_KeepoutType*> Structure_KeepoutType::values() {
    java::Array<designformats::specctra::Structure_KeepoutType*> a(3);
    a[0] = keepout;
    a[1] = via_keepout;
    a[2] = place_keepout;
    return a;
}

Structure_BoardConstructionInfo::Structure_BoardConstructionInfo() {
    this->layer_info = new java::util::LinkedList<designformats::specctra::Layer*>();
    this->outline_shapes = new java::util::LinkedList<designformats::specctra::Shape*>();
    this->outline_clearance_class_name = nullptr;
    this->found_layer_count = 0;
    this->default_rules = new java::util::LinkedList<designformats::specctra::Rule*>();
    this->layer_dependent_rules = new java::util::LinkedList<designformats::specctra::Structure_LayerRule*>();
}

Structure_LayerRule::Structure_LayerRule(QString p_layer_name, java::util::Collection<designformats::specctra::Rule*>* p_rule) {
    (java::fr_assign(this->layer_name, p_layer_name));
    (java::fr_assign(this->rule, p_rule));
}

Structure_OutlineShape::Structure_OutlineShape(geometry::planar::PolylineShape* p_shape) {
    (java::fr_assign(this->shape, p_shape));
    (java::fr_assign(this->bounding_box, p_shape->bounding_box()));
    (java::fr_assign(this->convex_shapes, p_shape->split_to_convex()));
    (java::fr_assign(this->is_hole, false));
}

bool Structure_OutlineShape::contains_all_corners(designformats::specctra::Structure_OutlineShape* p_other_shape) {
    if (java::fr_eq(this->convex_shapes, nullptr)) {
        return java::fr_num(false);
    }
    int32_t corner_count = java::fr_num(p_other_shape->shape->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(p_other_shape->shape->corner(java::fr_num(i)));
        bool is_contained = java::fr_num(false);
        for (int32_t j = 0; (java::fr_cmp(j, this->convex_shapes.length) < 0); ++j) {
            if (this->convex_shapes[j]->contains(curr_corner)) {
                (java::fr_assign(is_contained, true));
                break;
            }
        }
        if (!is_contained) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}
}}
