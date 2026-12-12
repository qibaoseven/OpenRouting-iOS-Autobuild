#include "designformats/specctra/RulesFile.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "board/BasicBoard.h"
#include "board/BasicBoard.h"
#include "board/AngleRestriction.h"
#include "rules/ViaInfo.h"
#include "datastructures/IndentFileWriter.h"
#include "library/Padstack.h"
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
void RulesFile::write(interactive::BoardHandling* p_board_handling, java::io::OutputStream* p_output_stream, QString p_design_name) {
    datastructures::IndentFileWriter* output_file = java::narrow<datastructures::IndentFileWriter*>(new datastructures::IndentFileWriter(p_output_stream));
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_board_handling->get_routing_board());
    designformats::specctra::WriteScopeParameter* write_scope_parameter = java::narrow<designformats::specctra::WriteScopeParameter*>(new designformats::specctra::WriteScopeParameter(routing_board, p_board_handling->settings->autoroute_settings, output_file, routing_board->communication->specctra_parser_info->string_quote, routing_board->communication->coordinate_transform, false));
    try {
    RulesFile::write_rules(java::narrow<designformats::specctra::WriteScopeParameter*>(write_scope_parameter), p_design_name);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x72\x75\x6c\x65\x73\x20\x74\x6f\x20\x66\x69\x6c\x65", 29));
    }
    try {
    output_file->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x72\x75\x6c\x65\x73\x20\x66\x69\x6c\x65", 26));
    }
}

bool RulesFile::read(java::io::InputStream* p_input_stream, QString p_design_name, interactive::BoardHandling* p_board_handling) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_board_handling->get_routing_board());
    designformats::specctra::Scanner* scanner = java::narrow<designformats::specctra::Scanner*>(new designformats::specctra::SpecctraFileScanner(p_input_stream));
    try {
    java::lang::Object* curr_token = java::narrow<java::lang::Object*>(scanner->next_token());
    if ((!java::fr_eq(curr_token, designformats::specctra::Keyword::OPEN_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x6f\x70\x65\x6e\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return java::fr_num(false);
    }
    (java::fr_assign(curr_token, scanner->next_token()));
    if ((!java::fr_eq(curr_token, designformats::specctra::Keyword::RULES))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x6b\x65\x79\x77\x6f\x72\x64\x20\x72\x75\x6c\x65\x73\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return java::fr_num(false);
    }
    (java::fr_assign(curr_token, scanner->next_token()));
    if ((!java::fr_eq(curr_token, designformats::specctra::Keyword::PCB_SCOPE))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x6b\x65\x79\x77\x6f\x72\x64\x20\x70\x63\x62\x20\x65\x78\x70\x65\x63\x74\x65\x64", 36));
        return java::fr_num(false);
    }
    scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(curr_token, scanner->next_token()));
    if ((!java::is_string(curr_token) || !((java::as_string(curr_token)) == (p_design_name)))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x64\x65\x73\x69\x67\x6e\x5f\x6e\x61\x6d\x65\x20\x6e\x6f\x74\x20\x6d\x61\x74\x63\x68\x69\x6e\x67", 40));
        return java::fr_num(false);
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 38));
    return java::fr_num(false);
    }
    designformats::specctra::LayerStructure* layer_structure = java::narrow<designformats::specctra::LayerStructure*>(new designformats::specctra::LayerStructure(routing_board->layer_structure));
    designformats::specctra::CoordinateTransform* coordinate_transform = java::narrow<designformats::specctra::CoordinateTransform*>(routing_board->communication->coordinate_transform);
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x72\x65\x61\x64\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 38));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 44));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        bool read_ok = java::fr_num(true);
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                RulesFile::add_rules(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(scanner)), java::narrow<board::BasicBoard*>(routing_board), nullptr);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER)) {
                RulesFile::add_layer_rules(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<board::BasicBoard*>(routing_board));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PADSTACK)) {
                designformats::specctra::Library::read_padstack_scope(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<designformats::specctra::LayerStructure*>(layer_structure), java::narrow<designformats::specctra::CoordinateTransform*>(coordinate_transform), java::narrow<library::Padstacks*>(routing_board->library->padstacks));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA)) {
                RulesFile::read_via_info(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<board::BasicBoard*>(routing_board));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_RULE)) {
                RulesFile::read_via_rule(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<board::BasicBoard*>(routing_board));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLASS)) {
                RulesFile::read_net_class(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<designformats::specctra::LayerStructure*>(layer_structure), java::narrow<board::BasicBoard*>(routing_board));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::SNAP_ANGLE)) {
                board::AngleRestriction* snap_angle = java::narrow<board::AngleRestriction*>(designformats::specctra::Structure::read_snap_angle(java::narrow<designformats::specctra::Scanner*>(scanner)));
                if ((!java::fr_eq(snap_angle, nullptr))) {
                    routing_board->rules->set_trace_angle_restriction(java::narrow<board::AngleRestriction*>(snap_angle));
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::AUTOROUTE_SETTINGS)) {
                interactive::AutorouteSettings* autoroute_settings = java::narrow<interactive::AutorouteSettings*>(designformats::specctra::AutorouteSettings::read_scope(java::narrow<designformats::specctra::Scanner*>(scanner), java::narrow<designformats::specctra::LayerStructure*>(layer_structure)));
                if ((!java::fr_eq(autoroute_settings, nullptr))) {
                    (java::fr_assign(p_board_handling->settings->autoroute_settings, autoroute_settings));
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(scanner));
            }
        }
        if (!read_ok) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

