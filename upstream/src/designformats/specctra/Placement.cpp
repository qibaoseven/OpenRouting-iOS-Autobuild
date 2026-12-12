#include "designformats/specctra/Placement.h"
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
Placement::Placement() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74", 9)) {

}

void Placement::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74", 9));
    if (p_par->board->components->get_flip_style_rotate_first()) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x70\x6c\x61\x63\x65\x5f\x63\x6f\x6e\x74\x72\x6f\x6c\x20\x28\x66\x6c\x69\x70\x5f\x73\x74\x79\x6c\x65\x20\x72\x6f\x74\x61\x74\x65\x5f\x66\x69\x72\x73\x74\x29\x29", 41));
    }
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->library->packages->count()) <= 0); ++i) {
        designformats::specctra::Package::write_placement_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<library::Package*>(p_par->board->library->packages->get(java::fr_num(i))));
    }
    p_par->file->end_scope();
}
}}
