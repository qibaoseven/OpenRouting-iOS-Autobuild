#include "designformats/specctra/Parser.h"
#include "designformats/specctra/fr_package.h"
#include "board/Communication.h"
#include "board/Communication.h"
#include "board/Communication.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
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
Parser::Parser() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x61\x72\x73\x65\x72", 6)) {

}

bool Parser::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 41));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 41));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        bool read_ok = java::fr_num(true);
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::STRING_QUOTE)) {
                QString quote_char = this->read_quote_char(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
                if (java::fr_eq(quote_char, nullptr)) {
                    return java::fr_num(false);
                }
                (java::fr_assign(p_par->string_quote, quote_char));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::HOST_CAD)) {
                (java::fr_assign(p_par->host_cad, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::HOST_VERSION)) {
                (java::fr_assign(p_par->host_version, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CONSTANT)) {
                java::Array<QString> curr_constant = this->read_constant(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
                if ((!java::fr_eq(curr_constant, nullptr))) {
                    p_par->constants->add(curr_constant);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::WRITE_RESOLUTION)) {
                (java::fr_assign(p_par->write_resolution, this->read_write_solution(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::GENERATED_BY_FREEROUTE)) {
                (java::fr_assign(p_par->dsn_file_generated_by_host, false));
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
        if (!read_ok) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

board::Communication_SpecctraParserInfo_WriteResolution* Parser::read_write_solution(designformats::specctra::ReadScopeParameter* p_par) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_par->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x77\x72\x69\x74\x65\x5f\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    QString resolution_string = java::as_string(next_token);
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x77\x72\x69\x74\x65\x5f\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x3a\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x78\x70\x65\x63\x74\x65\x64", 53));
        return nullptr;
    }
    int32_t resolution_value = java::fr_num(java::narrow<java::lang::Integer*>(next_token));
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x77\x72\x69\x74\x65\x5f\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x5f\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 52));
        return nullptr;
    }
    return java::narrow<board::Communication_SpecctraParserInfo_WriteResolution*>(new board::Communication_SpecctraParserInfo_WriteResolution(resolution_string, resolution_value));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x77\x72\x69\x74\x65\x5f\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
    return nullptr;
    }
}

java::Array<QString> Parser::read_constant(designformats::specctra::ReadScopeParameter* p_par) {
    try {
    java::Array<QString> result = java::Array<QString>(2);
    p_par->scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_par->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x73\x74\x61\x6e\x74\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return {};
    }
    (java::fr_assign(result[0], java::as_string(next_token)));
    p_par->scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x73\x74\x61\x6e\x74\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return {};
    }
    (java::fr_assign(result[1], java::as_string(next_token)));
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x73\x74\x61\x6e\x74\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x5f\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return {};
    }
    return result;
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x63\x6f\x6e\x73\x74\x61\x6e\x74\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    return {};
    }
}

void Parser::write_scope(datastructures::IndentFileWriter* p_file, board::Communication_SpecctraParserInfo* p_parser_info, datastructures::IdentifierType* p_identifier_type, bool p_reduced) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x61\x72\x73\x65\x72", 6));
    if (!p_reduced) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x73\x74\x72\x69\x6e\x67\x5f\x71\x75\x6f\x74\x65\x20", 14));
        p_file->write(p_parser_info->string_quote);
        p_file->write(QString::fromUtf8("\x29", 1));
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x73\x70\x61\x63\x65\x5f\x69\x6e\x5f\x71\x75\x6f\x74\x65\x64\x5f\x74\x6f\x6b\x65\x6e\x73\x20\x6f\x6e\x29", 27));
    }
    if ((!java::fr_eq(p_parser_info->host_cad, nullptr))) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x68\x6f\x73\x74\x5f\x63\x61\x64\x20", 10));
        p_identifier_type->write(p_parser_info->host_cad, java::narrow<java::io::OutputStreamWriter*>(p_file));
        p_file->write(QString::fromUtf8("\x29", 1));
    }
    if ((!java::fr_eq(p_parser_info->host_version, nullptr))) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x68\x6f\x73\x74\x5f\x76\x65\x72\x73\x69\x6f\x6e\x20", 14));
        p_identifier_type->write(p_parser_info->host_version, java::narrow<java::io::OutputStreamWriter*>(p_file));
        p_file->write(QString::fromUtf8("\x29", 1));
    }
    if ((!java::fr_eq(p_parser_info->constants, nullptr))) {
        for (auto fr_fe_curr_constant : java::iterate(p_parser_info->constants)) {
            java::Array<QString> curr_constant = java::narrow<java::Array<QString>>(fr_fe_curr_constant);
{
            p_file->new_line();
            p_file->write(QString::fromUtf8("\x28\x63\x6f\x6e\x73\x74\x61\x6e\x74\x20", 10));
            for (int32_t i = 0; (java::fr_cmp(i, curr_constant.length) < 0); ++i) {
                p_identifier_type->write(curr_constant[i], java::narrow<java::io::OutputStreamWriter*>(p_file));
                p_file->write(QString::fromUtf8("\x20", 1));
            }
            p_file->write(QString::fromUtf8("\x29", 1));
        }
        }
    }
    if ((!java::fr_eq(p_parser_info->write_resolution, nullptr))) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x77\x72\x69\x74\x65\x5f\x72\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x20", 18));
        p_file->write(p_parser_info->write_resolution->char_name.mid(0, (1)-(0)));
        p_file->write(QString::fromUtf8("\x20", 1));
        java::lang::Integer* positive_int = java::lang::Integer::valueOf(java::fr_num(p_parser_info->write_resolution->positive_int));
        p_file->write(positive_int->toString());
        p_file->write(QString::fromUtf8("\x29", 1));
    }
    if (!p_reduced) {
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x67\x65\x6e\x65\x72\x61\x74\x65\x64\x5f\x62\x79\x5f\x66\x72\x65\x65\x72\x6f\x75\x74\x65\x29", 24));
    }
    p_file->end_scope();
}

QString Parser::read_quote_char(designformats::specctra::Scanner* p_scanner) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x71\x75\x6f\x74\x65\x5f\x63\x68\x61\x72\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 39));
        return QString();
    }
    QString result = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x71\x75\x6f\x74\x65\x5f\x63\x68\x61\x72\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
        return QString();
    }
    return result;
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x73\x65\x72\x2e\x72\x65\x61\x64\x5f\x71\x75\x6f\x74\x65\x5f\x63\x68\x61\x72\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 46));
    return QString();
    }
}
}}
