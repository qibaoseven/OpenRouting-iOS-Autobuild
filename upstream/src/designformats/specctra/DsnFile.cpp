#include "designformats/specctra/DsnFile.h"

#include <iostream>
#include "designformats/specctra/Network.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "board/BasicBoard.h"
#include "board/TestLevel.h"
#include "tests/Validate.h"
#include "board/FixedState.h"
#include "board/BasicBoard.h"
#include "board/ConductionArea.h"
#include "board/BoardObservers.h"
#include "board/Layer.h"
#include "board/Trace.h"
#include "board/LayerStructure.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "board/BoardOutline.h"
#include "rules/Net.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdNoGenerator.h"
#include "geometry/planar/TileShape.h"
#include "interactive/BoardHandling.h"
#include "interactive/AutorouteSettings.h"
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
QString DsnFile::CLASS_CLEARANCE_SEPARATOR = QString::fromUtf8("\x2d", 1);

designformats::specctra::DsnFile_ReadResult* DsnFile::read(java::io::InputStream* p_input_stream, interactive::BoardHandling* p_board_handling, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, board::TestLevel* p_test_level) {
    designformats::specctra::Scanner* scanner = java::narrow<designformats::specctra::Scanner*>(new designformats::specctra::SpecctraFileScanner(p_input_stream));
    java::lang::Object* curr_token = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        try {
        (java::fr_assign(curr_token, scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 36));
        java::lang::System::out.println(e);
        return java::narrow<designformats::specctra::DsnFile_ReadResult*>(designformats::specctra::DsnFile_ReadResult::ERROR_);
        }
        bool keyword_ok = java::fr_num(true);
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(keyword_ok, java::fr_eq(curr_token, designformats::specctra::Keyword::OPEN_BRACKET)));
        } else         if (java::fr_eq(i, 1)) {
            (java::fr_assign(keyword_ok, java::fr_eq(curr_token, designformats::specctra::Keyword::PCB_SCOPE)));
            scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        }
        if (!keyword_ok) {
            java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x73\x70\x65\x63\x63\x74\x72\x61\x20\x64\x73\x6e\x20\x66\x69\x6c\x65\x20\x66\x6f\x72\x6d\x61\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 47));
            return java::narrow<designformats::specctra::DsnFile_ReadResult*>(designformats::specctra::DsnFile_ReadResult::ERROR_);
        }
    }
    designformats::specctra::ReadScopeParameter* read_scope_par = java::narrow<designformats::specctra::ReadScopeParameter*>(new designformats::specctra::ReadScopeParameter(scanner, p_board_handling, p_observers, p_item_id_no_generator, p_test_level));
    bool read_ok = java::fr_num(designformats::specctra::Keyword::PCB_SCOPE->read_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(read_scope_par)));
    if (read_ok && read_scope_par->components_deferred) {
        std::cerr << "dsn: inserting deferred components now that the library is known\n";
        designformats::specctra::Network::insert_compoments(
            java::narrow<designformats::specctra::ReadScopeParameter*>(read_scope_par));
    }
    designformats::specctra::DsnFile_ReadResult* result = nullptr;
    if (read_ok) {
        (java::fr_assign(result, designformats::specctra::DsnFile_ReadResult::OK));
        if (java::fr_eq(read_scope_par->autoroute_settings, nullptr)) {
            DsnFile::adjust_plane_autoroute_settings(java::narrow<interactive::BoardHandling*>(p_board_handling));
        }
    } else     if (!read_scope_par->board_outline_ok) {
        (java::fr_assign(result, designformats::specctra::DsnFile_ReadResult::OUTLINE_MISSING));
    } else {
        (java::fr_assign(result, designformats::specctra::DsnFile_ReadResult::ERROR_));
    }
    return java::narrow<designformats::specctra::DsnFile_ReadResult*>(result);
}