void RulesFile::write_rules(designformats::specctra::WriteScopeParameter* p_par, QString p_design_name) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x72\x75\x6c\x65\x73\x20\x50\x43\x42\x20", 10));
    p_par->file->write(p_design_name);
    designformats::specctra::Structure::write_snap_angle(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<board::AngleRestriction*>(p_par->board->rules->get_trace_angle_restriction()));
    designformats::specctra::AutorouteSettings::write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<interactive::AutorouteSettings*>(p_par->autoroute_settings), java::narrow<board::LayerStructure*>(p_par->board->layer_structure), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    designformats::specctra::Rule::write_default_rule(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(0));
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->library->padstacks->count()) <= 0); ++i) {
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(p_par->board->library->padstacks->get(i));
        if ((!java::fr_eq(p_par->board->library->get_via_padstack(curr_padstack->name), nullptr))) {
            designformats::specctra::Library::write_padstack_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<library::Padstack*>(curr_padstack));
        }
    }
    designformats::specctra::Network::write_via_infos(java::narrow<rules::BoardRules*>(p_par->board->rules), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    designformats::specctra::Network::write_via_rules(java::narrow<rules::BoardRules*>(p_par->board->rules), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    designformats::specctra::Network::write_net_classes(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    p_par->file->end_scope();
}

void RulesFile::add_rules(java::util::Collection<designformats::specctra::Rule*>* p_rules, board::BasicBoard* p_board, QString p_layer_name) {
    int32_t layer_no = java::fr_num(-1);
    if ((!java::fr_eq(p_layer_name, nullptr))) {
        (java::fr_assign(layer_no, p_board->layer_structure->get_no(p_layer_name)));
        if ((java::fr_cmp(layer_no, 0) < 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x61\x64\x64\x5f\x72\x75\x6c\x65\x73\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 36));
        }
    }
    designformats::specctra::CoordinateTransform* coordinate_transform = java::narrow<designformats::specctra::CoordinateTransform*>(p_board->communication->coordinate_transform);
    QString string_quote = p_board->communication->specctra_parser_info->string_quote;
    for (auto* fr_fe_curr_rule : java::iterate(p_rules)) {
        designformats::specctra::Rule* curr_rule = java::narrow<designformats::specctra::Rule*>(fr_fe_curr_rule);
{
        if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule) != nullptr)) {
            double wire_width = java::fr_num(java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule)->value);
            int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round((coordinate_transform->dsn_to_board(wire_width) / 2))));
            if ((java::fr_cmp(layer_no, 0) < 0)) {
                p_board->rules->set_default_trace_half_widths(java::fr_num(trace_halfwidth));
            } else {
                p_board->rules->set_default_trace_half_width(java::fr_num(layer_no), java::fr_num(trace_halfwidth));
            }
        } else         if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule) != nullptr)) {
            designformats::specctra::Structure::set_clearance_rule(java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule)), java::fr_num(layer_no), java::narrow<designformats::specctra::CoordinateTransform*>(coordinate_transform), java::narrow<rules::BoardRules*>(p_board->rules), string_quote);
        }
    }
    }
}

bool RulesFile::add_layer_rules(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x61\x64\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x73\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
        return java::fr_num(false);
    }
    QString layer_string = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    while ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            if ((!java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET))) {
                java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x61\x64\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x73\x3a\x20\x28\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
                return java::fr_num(false);
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                java::util::Collection<designformats::specctra::Rule*>* curr_rules = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                RulesFile::add_rules(curr_rules, java::narrow<board::BasicBoard*>(p_board), layer_string);
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
            (java::fr_assign(next_token, p_scanner->next_token()));
        }
    return java::fr_num(true);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x73\x46\x69\x6c\x65\x2e\x61\x64\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x73\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return java::fr_num(false);
    }
}

bool RulesFile::read_via_info(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board) {
    rules::ViaInfo* curr_via_info = java::narrow<rules::ViaInfo*>(designformats::specctra::Network::read_via_info(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<board::BasicBoard*>(p_board)));
    if (java::fr_eq(curr_via_info, nullptr)) {
        return java::fr_num(false);
    }
    rules::ViaInfo* existing_via = java::narrow<rules::ViaInfo*>(p_board->rules->via_infos->get(curr_via_info->get_name()));
    if ((!java::fr_eq(existing_via, nullptr))) {
        p_board->rules->via_infos->remove(java::narrow<rules::ViaInfo*>(existing_via));
    }
    p_board->rules->via_infos->add(java::narrow<rules::ViaInfo*>(curr_via_info));
    return java::fr_num(true);
}

bool RulesFile::read_via_rule(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board) {
    java::util::Collection<QString>* via_rule = java::narrow<java::util::Collection<QString>*>(designformats::specctra::Network::read_via_rule(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<board::BasicBoard*>(p_board)));
    if (java::fr_eq(via_rule, nullptr)) {
        return java::fr_num(false);
    }
    designformats::specctra::Network::add_via_rule(via_rule, java::narrow<board::BasicBoard*>(p_board));
    return java::fr_num(true);
}

bool RulesFile::read_net_class(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, board::BasicBoard* p_board) {
    designformats::specctra::NetClass* curr_class = java::narrow<designformats::specctra::NetClass*>(designformats::specctra::NetClass::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
    if (java::fr_eq(curr_class, nullptr)) {
        return java::fr_num(false);
    }
    designformats::specctra::Network::insert_net_class(java::narrow<designformats::specctra::NetClass*>(curr_class), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::narrow<board::BasicBoard*>(p_board), java::narrow<designformats::specctra::CoordinateTransform*>(p_board->communication->coordinate_transform), java::fr_num(false));
    return java::fr_num(true);
}
}}
