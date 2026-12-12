#include "designformats/specctra/Library.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/IntVector.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/Simplex.h"
#include "board/Layer.h"
#include "board/RoutingBoard.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/IntVector.h"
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
Library::Library() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x6c\x69\x62\x72\x61\x72\x79", 7)) {

}

bool Library::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    (java::fr_assign(board->library->padstacks, new library::Padstacks(p_par->board_handling->get_routing_board()->layer_structure)));
    java::util::Collection<designformats::specctra::Package*>* package_list = java::narrow<java::util::Collection<designformats::specctra::Package*>*>(new java::util::LinkedList<designformats::specctra::Package*>());
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 42));
        java::lang::System::out.println(e);
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 42));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::PADSTACK)) {
                if (!this->read_padstack_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform), java::narrow<library::Padstacks*>(board->library->padstacks))) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::IMAGE)) {
                designformats::specctra::Package* curr_package = java::narrow<designformats::specctra::Package*>(designformats::specctra::Package::read_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure)));
                if (java::fr_eq(curr_package, nullptr)) {
                    return java::fr_num(false);
                }
                package_list->add(curr_package);
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    if ((!java::fr_eq(p_par->via_padstack_names, nullptr))) {
        java::Array<library::Padstack*> via_padstacks = java::Array<library::Padstack*>(p_par->via_padstack_names->size());
        java::util::Iterator<QString>* it = java::narrow<java::util::Iterator<QString>*>(p_par->via_padstack_names->iterator());
        int32_t found_padstack_count = java::fr_num(0);
        for (int32_t i = 0; (java::fr_cmp(i, via_padstacks.length) < 0); ++i) {
            QString curr_padstack_name = it->next();
            library::Padstack* curr_padstack = java::narrow<library::Padstack*>(board->library->padstacks->get(curr_padstack_name));
            if ((!java::fr_eq(curr_padstack, nullptr))) {
                (java::fr_assign(via_padstacks[found_padstack_count], curr_padstack));
                ++found_padstack_count;
            } else {
                java::lang::System::out.print(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x76\x69\x61\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x77\x69\x74\x68\x20\x6e\x61\x6d\x65\x20", 43));
                java::lang::System::out.print(curr_padstack_name);
                java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 10));
            }
        }
        if ((!java::fr_eq(found_padstack_count, via_padstacks.length))) {
            java::Array<library::Padstack*> corrected_padstacks = java::Array<library::Padstack*>(found_padstack_count);
            java::arraycopy(via_padstacks, 0, corrected_padstacks, 0, found_padstack_count);
            (java::fr_assign(via_padstacks, corrected_padstacks));
        }
        board->library->set_via_padstacks(via_padstacks);
    }
    (java::fr_assign(board->library->packages, new library::Packages(board->library->padstacks)));
    java::util::Iterator<designformats::specctra::Package*>* it = java::narrow<java::util::Iterator<designformats::specctra::Package*>*>(package_list->iterator());
    while (it->hasNext()) {
            designformats::specctra::Package* curr_package = java::narrow<designformats::specctra::Package*>(java::narrow<designformats::specctra::Package*>(it->next()));
            java::Array<library::Package_Pin*> pin_arr = java::Array<library::Package_Pin*>(curr_package->pin_info_arr.length);
            for (int32_t i = 0; (java::fr_cmp(i, pin_arr.length) < 0); ++i) {
                designformats::specctra::Package_PinInfo* pin_info = java::narrow<designformats::specctra::Package_PinInfo*>(curr_package->pin_info_arr[i]);
                int32_t rel_x = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_par->coordinate_transform->dsn_to_board(pin_info->rel_coor[0]))));
                int32_t rel_y = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_par->coordinate_transform->dsn_to_board(pin_info->rel_coor[1]))));
                geometry::planar::Vector* rel_coor = java::narrow<geometry::planar::Vector*>(new geometry::planar::IntVector(rel_x, rel_y));
                library::Padstack* board_padstack = java::narrow<library::Padstack*>(board->library->padstacks->get(pin_info->padstack_name));
                if (java::fr_eq(board_padstack, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x62\x6f\x61\x72\x64\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 44));
                    return java::fr_num(false);
                }
                (java::fr_assign(pin_arr[i], new library::Package_Pin(pin_info->pin_name, board_padstack->no, rel_coor, pin_info->rotation)));
            }
            java::Array<geometry::planar::Shape*> outline_arr = java::Array<geometry::planar::Shape*>(curr_package->outline->size());
            java::util::Iterator<designformats::specctra::Shape*>* it3 = java::narrow<java::util::Iterator<designformats::specctra::Shape*>*>(curr_package->outline->iterator());
            for (int32_t i = 0; (java::fr_cmp(i, outline_arr.length) < 0); ++i) {
                designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(java::narrow<designformats::specctra::Shape*>(it3->next()));
                if ((!java::fr_eq(curr_shape, nullptr))) {
                    (java::fr_assign(outline_arr[i], curr_shape->transform_to_board_rel(java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform))));
                } else {
                    java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6f\x75\x74\x6c\x69\x6e\x65\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 41));
                }
            }
            this->generate_missing_keepout_names(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f", 8), curr_package->keepouts);
            this->generate_missing_keepout_names(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74\x5f", 12), curr_package->via_keepouts);
            this->generate_missing_keepout_names(QString::fromUtf8("\x70\x6c\x61\x63\x65\x5f\x6b\x65\x65\x70\x6f\x75\x74\x5f", 14), curr_package->place_keepouts);
            java::Array<library::Package_Keepout*> keepout_arr = java::Array<library::Package_Keepout*>(curr_package->keepouts->size());
            java::util::Iterator<designformats::specctra::Shape_ReadAreaScopeResult*>* it2 = java::narrow<java::util::Iterator<designformats::specctra::Shape_ReadAreaScopeResult*>*>(curr_package->keepouts->iterator());
            for (int32_t i = 0; (java::fr_cmp(i, keepout_arr.length) < 0); ++i) {
                designformats::specctra::Shape_ReadAreaScopeResult* curr_keepout = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(it2->next()));
                designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Shape*>(curr_keepout->shape_list->iterator()->next())->layer);
                geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board_rel(curr_keepout->shape_list, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
                (java::fr_assign(keepout_arr[i], new library::Package_Keepout(curr_keepout->area_name, curr_area, curr_layer->no)));
            }
            java::Array<library::Package_Keepout*> via_keepout_arr = java::Array<library::Package_Keepout*>(curr_package->via_keepouts->size());
            (java::fr_assign(it2, curr_package->via_keepouts->iterator()));
            for (int32_t i = 0; (java::fr_cmp(i, via_keepout_arr.length) < 0); ++i) {
                designformats::specctra::Shape_ReadAreaScopeResult* curr_keepout = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(it2->next()));
                designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Shape*>(curr_keepout->shape_list->iterator()->next())->layer);
                geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board_rel(curr_keepout->shape_list, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
                (java::fr_assign(via_keepout_arr[i], new library::Package_Keepout(curr_keepout->area_name, curr_area, curr_layer->no)));
            }
            java::Array<library::Package_Keepout*> place_keepout_arr = java::Array<library::Package_Keepout*>(curr_package->place_keepouts->size());
            (java::fr_assign(it2, curr_package->place_keepouts->iterator()));
            for (int32_t i = 0; (java::fr_cmp(i, place_keepout_arr.length) < 0); ++i) {
                designformats::specctra::Shape_ReadAreaScopeResult* curr_keepout = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(it2->next()));
                designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(java::narrow<designformats::specctra::Shape*>(curr_keepout->shape_list->iterator()->next())->layer);
                geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(designformats::specctra::Shape::transform_area_to_board_rel(curr_keepout->shape_list, java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform)));
                (java::fr_assign(place_keepout_arr[i], new library::Package_Keepout(curr_keepout->area_name, curr_area, curr_layer->no)));
            }
            board->library->packages->add(curr_package->name, pin_arr, outline_arr, keepout_arr, via_keepout_arr, place_keepout_arr, java::fr_num(curr_package->is_front));
        }
    return java::fr_num(true);
}

