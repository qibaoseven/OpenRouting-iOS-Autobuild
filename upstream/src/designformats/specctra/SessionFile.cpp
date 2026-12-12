#include "designformats/specctra/SessionFile.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "board/BasicBoard.h"
#include "board/PolylineTrace.h"
#include "board/Via.h"
#include "board/ConductionArea.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "board/FixedState.h"
#include "board/PolylineTrace.h"
#include "board/BasicBoard.h"
#include "board/ConductionArea.h"
#include "board/Component.h"
#include "board/Pin.h"
#include "board/Layer.h"
#include "board/Item.h"
#include "board/Via.h"
#include "rules/Net.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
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
bool SessionFile::write(board::BasicBoard* p_board, java::io::OutputStream* p_output_stream, QString p_design_name) {
    if (java::fr_eq(p_output_stream, nullptr)) {
        return java::fr_num(false);
    }
    datastructures::IndentFileWriter* output_file = nullptr;
    try {
    (java::fr_assign(output_file, new datastructures::IndentFileWriter(p_output_stream)));
    } catch (java::lang::Exception* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x72\x65\x61\x74\x65\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x66\x69\x6c\x65", 29));
    return java::fr_num(false);
    }
    QString session_name = QString(p_design_name).replace(QString::fromUtf8("\x2e\x64\x73\x6e", 4), QString::fromUtf8("\x2e\x73\x65\x73", 4));
    try {
    java::Array<QString> reserved_chars = {QString::fromUtf8("\x28", 1), QString::fromUtf8("\x29", 1), QString::fromUtf8("\x20", 1), QString::fromUtf8("\x2d", 1)};
    datastructures::IdentifierType* identifier_type = java::narrow<datastructures::IdentifierType*>(new datastructures::IdentifierType(reserved_chars, p_board->communication->specctra_parser_info->string_quote));
    SessionFile::write_session_scope(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(identifier_type), java::narrow<datastructures::IndentFileWriter*>(output_file), session_name, p_design_name);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x66\x69\x6c\x65", 28));
    return java::fr_num(false);
    }
    try {
    output_file->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x66\x69\x6c\x65", 28));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

void SessionFile::write_session_scope(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file, QString p_session_name, QString p_design_name) {
    double scale_factor = java::fr_num((p_board->communication->coordinate_transform->dsn_to_board(1) / p_board->communication->resolution));
    designformats::specctra::CoordinateTransform* coordinate_transform = java::narrow<designformats::specctra::CoordinateTransform*>(new designformats::specctra::CoordinateTransform(scale_factor, 0, 0));
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x73\x65\x73\x73\x69\x6f\x6e\x20", 8));
    p_identifier_type->write(p_session_name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x62\x61\x73\x65\x5f\x64\x65\x73\x69\x67\x6e\x20", 13));
    p_identifier_type->write(p_design_name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x29", 1));
    SessionFile::write_placement(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    SessionFile::write_was_is(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<datastructures::IndentFileWriter*>(p_file));
    SessionFile::write_routes(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    p_file->end_scope();
}

void SessionFile::write_placement(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74", 9));
    designformats::specctra::Resolution::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::Communication*>(p_board->communication));
    for (int32_t i = 1; (java::fr_cmp(i, p_board->library->packages->count()) <= 0); ++i) {
        SessionFile::write_components(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<library::Package*>(p_board->library->packages->get(java::fr_num(i))));
    }
    p_file->end_scope();
}

void SessionFile::write_components(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file, library::Package* p_package) {
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->get_items());
    bool component_found = java::fr_num(false);
    for (int32_t i = 1; (java::fr_cmp(i, p_board->components->count()) <= 0); ++i) {
        board::Component* curr_component = java::narrow<board::Component*>(p_board->components->get(i));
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
            if (undeleted_item_found) {
                if (!component_found) {
                    p_file->start_scope();
                    p_file->write(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20", 10));
                    p_identifier_type->write(p_package->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
                    (java::fr_assign(component_found, true));
                }
                SessionFile::write_component(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::Component*>(curr_component));
            }
        }
    }
    if (component_found) {
        p_file->end_scope();
    }
}

void SessionFile::write_component(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file, board::Component* p_component) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x70\x6c\x61\x63\x65\x20", 7));
    p_identifier_type->write(p_component->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    java::Array<double> location = p_coordinate_transform->board_to_dsn(p_component->get_location()->to_float());
    java::lang::Integer* x_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(location[0]))));
    java::lang::Integer* y_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(location[1]))));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(x_coor->toString());
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(y_coor->toString());
    if (p_component->placed_on_front()) {
        p_file->write(QString::fromUtf8("\x20\x66\x72\x6f\x6e\x74\x20", 7));
    } else {
        p_file->write(QString::fromUtf8("\x20\x62\x61\x63\x6b\x20", 6));
    }
    int32_t rotation = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_component->get_rotation_in_degree())));
    p_file->write(java::lang::Integer::toString(rotation));
    if (p_component->position_fixed) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x20\x28\x6c\x6f\x63\x6b\x5f\x74\x79\x70\x65\x20\x70\x6f\x73\x69\x74\x69\x6f\x6e\x29", 21));
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}

