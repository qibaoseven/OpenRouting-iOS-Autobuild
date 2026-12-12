#include "designformats/specctra/Component.h"
#include "designformats/specctra/fr_package.h"
#include "board/BasicBoard.h"
#include "board/Component.h"
#include "board/ObstacleArea.h"
#include "board/Pin.h"
#include "board/Item.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/UndoableObjects.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Package.h"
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
Component::Component() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74", 9)) {

}

bool Component::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    try {
    designformats::specctra::ComponentPlacement* component_placement = java::narrow<designformats::specctra::ComponentPlacement*>(designformats::specctra::Component::read_scope(p_par->scanner));
    if (java::fr_eq(component_placement, nullptr)) {
        return java::fr_num(false);
    }
    p_par->placement_list->add(component_placement);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

designformats::specctra::ComponentPlacement* Component::read_scope(designformats::specctra::Scanner* p_scanner) {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x61\x6d\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 45));
        return nullptr;
    }
    QString name = java::as_string(next_token);
    designformats::specctra::ComponentPlacement* component_placement = java::narrow<designformats::specctra::ComponentPlacement*>(new designformats::specctra::ComponentPlacement(name));
    java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    while ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            if ((java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET) && java::fr_eq(next_token, designformats::specctra::Keyword::PLACE))) {
                designformats::specctra::ComponentPlacement_ComponentLocation* next_location = java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(Component::read_place_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if ((!java::fr_eq(next_location, nullptr))) {
                    component_placement->locations->add(next_location);
                }
            }
            (java::fr_assign(prev_token, next_token));
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
    return java::narrow<designformats::specctra::ComponentPlacement*>(component_placement);
}

void Component::write_scope(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x6c\x61\x63\x65\x20", 6));
    p_par->file->new_line();
    p_par->identifier_type->write(p_component->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    if (p_component->is_placed()) {
        java::Array<double> coor = p_par->coordinate_transform->board_to_dsn(p_component->get_location()->to_float());
        for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
            p_par->file->write(QString::fromUtf8("\x20", 1));
            p_par->file->write(java::lang::Double::toString(coor[i]));
        }
        if (p_component->placed_on_front()) {
            p_par->file->write(QString::fromUtf8("\x20\x66\x72\x6f\x6e\x74\x20", 7));
        } else {
            p_par->file->write(QString::fromUtf8("\x20\x62\x61\x63\x6b\x20", 6));
        }
        int32_t rotation = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_component->get_rotation_in_degree())));
        p_par->file->write(java::lang::Integer::toString(rotation));
    }
    if (p_component->position_fixed) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x20\x28\x6c\x6f\x63\x6b\x5f\x74\x79\x70\x65\x20\x70\x6f\x73\x69\x74\x69\x6f\x6e\x29", 21));
    }
    int32_t pin_count = java::fr_num(p_component->get_package()->pin_count());
    for (int32_t i = 0; (java::fr_cmp(i, pin_count) < 0); ++i) {
        Component::write_pin_info(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Component*>(p_component), java::fr_num(i));
    }
    Component::write_keepout_infos(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Component*>(p_component));
    p_par->file->end_scope();
}

