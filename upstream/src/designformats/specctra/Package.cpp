#include "designformats/specctra/Package.h"
#include "designformats/specctra/fr_package.h"
#include "board/Item.h"
#include "board/Component.h"
#include "board/Layer.h"
#include "board/Item.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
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
Package::Package(QString p_name, java::Array<designformats::specctra::Package_PinInfo*> p_pin_info_arr, java::util::Collection<designformats::specctra::Shape*>* p_outline, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_keepouts, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_via_keepouts, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_place_keepouts, bool p_is_front) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->pin_info_arr, p_pin_info_arr));
    (java::fr_assign(this->outline, p_outline));
    (java::fr_assign(this->keepouts, p_keepouts));
    (java::fr_assign(this->via_keepouts, p_via_keepouts));
    (java::fr_assign(this->place_keepouts, p_place_keepouts));
    (java::fr_assign(this->is_front, p_is_front));
}

designformats::specctra::Package* Package::read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    try {
    bool is_front = java::fr_num(true);
    java::util::Collection<designformats::specctra::Shape*>* outline = java::narrow<java::util::Collection<designformats::specctra::Shape*>*>(new java::util::LinkedList<designformats::specctra::Shape*>());
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* keepouts = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* via_keepouts = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* place_keepouts = java::narrow<java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>*>(new java::util::LinkedList<designformats::specctra::Shape_ReadAreaScopeResult*>());
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 35));
        return nullptr;
    }
    QString package_name = java::as_string(next_token);
    java::util::Collection<designformats::specctra::Package_PinInfo*>* pin_info_list = java::narrow<java::util::Collection<designformats::specctra::Package_PinInfo*>*>(new java::util::LinkedList<designformats::specctra::Package_PinInfo*>());
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 42));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::PIN)) {
                designformats::specctra::Package_PinInfo* next_pin = java::narrow<designformats::specctra::Package_PinInfo*>(Package::read_pin_info(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(next_pin, nullptr)) {
                    return nullptr;
                }
                pin_info_list->add(next_pin);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::SIDE)) {
                (java::fr_assign(is_front, Package::read_placement_side(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::OUTLINE)) {
                designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure)));
                if ((!java::fr_eq(curr_shape, nullptr))) {
                    outline->add(curr_shape);
                }
                (java::fr_assign(next_token, p_scanner->next_token()));
                if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x65\x64\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
                    return nullptr;
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::KEEPOUT)) {
                designformats::specctra::Shape_ReadAreaScopeResult* keepout_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::fr_num(false)));
                if ((!java::fr_eq(keepout_area, nullptr))) {
                    keepouts->add(keepout_area);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_KEEPOUT)) {
                designformats::specctra::Shape_ReadAreaScopeResult* keepout_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::fr_num(false)));
                if ((!java::fr_eq(keepout_area, nullptr))) {
                    via_keepouts->add(keepout_area);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLACE_KEEPOUT)) {
                designformats::specctra::Shape_ReadAreaScopeResult* keepout_area = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::fr_num(false)));
                if ((!java::fr_eq(keepout_area, nullptr))) {
                    place_keepouts->add(keepout_area);
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    java::Array<designformats::specctra::Package_PinInfo*> pin_info_arr = java::Array<designformats::specctra::Package_PinInfo*>(pin_info_list->size());
    java::util::Iterator<designformats::specctra::Package_PinInfo*>* it = java::narrow<java::util::Iterator<designformats::specctra::Package_PinInfo*>*>(pin_info_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, pin_info_arr.length) < 0); ++i) {
        (java::fr_assign(pin_info_arr[i], java::narrow<designformats::specctra::Package_PinInfo*>(it->next())));
    }
    return java::narrow<designformats::specctra::Package*>(new designformats::specctra::Package(package_name, pin_info_arr, outline, keepouts, via_keepouts, place_keepouts, is_front));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 42));
    java::lang::System::out.println(e);
    return nullptr;
    }
}

