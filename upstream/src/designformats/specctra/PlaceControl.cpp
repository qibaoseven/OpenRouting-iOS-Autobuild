#include "designformats/specctra/PlaceControl.h"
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
PlaceControl::PlaceControl() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x6c\x61\x63\x65\x5f\x63\x6f\x6e\x74\x72\x6f\x6c", 13)) {

}

bool PlaceControl::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    bool flip_style_rotate_first = java::fr_num(false);
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x63\x65\x43\x6f\x6e\x74\x72\x6f\x6c\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 47));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x63\x65\x43\x6f\x6e\x74\x72\x6f\x6c\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 47));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::FLIP_STYLE)) {
                (java::fr_assign(flip_style_rotate_first, this->read_flip_style_rotate_first(java::narrow<designformats::specctra::Scanner*>(p_par->scanner))));
            }
        }
    }
    if (flip_style_rotate_first) {
        p_par->board_handling->get_routing_board()->components->set_flip_style_rotate_first(java::fr_num(true));
    }
    return java::fr_num(true);
}

bool PlaceControl::read_flip_style_rotate_first(designformats::specctra::Scanner* p_scanner) {
    try {
    bool result = java::fr_num(false);
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (java::fr_eq(next_token, designformats::specctra::Keyword::ROTATE_FIRST)) {
        if (java::fr_eq(next_token, designformats::specctra::Keyword::ROTATE_FIRST)) {
            (java::fr_assign(result, true));
        }
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x66\x6c\x69\x70\x5f\x73\x74\x79\x6c\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 51));
        return java::fr_num(false);
    }
    return java::fr_num(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x53\x74\x72\x75\x63\x74\x75\x72\x65\x2e\x72\x65\x61\x64\x5f\x66\x6c\x69\x70\x5f\x73\x74\x79\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return java::fr_num(false);
    }
}
}}