void SessionFile::write_was_is(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x77\x61\x73\x5f\x69\x73", 6));
    java::util::Collection<board::Pin*>* board_pins = java::narrow<java::util::Collection<board::Pin*>*>(p_board->get_pins());
    for (auto* fr_fe_curr_pin : java::iterate(board_pins)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        board::Pin* swapped_with = java::narrow<board::Pin*>(curr_pin->get_changed_to());
        if ((!java::fr_eq(curr_pin->get_changed_to(), curr_pin))) {
            p_file->new_line();
            p_file->write(QString::fromUtf8("\x28\x70\x69\x6e\x73\x20", 6));
            board::Component* curr_cmp = java::narrow<board::Component*>(p_board->components->get(curr_pin->get_component_no()));
            if ((!java::fr_eq(curr_cmp, nullptr))) {
                p_identifier_type->write(curr_cmp->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
                p_file->write(QString::fromUtf8("\x2d", 1));
                library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(curr_cmp->get_package()->get_pin(java::fr_num(curr_pin->get_index_in_package())));
                p_identifier_type->write(package_pin->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x46\x69\x6c\x65\x2e\x77\x72\x69\x74\x65\x5f\x77\x61\x73\x5f\x69\x73\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 45));
            }
            p_file->write(QString::fromUtf8("\x20", 1));
            board::Component* swap_cmp = java::narrow<board::Component*>(p_board->components->get(swapped_with->get_component_no()));
            if ((!java::fr_eq(swap_cmp, nullptr))) {
                p_identifier_type->write(swap_cmp->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
                p_file->write(QString::fromUtf8("\x2d", 1));
                library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(swap_cmp->get_package()->get_pin(java::fr_num(swapped_with->get_index_in_package())));
                p_identifier_type->write(package_pin->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x46\x69\x6c\x65\x2e\x77\x72\x69\x74\x65\x5f\x77\x61\x73\x5f\x69\x73\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 45));
            }
            p_file->write(QString::fromUtf8("\x29", 1));
        }
    }
    }
    p_file->end_scope();
}

void SessionFile::write_routes(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x72\x6f\x75\x74\x65\x73\x20", 7));
    designformats::specctra::Resolution::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::Communication*>(p_board->communication));
    designformats::specctra::Parser::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::Communication_SpecctraParserInfo*>(p_board->communication->specctra_parser_info), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::fr_num(true));
    SessionFile::write_library(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    SessionFile::write_network(java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    p_file->end_scope();
}

void SessionFile::write_library(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x6c\x69\x62\x72\x61\x72\x79\x5f\x6f\x75\x74\x20", 12));
    for (int32_t i = 0; (java::fr_cmp(i, p_board->library->via_padstack_count()) < 0); ++i) {
        SessionFile::write_padstack(java::narrow<library::Padstack*>(p_board->library->get_via_padstack(i)), java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    }
    p_file->end_scope();
}

void SessionFile::write_padstack(library::Padstack* p_padstack, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    int32_t first_layer_no = java::fr_num(0);
    while ((java::fr_cmp(first_layer_no, p_board->get_layer_count()) < 0)) {
            if ((!java::fr_eq(p_padstack->get_shape(java::fr_num(first_layer_no)), nullptr))) {
                break;
            }
            ++first_layer_no;
        }
    int32_t last_layer_no = java::fr_num((p_board->get_layer_count() - 1));
    while ((java::fr_cmp(last_layer_no, 0) >= 0)) {
            if ((!java::fr_eq(p_padstack->get_shape(java::fr_num(last_layer_no)), nullptr))) {
                break;
            }
            --last_layer_no;
        }
    if (((java::fr_cmp(first_layer_no, p_board->get_layer_count()) >= 0) || (java::fr_cmp(last_layer_no, 0) < 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x46\x69\x6c\x65\x2e\x77\x72\x69\x74\x65\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x73\x68\x61\x70\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 52));
        return;
    }
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x20", 9));
    p_identifier_type->write(p_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    for (int32_t i = first_layer_no; (java::fr_cmp(i, last_layer_no) <= 0); ++i) {
        geometry::planar::Shape* curr_board_shape = java::narrow<geometry::planar::Shape*>(p_padstack->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_board_shape, nullptr)) {
            continue;
        }
        board::Layer* board_layer = java::narrow<board::Layer*>(p_board->layer_structure->arr[i]);
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, i, board_layer->is_signal));
        designformats::specctra::Shape* curr_shape = java::narrow<designformats::specctra::Shape*>(p_coordinate_transform->board_to_dsn_rel(java::narrow<geometry::planar::Shape*>(curr_board_shape), java::narrow<designformats::specctra::Layer*>(curr_layer)));
        p_file->start_scope();
        p_file->write(QString::fromUtf8("\x73\x68\x61\x70\x65", 5));
        curr_shape->write_scope_int(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<datastructures::IdentifierType*>(p_identifier_type));
        p_file->end_scope();
    }
    if (!p_padstack->attach_allowed) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x61\x74\x74\x61\x63\x68\x20\x6f\x66\x66\x29", 12));
    }
    p_file->end_scope();
}