void Package::write_scope(designformats::specctra::WriteScopeParameter* p_par, library::Package* p_package) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x69\x6d\x61\x67\x65\x20", 6));
    p_par->identifier_type->write(p_package->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x73\x69\x64\x65\x20", 6));
    if (p_package->is_front) {
        p_par->file->write(QString::fromUtf8("\x66\x72\x6f\x6e\x74\x29", 6));
    } else {
        p_par->file->write(QString::fromUtf8("\x62\x61\x63\x6b\x29", 5));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_package->pin_count()) < 0); ++i) {
        library::Package_Pin* curr_pin = java::narrow<library::Package_Pin*>(p_package->get_pin(java::fr_num(i)));
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x70\x69\x6e\x20", 5));
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(p_par->board->library->padstacks->get(curr_pin->padstack_no));
        p_par->identifier_type->write(curr_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        p_par->file->write(QString::fromUtf8("\x20", 1));
        p_par->identifier_type->write(curr_pin->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        java::Array<double> rel_coor = p_par->coordinate_transform->board_to_dsn(curr_pin->relative_location);
        for (int32_t j = 0; (java::fr_cmp(j, rel_coor.length) < 0); ++j) {
            p_par->file->write(QString::fromUtf8("\x20", 1));
            p_par->file->write(java::lang::Double::toString(rel_coor[j]));
        }
        int32_t rotation = java::fr_num(static_cast<int32_t>(java::lang::Math::round(curr_pin->rotation_in_degree)));
        if ((!java::fr_eq(rotation, 0))) {
            p_par->file->write(QString::fromUtf8("\x28\x72\x6f\x74\x61\x74\x65\x20", 8));
            p_par->file->write(java::lang::Integer::toString(rotation));
            p_par->file->write(QString::fromUtf8("\x29", 1));
        }
        p_par->file->write(QString::fromUtf8("\x29", 1));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_package->keepout_arr.length) < 0); ++i) {
        Package::write_package_keepout(java::narrow<library::Package_Keepout*>(p_package->keepout_arr[i]), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(false));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_package->via_keepout_arr.length) < 0); ++i) {
        Package::write_package_keepout(java::narrow<library::Package_Keepout*>(p_package->via_keepout_arr[i]), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(true));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_package->outline.length) < 0); ++i) {
        p_par->file->start_scope();
        p_par->file->write(QString::fromUtf8("\x6f\x75\x74\x6c\x69\x6e\x65", 7));
        designformats::specctra::Shape* curr_outline = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn_rel(java::narrow<geometry::planar::Shape*>(p_package->outline[i]), java::narrow<designformats::specctra::Layer*>(designformats::specctra::Layer::SIGNAL)));
        curr_outline->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
        p_par->file->end_scope();
    }
    p_par->file->end_scope();
}

void Package::write_package_keepout(library::Package_Keepout* p_keepout, designformats::specctra::WriteScopeParameter* p_par, bool p_is_via_keepout) {
    designformats::specctra::Layer* keepout_layer = nullptr;
    if ((java::fr_cmp(p_keepout->layer, 0) >= 0)) {
        board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[p_keepout->layer]);
        (java::fr_assign(keepout_layer, new designformats::specctra::Layer(board_layer->name, p_keepout->layer, board_layer->is_signal)));
    } else {
        (java::fr_assign(keepout_layer, designformats::specctra::Layer::SIGNAL));
    }
    geometry::planar::Shape* boundary_shape = nullptr;
    java::Array<geometry::planar::Shape*> holes;
    if ((java::narrow<geometry::planar::Shape*>(p_keepout->area) != nullptr)) {
        (java::fr_assign(boundary_shape, java::narrow<geometry::planar::Shape*>(p_keepout->area)));
        (java::fr_assign(holes, java::Array<geometry::planar::Shape*>(0)));
    } else {
        (java::fr_assign(boundary_shape, p_keepout->area->get_border()));
        (java::fr_assign(holes, p_keepout->area->get_holes()));
    }
    p_par->file->start_scope();
    if (p_is_via_keepout) {
        p_par->file->write(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11));
    } else {
        p_par->file->write(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7));
    }
    designformats::specctra::Shape* dsn_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(boundary_shape), java::narrow<designformats::specctra::Layer*>(keepout_layer)));
    if ((!java::fr_eq(dsn_shape, nullptr))) {
        dsn_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    for (int32_t j = 0; (java::fr_cmp(j, holes.length) < 0); ++j) {
        designformats::specctra::Shape* dsn_hole = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(holes[j]), java::narrow<designformats::specctra::Layer*>(keepout_layer)));
        dsn_hole->write_hole_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    p_par->file->end_scope();
}