bool DsnFile::adjust_plane_autoroute_settings(interactive::BoardHandling* p_board_handling) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_board_handling->get_routing_board());
    board::LayerStructure* board_layer_structure = java::narrow<board::LayerStructure*>(routing_board->layer_structure);
    if ((java::fr_cmp(board_layer_structure->arr.length, 2) <= 0)) {
        return java::fr_num(false);
    }
    for (auto* fr_fe_curr_layer : java::iterate(board_layer_structure->arr)) {
        board::Layer* curr_layer = java::narrow<board::Layer*>(fr_fe_curr_layer);
{
        if (!curr_layer->is_signal) {
            return java::fr_num(false);
        }
    }
    }
    java::Array<int8_t> layer_contains_wires_arr = java::Array<bool>(board_layer_structure->arr.length);
    java::Array<int8_t> changed_layer_arr = java::Array<bool>(board_layer_structure->arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, layer_contains_wires_arr.length) < 0); ++i) {
        (java::fr_assign(layer_contains_wires_arr[i], false));
        (java::fr_assign(changed_layer_arr[i], false));
    }
    java::util::Collection<board::ConductionArea*>* conduction_area_list = java::narrow<java::util::Collection<board::ConductionArea*>*>(new java::util::LinkedList<board::ConductionArea*>());
    java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            int32_t curr_layer = java::fr_num(java::narrow<board::Trace*>(curr_item)->get_layer());
            (java::fr_assign(layer_contains_wires_arr[curr_layer], true));
        } else         if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
            conduction_area_list->add(java::narrow<board::ConductionArea*>(curr_item));
        }
    }
    }
    bool nothing_changed = java::fr_num(true);
    board::BoardOutline* board_outline = java::narrow<board::BoardOutline*>(routing_board->get_outline());
    double board_area = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, board_outline->shape_count()) < 0); ++i) {
        java::Array<geometry::planar::TileShape*> curr_piece_arr = board_outline->get_shape(java::fr_num(i))->split_to_convex();
        if ((!java::fr_eq(curr_piece_arr, nullptr))) {
            for (auto* fr_fe_curr_piece : java::iterate(curr_piece_arr)) {
                geometry::planar::TileShape* curr_piece = java::narrow<geometry::planar::TileShape*>(fr_fe_curr_piece);
{
                (board_area += curr_piece->area());
            }
            }
        }
    }
    for (auto* fr_fe_curr_conduction_area : java::iterate(conduction_area_list)) {
        board::ConductionArea* curr_conduction_area = java::narrow<board::ConductionArea*>(fr_fe_curr_conduction_area);
{
        int32_t layer_no = java::fr_num(curr_conduction_area->get_layer());
        if (layer_contains_wires_arr[layer_no]) {
            continue;
        }
        board::Layer* curr_layer = java::narrow<board::Layer*>(routing_board->layer_structure->arr[layer_no]);
        if (((!curr_layer->is_signal || java::fr_eq(layer_no, 0)) || java::fr_eq(layer_no, (board_layer_structure->arr.length - 1)))) {
            continue;
        }
        java::Array<geometry::planar::TileShape*> convex_pieces = curr_conduction_area->get_area()->split_to_convex();
        double curr_area = java::fr_num(0);
        for (auto* fr_fe_curr_piece : java::iterate(convex_pieces)) {
            geometry::planar::TileShape* curr_piece = java::narrow<geometry::planar::TileShape*>(fr_fe_curr_piece);
{
            (curr_area += curr_piece->area());
        }
        }
        if ((java::fr_cmp(curr_area, (0.5 * board_area)) < 0)) {
            continue;
        }
        for (int32_t i = 0; (java::fr_cmp(i, curr_conduction_area->net_count()) < 0); ++i) {
            rules::Net* curr_net = java::narrow<rules::Net*>(routing_board->rules->nets->get(curr_conduction_area->get_net_no(i)));
            curr_net->set_contains_plane(java::fr_num(true));
            (java::fr_assign(nothing_changed, false));
        }
        (java::fr_assign(changed_layer_arr[layer_no], true));
        if ((java::fr_cmp(curr_conduction_area->get_fixed_state()->ordinal(), board::FixedState::USER_FIXED->ordinal()) < 0)) {
            curr_conduction_area->set_fixed_state(board::FixedState::USER_FIXED);
        }
    }
    }
    if (nothing_changed) {
        return java::fr_num(false);
    }
    interactive::AutorouteSettings* autoroute_settings = java::narrow<interactive::AutorouteSettings*>(p_board_handling->settings->autoroute_settings);
    int32_t layer_count = java::fr_num(routing_board->get_layer_count());
    bool curr_preferred_direction_is_horizontal = java::fr_num(autoroute_settings->get_preferred_direction_is_horizontal(java::fr_num(0)));
    for (int32_t i = 0; (java::fr_cmp(i, layer_count) < 0); ++i) {
        if (changed_layer_arr[i]) {
            autoroute_settings->set_layer_active(java::fr_num(i), java::fr_num(false));
        } else         if (autoroute_settings->get_layer_active(java::fr_num(i))) {
            autoroute_settings->set_preferred_direction_is_horizontal(java::fr_num(i), java::fr_num(curr_preferred_direction_is_horizontal));
            (java::fr_assign(curr_preferred_direction_is_horizontal, !curr_preferred_direction_is_horizontal));
        }
    }
    return java::fr_num(true);
}