void SessionFile::write_network(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x6e\x65\x74\x77\x6f\x72\x6b\x5f\x6f\x75\x74\x20", 12));
    for (int32_t i = 1; (java::fr_cmp(i, p_board->rules->nets->max_net_no()) <= 0); ++i) {
        SessionFile::write_net(java::fr_num(i), java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
    }
    p_file->end_scope();
}

void SessionFile::write_net(int32_t p_net_no, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    java::util::Collection<board::Item*>* net_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->get_connectable_items(java::fr_num(p_net_no)));
    bool header_written = java::fr_num(false);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(net_items->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (java::fr_eq(curr_item->get_fixed_state(), board::FixedState::SYSTEM_FIXED)) {
                continue;
            }
            bool is_wire = java::fr_num((java::narrow<board::PolylineTrace*>(curr_item) != nullptr));
            bool is_via = java::fr_num((java::narrow<board::Via*>(curr_item) != nullptr));
            bool is_conduction_area = java::fr_num(((java::narrow<board::ConductionArea*>(curr_item) != nullptr) && p_board->layer_structure->arr[curr_item->first_layer()]->is_signal));
            if ((!header_written && ((is_wire || is_via) || is_conduction_area))) {
                p_file->start_scope();
                p_file->write(QString::fromUtf8("\x6e\x65\x74\x20", 4));
                rules::Net* curr_net = java::narrow<rules::Net*>(p_board->rules->nets->get(p_net_no));
                if (java::fr_eq(curr_net, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x46\x69\x6c\x65\x2e\x77\x72\x69\x74\x65\x5f\x6e\x65\x74\x3a\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 36));
                } else {
                    p_identifier_type->write(curr_net->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
                }
                (java::fr_assign(header_written, true));
            }
            if (is_wire) {
                SessionFile::write_wire(java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item)), java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
            } else             if (is_via) {
                SessionFile::write_via(java::narrow<board::Via*>(java::narrow<board::Via*>(curr_item)), java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
            } else             if (is_conduction_area) {
                SessionFile::write_conduction_area(java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item)), java::narrow<board::BasicBoard*>(p_board), java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform), java::narrow<datastructures::IndentFileWriter*>(p_file));
            }
        }
    if (header_written) {
        p_file->end_scope();
    }
}