designformats::specctra::Package_PinInfo* Package::read_pin_info(designformats::specctra::Scanner* p_scanner) {
    try {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    QString padstack_name = nullptr;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::is_string(next_token)) {
        (java::fr_assign(padstack_name, java::as_string(next_token)));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(padstack_name, java::narrow<java::lang::Integer*>(next_token)->toString()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x6f\x72\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 49));
        return nullptr;
    }
    double rotation = java::fr_num(0);
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::ROTATE)) {
            (java::fr_assign(rotation, Package::read_rotation(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
        } else {
            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
        }
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        (java::fr_assign(next_token, p_scanner->next_token()));
    }
    QString pin_name = nullptr;
    if (java::is_string(next_token)) {
        (java::fr_assign(pin_name, java::as_string(next_token)));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(pin_name, java::narrow<java::lang::Integer*>(next_token)->toString()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x6f\x72\x20\x49\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 49));
        return nullptr;
    }
    java::Array<double> pin_coor = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(pin_coor[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(pin_coor[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return nullptr;
        }
    }
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 45));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::ROTATE)) {
                (java::fr_assign(rotation, Package::read_rotation(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    return java::narrow<designformats::specctra::Package_PinInfo*>(new designformats::specctra::Package_PinInfo(padstack_name, pin_name, pin_coor, rotation));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    return nullptr;
    }
}

double Package::read_rotation(designformats::specctra::Scanner* p_scanner) {
    double result = java::fr_num(0);
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(result, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else     if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(result, java::narrow<java::lang::Double*>(next_token)->doubleValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x72\x6f\x74\x61\x74\x69\x6f\x6e\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x72\x6f\x74\x61\x74\x69\x6f\x6e\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 47));
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x72\x6f\x74\x61\x74\x69\x6f\x6e\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    }
    return java::fr_num(result);
}

void Package::write_placement_scope(designformats::specctra::WriteScopeParameter* p_par, library::Package* p_package) {
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(p_par->board->get_items());
    bool component_found = java::fr_num(false);
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->components->count()) <= 0); ++i) {
        board::Component* curr_component = java::narrow<board::Component*>(p_par->board->components->get(i));
        if (java::fr_eq(curr_component->get_package(), p_package)) {
            bool undeleted_item_found = java::fr_num(false);
            java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(board_items->iterator());
            while (it->hasNext()) {
                    board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                    if (java::fr_eq(curr_item->get_component_no(), curr_component->no)) {
                        (java::fr_assign(undeleted_item_found, true));
                        break;
                    }
                }
            if ((undeleted_item_found || !curr_component->is_placed())) {
                if (!component_found) {
                    p_par->file->start_scope();
                    p_par->file->write(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20", 10));
                    p_par->identifier_type->write(p_package->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
                    (java::fr_assign(component_found, true));
                }
                designformats::specctra::Component::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Component*>(curr_component));
            }
        }
    }
    if (component_found) {
        p_par->file->end_scope();
    }
}

bool Package::read_placement_side(designformats::specctra::Scanner* p_scanner) {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    bool result = java::fr_num((!java::fr_eq(next_token, designformats::specctra::Keyword::BACK)));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x63\x6b\x61\x67\x65\x2e\x72\x65\x61\x64\x5f\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74\x5f\x73\x69\x64\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
    }
    return java::fr_num(result);
}

Package_PinInfo::Package_PinInfo(QString p_padstack_name, QString p_pin_name, java::Array<double> p_rel_coor, double p_rotation) {
    (java::fr_assign(this->padstack_name, p_padstack_name));
    (java::fr_assign(this->pin_name, p_pin_name));
    (java::fr_assign(this->rel_coor, p_rel_coor));
    (java::fr_assign(this->rotation, p_rotation));
}
}}