void Component::write_pin_info(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component, int32_t p_pin_no) {
    if (!p_component->is_placed()) {
        return;
    }
    library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(p_component->get_package()->get_pin(java::fr_num(p_pin_no)));
    if (java::fr_eq(package_pin, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x77\x72\x69\x74\x65\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x70\x61\x63\x6b\x61\x67\x65\x20\x70\x69\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
        return;
    }
    board::Pin* component_pin = java::narrow<board::Pin*>(p_par->board->get_pin(java::fr_num(p_component->no), java::fr_num(p_pin_no)));
    if (java::fr_eq(component_pin, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x77\x72\x69\x74\x65\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x70\x69\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 49));
        return;
    }
    QString cl_class_name = p_par->board->rules->clearance_matrix->get_name(java::fr_num(component_pin->clearance_class_no()));
    if (java::fr_eq(cl_class_name, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x77\x72\x69\x74\x65\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x20\x6e\x61\x6d\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 57));
        return;
    }
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x70\x69\x6e\x20", 5));
    p_par->identifier_type->write(package_pin->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    p_par->file->write(QString::fromUtf8("\x20\x28\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x20", 18));
    p_par->identifier_type->write(cl_class_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    p_par->file->write(QString::fromUtf8("\x29\x29", 2));
}

void Component::write_keepout_infos(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component) {
    if (!p_component->is_placed()) {
        return;
    }
    java::Array<library::Package_Keepout*> curr_keepout_arr;
    QString keepout_type;
    for (int32_t j = 0; (java::fr_cmp(j, 3) < 0); ++j) {
        if (java::fr_eq(j, 0)) {
            (java::fr_assign(curr_keepout_arr, p_component->get_package()->keepout_arr));
            (java::fr_assign(keepout_type, QString::fromUtf8("\x28\x6b\x65\x65\x70\x6f\x75\x74\x20", 9)));
        } else         if (java::fr_eq(j, 1)) {
            (java::fr_assign(curr_keepout_arr, p_component->get_package()->via_keepout_arr));
            (java::fr_assign(keepout_type, QString::fromUtf8("\x28\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74\x20", 13)));
        } else {
            (java::fr_assign(curr_keepout_arr, p_component->get_package()->place_keepout_arr));
            (java::fr_assign(keepout_type, QString::fromUtf8("\x28\x70\x6c\x61\x63\x65\x5f\x6b\x65\x65\x70\x6f\x75\x74\x20", 15)));
        }
        for (int32_t i = 0; (java::fr_cmp(i, curr_keepout_arr.length) < 0); ++i) {
            library::Package_Keepout* curr_keepout = java::narrow<library::Package_Keepout*>(curr_keepout_arr[i]);
            board::ObstacleArea* curr_obstacle_area = java::narrow<board::ObstacleArea*>(Component::get_keepout(java::narrow<board::BasicBoard*>(p_par->board), java::fr_num(p_component->no), curr_keepout->name));
            if ((java::fr_eq(curr_obstacle_area, nullptr) || java::fr_eq(curr_obstacle_area->clearance_class_no(), 0))) {
                continue;
            }
            QString cl_class_name = p_par->board->rules->clearance_matrix->get_name(java::fr_num(curr_obstacle_area->clearance_class_no()));
            if (java::fr_eq(cl_class_name, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x77\x72\x69\x74\x65\x5f\x6b\x65\x65\x70\x6f\x75\x74\x5f\x69\x6e\x66\x6f\x73\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x61\x6d\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 61));
                return;
            }
            p_par->file->new_line();
            p_par->file->write(keepout_type);
            p_par->identifier_type->write(curr_keepout->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            p_par->file->write(QString::fromUtf8("\x20\x28\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x20", 18));
            p_par->identifier_type->write(cl_class_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            p_par->file->write(QString::fromUtf8("\x29\x29", 2));
        }
    }
}

board::ObstacleArea* Component::get_keepout(board::BasicBoard* p_board, int32_t p_component_no, QString p_name) {
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(p_board->item_list->start_read_object());
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(p_board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::fr_eq(curr_item->get_component_no(), p_component_no) && (java::narrow<board::ObstacleArea*>(curr_item) != nullptr))) {
            board::ObstacleArea* curr_area = java::narrow<board::ObstacleArea*>(java::narrow<board::ObstacleArea*>(curr_item));
            if (((!java::fr_eq(curr_area->name, nullptr)) && ((curr_area->name) == (p_name)))) {
                return java::narrow<board::ObstacleArea*>(curr_area);
            }
        }
    }
    return nullptr;
}

