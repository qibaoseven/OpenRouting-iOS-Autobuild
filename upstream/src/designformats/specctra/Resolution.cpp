#include "designformats/specctra/Resolution.h"
#include "designformats/specctra/fr_package.h"
#include "board/Communication.h"
#include "board/Unit.h"
#include "datastructures/IndentFileWriter.h"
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
Resolution::Resolution() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x72\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e", 10)) {

}

bool Resolution::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_par->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return java::fr_num(false);
    }
    (java::fr_assign(p_par->unit, board::Unit::from_string(java::as_string(next_token))));
    if (java::fr_eq(p_par->unit, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x69\x74\x20\x6d\x69\x6c\x2c\x20\x69\x6e\x63\x68\x20\x6f\x72\x20\x6d\x6d\x20\x65\x78\x70\x65\x63\x74\x65\x64", 52));
        return java::fr_num(false);
    }
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 39));
        return java::fr_num(false);
    }
    (java::fr_assign(p_par->resolution, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    (java::fr_assign(next_token, p_par->scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 47));
        return java::fr_num(false);
    }
    return java::fr_num(true);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 45));
    return java::fr_num(false);
    }
}

void Resolution::write_scope(datastructures::IndentFileWriter* p_file, board::Communication* p_board_communication) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x72\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e\x20", 12));
    p_file->write(p_board_communication->unit->toString());
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Integer::toString(p_board_communication->resolution));
    p_file->write(QString::fromUtf8("\x29", 1));
}
}}