void Library::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x6c\x69\x62\x72\x61\x72\x79", 7));
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->library->packages->count()) <= 0); ++i) {
        designformats::specctra::Package::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<library::Package*>(p_par->board->library->packages->get(java::fr_num(i))));
    }
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->library->padstacks->count()) <= 0); ++i) {
        Library::write_padstack_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<library::Padstack*>(p_par->board->library->padstacks->get(i)));
    }
    p_par->file->end_scope();
}

void Library::write_padstack_scope(designformats::specctra::WriteScopeParameter* p_par, library::Padstack* p_padstack) {
    int32_t first_layer_no = java::fr_num(0);
    while ((java::fr_cmp(first_layer_no, p_par->board->get_layer_count()) < 0)) {
            if ((!java::fr_eq(p_padstack->get_shape(java::fr_num(first_layer_no)), nullptr))) {
                break;
            }
            ++first_layer_no;
        }
    int32_t last_layer_no = java::fr_num((p_par->board->get_layer_count() - 1));
    while ((java::fr_cmp(last_layer_no, 0) >= 0)) {
            if ((!java::fr_eq(p_padstack->get_shape(java::fr_num(last_layer_no)), nullptr))) {
                break;
            }
            --last_layer_no;
        }
    if (((java::fr_cmp(first_layer_no, p_par->board->get_layer_count()) >= 0) || (java::fr_cmp(last_layer_no, 0) < 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x77\x72\x69\x74\x65\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x73\x68\x61\x70\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 54));
        return;
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x20", 9));
    p_par->identifier_type->write(p_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    for (int32_t i = first_layer_no; (java::fr_cmp(i, last_layer_no) <= 0); ++i) {
        geometry::planar::Shape* curr_board_shape = java::narrow<geometry::planar::Shape*>(p_padstack->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_board_shape, nullptr)) {
            continue;
        }
        board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[i]);
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, i, board_layer->is_signal));
        designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn_rel(java::narrow<geometry::planar::Shape*>(curr_board_shape), java::narrow<designformats::specctra::Layer*>(curr_layer)));
        p_par->file->start_scope();
        p_par->file->write(QString::fromUtf8("\x73\x68\x61\x70\x65", 5));
        curr_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
        p_par->file->end_scope();
    }
    if (!p_padstack->attach_allowed) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x61\x74\x74\x61\x63\x68\x20\x6f\x66\x66\x29", 12));
    }
    if (p_padstack->placed_absolute) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x61\x62\x73\x6f\x6c\x75\x74\x65\x20\x6f\x6e\x29", 13));
    }
    p_par->file->end_scope();
}