void SessionFile::write_wire(board::PolylineTrace* p_wire, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    int32_t layer_no = java::fr_num(p_wire->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_board->layer_structure->arr[layer_no]);
    int32_t wire_width = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->board_to_dsn((2 * p_wire->get_half_width())))));
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x77\x69\x72\x65", 4));
    java::Array<geometry::planar::Point*> corner_arr = p_wire->polyline()->corner_arr();
    java::Array<int32_t> coors = java::Array<int32_t>((2 * corner_arr.length));
    int32_t corner_index = java::fr_num(0);
    java::Array<int32_t> prev_coors = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        java::Array<double> curr_float_coors = p_coordinate_transform->board_to_dsn(corner_arr[i]->to_float());
        java::Array<int32_t> curr_coors = java::Array<int32_t>(2);
        (java::fr_assign(curr_coors[0], static_cast<int32_t>(java::lang::Math::round(curr_float_coors[0]))));
        (java::fr_assign(curr_coors[1], static_cast<int32_t>(java::lang::Math::round(curr_float_coors[1]))));
        if ((java::fr_eq(i, 0) || ((!java::fr_eq(curr_coors[0], prev_coors[0])) || (!java::fr_eq(curr_coors[1], prev_coors[1]))))) {
            (java::fr_assign(coors[corner_index], curr_coors[0]));
            ++corner_index;
            (java::fr_assign(coors[corner_index], curr_coors[1]));
            ++corner_index;
            (java::fr_assign(prev_coors, curr_coors));
        }
    }
    if ((java::fr_cmp(corner_index, coors.length) < 0)) {
        java::Array<int32_t> adjusted_coors = java::Array<int32_t>(corner_index);
        for (int32_t i = 0; (java::fr_cmp(i, adjusted_coors.length) < 0); ++i) {
            (java::fr_assign(adjusted_coors[i], coors[i]));
        }
        (java::fr_assign(coors, adjusted_coors));
    }
    SessionFile::write_path(board_layer->name, java::fr_num(wire_width), coors, java::narrow<datastructures::IdentifierType*>(p_identifier_type), java::narrow<datastructures::IndentFileWriter*>(p_file));
    SessionFile::write_fixed_state(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::FixedState*>(p_wire->get_fixed_state()));
    p_file->end_scope();
}

void SessionFile::write_via(board::Via* p_via, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(p_via->get_padstack());
    geometry::planar::FloatPoint* via_location = java::narrow<geometry::planar::FloatPoint*>(p_via->get_center()->to_float());
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x76\x69\x61\x20", 4));
    p_identifier_type->write(via_padstack->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    java::Array<double> location = p_coordinate_transform->board_to_dsn(via_location);
    java::lang::Integer* x_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(location[0]))));
    p_file->write(x_coor->toString());
    p_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Integer* y_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(location[1]))));
    p_file->write(y_coor->toString());
    SessionFile::write_fixed_state(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::FixedState*>(p_via->get_fixed_state()));
    p_file->end_scope();
}

void SessionFile::write_fixed_state(datastructures::IndentFileWriter* p_file, board::FixedState* p_fixed_state) {
    if ((java::fr_cmp(p_fixed_state->ordinal(), board::FixedState::SHOVE_FIXED->ordinal()) <= 0)) {
        return;
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x74\x79\x70\x65\x20", 6));
    if (java::fr_eq(p_fixed_state, board::FixedState::SYSTEM_FIXED)) {
        p_file->write(QString::fromUtf8("\x66\x69\x78\x29", 4));
    } else {
        p_file->write(QString::fromUtf8("\x70\x72\x6f\x74\x65\x63\x74\x29", 8));
    }
}

void SessionFile::write_path(QString p_layer_name, int32_t p_width, java::Array<int32_t> p_coors, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x61\x74\x68\x20", 5));
    p_identifier_type->write(p_layer_name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Integer::toString(p_width));
    int32_t corner_count = java::fr_num((p_coors.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        p_file->new_line();
        p_file->write(java::lang::Integer::toString(p_coors[(2 * i)]));
        p_file->write(QString::fromUtf8("\x20", 1));
        p_file->write(java::lang::Integer::toString(p_coors[((2 * i) + 1)]));
    }
    p_file->end_scope();
}

void SessionFile::write_conduction_area(board::ConductionArea* p_conduction_area, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file) {
    int32_t net_count = java::fr_num(p_conduction_area->net_count());
    if (((java::fr_cmp(net_count, 0) <= 0) || (java::fr_cmp(net_count, 1) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x46\x69\x6c\x65\x2e\x77\x72\x69\x74\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x65\x74\x20\x63\x6f\x75\x6e\x74", 55));
        return;
    }
    geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(p_conduction_area->get_area());
    int32_t layer_no = java::fr_num(p_conduction_area->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_board->layer_structure->arr[layer_no]);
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
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x77\x69\x72\x65\x20", 5));
    designformats::specctra::Shape* dsn_shape = java::narrow<designformats::specctra::Shape*>(p_coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(boundary_shape), java::narrow<designformats::specctra::Layer*>(conduction_layer)));
    if ((!java::fr_eq(dsn_shape, nullptr))) {
        dsn_shape->write_scope_int(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<datastructures::IdentifierType*>(p_identifier_type));
    }
    for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
        designformats::specctra::Shape* dsn_hole = java::narrow<designformats::specctra::Shape*>(p_coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(holes[i]), java::narrow<designformats::specctra::Layer*>(conduction_layer)));
        dsn_hole->write_hole_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<datastructures::IdentifierType*>(p_identifier_type));
    }
    p_file->end_scope();
}
}}