bool DsnFile::write(interactive::BoardHandling* p_board_handling, java::io::OutputStream* p_file, QString p_design_name, bool p_compat_mode) {
    datastructures::IndentFileWriter* output_file = java::narrow<datastructures::IndentFileWriter*>(new datastructures::IndentFileWriter(p_file));
    if (java::fr_eq(output_file, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x64\x73\x6e\x20\x66\x69\x6c\x65", 24));
        return java::fr_num(false);
    }
    try {
    DsnFile::write_pcb_scope(java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<datastructures::IndentFileWriter*>(output_file), p_design_name, java::fr_num(p_compat_mode));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x64\x73\x6e\x20\x66\x69\x6c\x65", 24));
    return java::fr_num(false);
    }
    try {
    output_file->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x64\x73\x6e\x20\x66\x69\x6c\x65", 24));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

void DsnFile::write_pcb_scope(interactive::BoardHandling* p_board_handling, datastructures::IndentFileWriter* p_file, QString p_design_name, bool p_compat_mode) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_board_handling->get_routing_board());
    designformats::specctra::WriteScopeParameter* write_scope_parameter = java::narrow<designformats::specctra::WriteScopeParameter*>(new designformats::specctra::WriteScopeParameter(routing_board, p_board_handling->settings->autoroute_settings, p_file, routing_board->communication->specctra_parser_info->string_quote, routing_board->communication->coordinate_transform, p_compat_mode));
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x50\x43\x42\x20", 4));
    write_scope_parameter->identifier_type->write(p_design_name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    designformats::specctra::Parser::write_scope(java::narrow<datastructures::IndentFileWriter*>(write_scope_parameter->file), java::narrow<board::Communication_SpecctraParserInfo*>(write_scope_parameter->board->communication->specctra_parser_info), java::narrow<datastructures::IdentifierType*>(write_scope_parameter->identifier_type), java::fr_num(false));
    designformats::specctra::Resolution::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_file), java::narrow<board::Communication*>(routing_board->communication));
    designformats::specctra::Structure::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    designformats::specctra::Placement::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    designformats::specctra::Library::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    designformats::specctra::PartLibrary::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    designformats::specctra::Network::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    designformats::specctra::Wiring::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter));
    p_file->end_scope();
}

bool DsnFile::read_on_off_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    bool result = java::fr_num(false);
    if (java::fr_eq(next_token, designformats::specctra::Keyword::ON)) {
        (java::fr_assign(result, true));
    } else     if ((!java::fr_eq(next_token, designformats::specctra::Keyword::OFF))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x6f\x6c\x65\x61\x6e\x3a\x20\x4b\x65\x79\x77\x6f\x72\x64\x2e\x4f\x46\x46\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
    }
    designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
    return java::fr_num(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x62\x6f\x6f\x6c\x65\x61\x6e\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    return java::fr_num(false);
    }
}

int32_t DsnFile::read_integer_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    int32_t value;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x6e\x74\x65\x67\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return java::fr_num(0);
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x6e\x74\x65\x67\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 52));
        return java::fr_num(0);
    }
    return java::fr_num(value);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x69\x6e\x74\x65\x67\x65\x72\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
    return java::fr_num(0);
    }
}

double DsnFile::read_float_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    double value;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Double*>(next_token)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x6c\x6f\x61\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
        return java::fr_num(0);
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x6c\x6f\x61\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
        return java::fr_num(0);
    }
    return java::fr_num(value);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x66\x6c\x6f\x61\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 48));
    return java::fr_num(0);
    }
}

QString DsnFile::read_string_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x3a\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
        return QString();
    }
    QString result = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 51));
    }
    return result;
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return QString();
    }
}

java::util::Collection<QString>* DsnFile::read_string_list_scope(designformats::specctra::Scanner* p_scanner) {
    java::util::Collection<QString>* result = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    try {
    for (; ; ) {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x6c\x69\x73\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
            return nullptr;
        }
        result->add(java::as_string(next_token));
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x44\x73\x6e\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x74\x72\x69\x6e\x67\x5f\x6c\x69\x73\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 54));
    }
    return java::narrow<java::util::Collection<QString>*>(result);
}

DsnFile_ReadResult::DsnFile_ReadResult(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

designformats::specctra::DsnFile_ReadResult* DsnFile_ReadResult::OK = new DsnFile_ReadResult(QString::fromUtf8("OK"), 0);

designformats::specctra::DsnFile_ReadResult* DsnFile_ReadResult::OUTLINE_MISSING = new DsnFile_ReadResult(QString::fromUtf8("OUTLINE_MISSING"), 1);

designformats::specctra::DsnFile_ReadResult* DsnFile_ReadResult::ERROR_ = new DsnFile_ReadResult(QString::fromUtf8("ERROR"), 2);

java::Array<designformats::specctra::DsnFile_ReadResult*> DsnFile_ReadResult::values() {
    java::Array<designformats::specctra::DsnFile_ReadResult*> a(3);
    a[0] = OK;
    a[1] = OUTLINE_MISSING;
    a[2] = ERROR_;
    return a;
}
}}