bool Library::read_padstack_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, designformats::specctra::CoordinateTransform* p_coordinate_transform, library::Padstacks* p_board_padstacks) {
    QString padstack_name = nullptr;
    bool is_drilllable = java::fr_num(true);
    bool placed_absolute = java::fr_num(false);
    java::util::Collection<designformats::specctra::Shape*>* shape_list = java::narrow<java::util::Collection<designformats::specctra::Shape*>*>(new java::util::LinkedList<designformats::specctra::Shape*>());
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::is_string(next_token)) {
        (java::fr_assign(padstack_name, java::as_string(next_token)));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x69\x64\x65\x6e\x74\x69\x66\x69\x65\x72", 59));
        return java::fr_num(false);
    }
    while ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
                if (java::fr_eq(next_token, designformats::specctra::Keyword::SHAPE)) {
                    designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(designformats::specctra::Shape::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure)));
                    if ((!java::fr_eq(curr_shape, nullptr))) {
                        shape_list->add(curr_shape);
                    }
                    java::lang::Object* curr_next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
                    while (java::fr_eq(curr_next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
                            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
                            (java::fr_assign(curr_next_token, p_scanner->next_token()));
                        }
                    if ((!java::fr_eq(curr_next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
                        return java::fr_num(false);
                    }
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::ATTACH)) {
                    (java::fr_assign(is_drilllable, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::ABSOLUTE)) {
                    (java::fr_assign(placed_absolute, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                } else {
                    designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
                }
            }
        }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    java::lang::System::out.println(e);
    return java::fr_num(false);
    }
    if ((!java::fr_eq(p_board_padstacks->get(padstack_name), nullptr))) {
        return java::fr_num(true);
    }
    if (shape_list->isEmpty()) {
        java::lang::System::out.print(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x68\x61\x70\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x66\x6f\x72\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x77\x69\x74\x68\x20\x6e\x61\x6d\x65\x20", 68));
        java::lang::System::out.println(padstack_name);
        return java::fr_num(true);
    }
    java::Array<geometry::planar::ConvexShape*> padstack_shapes = java::Array<geometry::planar::ConvexShape*>(p_layer_structure->arr.length);
    java::util::Iterator<designformats::specctra::Shape*>* it = java::narrow<java::util::Iterator<designformats::specctra::Shape*>*>(shape_list->iterator());
    while (it->hasNext()) {
            designformats::specctra::Shape* pad_shape = java::narrow<designformats::specctra::Shape*>(java::narrow<designformats::specctra::Shape*>(it->next()));
            geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(pad_shape->transform_to_board_rel(java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform)));
            geometry::planar::ConvexShape* convex_shape = nullptr;
            if ((java::narrow<geometry::planar::ConvexShape*>(curr_shape) != nullptr)) {
                (java::fr_assign(convex_shape, java::narrow<geometry::planar::ConvexShape*>(curr_shape)));
            } else {
                if ((java::narrow<geometry::planar::PolygonShape*>(curr_shape) != nullptr)) {
                    (java::fr_assign(curr_shape, java::narrow<geometry::planar::PolygonShape*>(curr_shape)->convex_hull()));
                }
                java::Array<geometry::planar::TileShape*> convex_shapes = curr_shape->split_to_convex();
                if ((!java::fr_eq(convex_shapes.length, 1))) {
                    java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6f\x6e\x76\x65\x78\x20\x73\x68\x61\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
                }
                (java::fr_assign(convex_shape, convex_shapes[0]));
                if ((java::narrow<geometry::planar::Simplex*>(convex_shape) != nullptr)) {
                    (java::fr_assign(convex_shape, java::narrow<geometry::planar::Simplex*>(convex_shape)->simplify()));
                }
            }
            geometry::planar::ConvexShape* padstack_shape = java::narrow<geometry::planar::ConvexShape*>(convex_shape);
            if ((!java::fr_eq(padstack_shape, nullptr))) {
                if ((java::fr_cmp(padstack_shape->dimension(), 2) < 0)) {
                    java::lang::System::out.print(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x6f\x74\x20\x61\x6e\x20\x61\x72\x65\x61\x20", 50));
                    (java::fr_assign(padstack_shape, padstack_shape->offset(java::fr_num(1))));
                    if ((java::fr_cmp(padstack_shape->dimension(), 2) < 0)) {
                        (java::fr_assign(padstack_shape, nullptr));
                    }
                }
            }
            if ((java::fr_eq(pad_shape->layer, designformats::specctra::Layer::PCB) || java::fr_eq(pad_shape->layer, designformats::specctra::Layer::SIGNAL))) {
                for (int32_t i = 0; (java::fr_cmp(i, padstack_shapes.length) < 0); ++i) {
                    (java::fr_assign(padstack_shapes[i], padstack_shape));
                }
            } else {
                int32_t shape_layer = java::fr_num(p_layer_structure->get_no(pad_shape->layer->name));
                if (((java::fr_cmp(shape_layer, 0) < 0) || (java::fr_cmp(shape_layer, padstack_shapes.length) >= 0))) {
                    java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x75\x6d\x62\x65\x72\x20\x66\x6f\x75\x6e\x64", 47));
                    return java::fr_num(false);
                }
                (java::fr_assign(padstack_shapes[shape_layer], padstack_shape));
            }
        }
    p_board_padstacks->add(padstack_name, padstack_shapes, java::fr_num(is_drilllable), java::fr_num(placed_absolute));
    return java::fr_num(true);
}

void Library::generate_missing_keepout_names(QString p_keepout_type, java::util::Collection<designformats::specctra::Shape_ReadAreaScopeResult*>* p_keepout_list) {
    bool all_names_existing = java::fr_num(true);
    for (auto* fr_fe_curr_keepout : java::iterate(p_keepout_list)) {
        designformats::specctra::Shape_ReadAreaScopeResult* curr_keepout = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(fr_fe_curr_keepout);
{
        if (java::fr_eq(curr_keepout->area_name, nullptr)) {
            (java::fr_assign(all_names_existing, false));
            break;
        }
    }
    }
    if (all_names_existing) {
        return;
    }
    java::lang::Integer* curr_name_index = java::lang::Integer::valueOf(java::fr_num(1));
    for (auto* fr_fe_curr_keepout : java::iterate(p_keepout_list)) {
        designformats::specctra::Shape_ReadAreaScopeResult* curr_keepout = java::narrow<designformats::specctra::Shape_ReadAreaScopeResult*>(fr_fe_curr_keepout);
{
        (java::fr_assign(curr_keepout->area_name, (p_keepout_type + curr_name_index->toString())));
        ++curr_name_index->value;
    }
    }
    delete curr_name_index;
}
}}
