#include <iostream>
#include "designformats/specctra/ScopeKeyword.h"
#include "designformats/specctra/fr_package.h"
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
ScopeKeyword::ScopeKeyword(QString p_name) : designformats::specctra::Keyword(p_name) {

}

bool ScopeKeyword::skip_scope(designformats::specctra::Scanner* p_scanner) {
    int32_t open_bracked_count = java::fr_num(1);
    while ((java::fr_cmp(open_bracked_count, 0) > 0)) {
            p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
            java::lang::Object* curr_token = nullptr;
            try {
            (java::fr_assign(curr_token, p_scanner->next_token()));
            } catch (java::lang::Exception* e) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x63\x6f\x70\x65\x4b\x65\x79\x77\x6f\x72\x64\x2e\x73\x6b\x69\x70\x5f\x73\x63\x6f\x70\x65\x3a\x20\x45\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
            java::lang::System::out.println(e);
            return java::fr_num(false);
            }
            if (java::fr_eq(curr_token, nullptr)) {
                return java::fr_num(false);
            }
            if (java::fr_eq(curr_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
                ++open_bracked_count;
            } else             if (java::fr_eq(curr_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
                --open_bracked_count;
            }
        }
    return java::fr_num(true);
}

bool ScopeKeyword::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x63\x6f\x70\x65\x4b\x65\x79\x77\x6f\x72\x64\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 47));
        java::lang::System::out.println(e);
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(true);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            designformats::specctra::ScopeKeyword* next_scope = nullptr;
            if ((java::narrow<designformats::specctra::ScopeKeyword*>(next_token) != nullptr)) {
                (java::fr_assign(next_scope, java::narrow<designformats::specctra::ScopeKeyword*>(next_token)));
                // Unbuffered so the line survives if the read crashes on a
                // malformed board: the last scope printed is the one that died.
                std::cerr << "dsn: reading scope [" << java::narrow<designformats::specctra::ScopeKeyword*>(next_token)->get_name().toStdString() << "]\n";
                if (!next_scope->read_scope(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par))) {
                    return java::fr_num(false);
                }
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    return java::fr_num(true);
}
}}