designformats::specctra::ComponentPlacement_ComponentLocation* Component::read_place_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* pin_infos = java::narrow<java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>*>(new java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>());
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* keepout_infos = java::narrow<java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>*>(new java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>());
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* via_keepout_infos = java::narrow<java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>*>(new java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>());
    java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* place_keepout_infos = java::narrow<java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>*>(new java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>());
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    QString name = java::as_string(next_token);
    java::Array<double> location = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else         if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            return java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(new designformats::specctra::ComponentPlacement_ComponentLocation(name, nullptr, true, 0, false, pin_infos, keepout_infos, via_keepout_infos, place_keepout_infos));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x20\x65\x78\x70\x65\x63\x74\x65\x64", 44));
            return nullptr;
        }
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    bool is_front = java::fr_num(true);
    if (java::fr_eq(next_token, designformats::specctra::Keyword::BACK)) {
        (java::fr_assign(is_front, false));
    } else     if ((!java::fr_eq(next_token, designformats::specctra::Keyword::FRONT))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x4b\x65\x79\x77\x6f\x72\x64\x2e\x46\x52\x4f\x4e\x54\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
    }
    double rotation;
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(rotation, java::narrow<java::lang::Double*>(next_token)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(rotation, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    bool position_fixed = java::fr_num(false);
    (java::fr_assign(next_token, p_scanner->next_token()));
    while (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::LOCK_TYPE)) {
                (java::fr_assign(position_fixed, Component::read_lock_type(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PIN)) {
                designformats::specctra::ComponentPlacement_ItemClearanceInfo* curr_pin_info = java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(Component::read_item_clearance_info(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(curr_pin_info, nullptr)) {
                    return nullptr;
                }
                pin_infos->put(curr_pin_info->name, curr_pin_info);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::KEEPOUT)) {
                designformats::specctra::ComponentPlacement_ItemClearanceInfo* curr_keepout_info = java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(Component::read_item_clearance_info(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(curr_keepout_info, nullptr)) {
                    return nullptr;
                }
                keepout_infos->put(curr_keepout_info->name, curr_keepout_info);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_KEEPOUT)) {
                designformats::specctra::ComponentPlacement_ItemClearanceInfo* curr_keepout_info = java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(Component::read_item_clearance_info(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(curr_keepout_info, nullptr)) {
                    return nullptr;
                }
                via_keepout_infos->put(curr_keepout_info->name, curr_keepout_info);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLACE_KEEPOUT)) {
                designformats::specctra::ComponentPlacement_ItemClearanceInfo* curr_keepout_info = java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(Component::read_item_clearance_info(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(curr_keepout_info, nullptr)) {
                    return nullptr;
                }
                place_keepout_infos->put(curr_keepout_info->name, curr_keepout_info);
            } else {
                Component::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x29\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return nullptr;
    }
    designformats::specctra::ComponentPlacement_ComponentLocation* result = java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(new designformats::specctra::ComponentPlacement_ComponentLocation(name, location, is_front, rotation, position_fixed, pin_infos, keepout_infos, via_keepout_infos, place_keepout_infos));
    return java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

designformats::specctra::ComponentPlacement_ItemClearanceInfo* Component::read_item_clearance_info(designformats::specctra::Scanner* p_scanner) {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x69\x74\x65\x6d\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x69\x6e\x66\x6f\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 51));
        return nullptr;
    }
    QString name = java::as_string(next_token);
    QString cl_class_name = nullptr;
    (java::fr_assign(next_token, p_scanner->next_token()));
    while (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                (java::fr_assign(cl_class_name, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                Component::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x69\x74\x65\x6d\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x69\x6e\x66\x6f\x3a\x20\x29\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return nullptr;
    }
    if (java::fr_eq(cl_class_name, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x72\x65\x61\x64\x5f\x69\x74\x65\x6d\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x69\x6e\x66\x6f\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x61\x6d\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 66));
        return nullptr;
    }
    return java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(new designformats::specctra::ComponentPlacement_ItemClearanceInfo(name, cl_class_name));
}

bool Component::read_lock_type(designformats::specctra::Scanner* p_scanner) {
    bool result = java::fr_num(false);
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::POSITION)) {
            (java::fr_assign(result, true));
        }
    }
    return java::fr_num(result);
}
}}
