#include "interactive/ZoomRegionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/FloatPoint.h"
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

namespace interactive {
ZoomRegionState::ZoomRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::SelectRegionState(p_parent_state, p_board_handling, p_logfile) {
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ZOOM_FRAME));
    }
}

interactive::ZoomRegionState* ZoomRegionState::get_instance(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    return java::narrow<interactive::ZoomRegionState*>(ZoomRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(nullptr), java::narrow<interactive::InteractiveState*>(p_parent_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile)));
}

interactive::ZoomRegionState* ZoomRegionState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::ZoomRegionState* new_instance = java::narrow<interactive::ZoomRegionState*>(new interactive::ZoomRegionState(p_parent_state, p_board_handling, p_logfile));
    (java::fr_assign(new_instance->corner1, p_location));
    new_instance->hdlg->screen_messages->set_status_message(new_instance->resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x6c\x65\x66\x74\x5f\x6d\x6f\x75\x73\x65\x5f\x62\x75\x74\x74\x6f\x6e\x5f\x74\x6f\x5f\x63\x72\x65\x61\x74\x65\x5f\x72\x65\x67\x69\x6f\x6e\x5f\x74\x6f\x5f\x64\x69\x73\x70\x6c\x61\x79", 50)));
    return java::narrow<interactive::ZoomRegionState*>(new_instance);
}

interactive::InteractiveState* ZoomRegionState::complete() {
    (java::fr_assign(corner2, this->hdlg->get_current_mouse_position()));
    this->zoom_region();
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(corner2));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void ZoomRegionState::zoom_region() {
    if ((java::fr_eq(corner1, nullptr) || java::fr_eq(corner2, nullptr))) {
        return;
    }
    java::awt::geom::Point2D* sc_corner1 = java::narrow<java::awt::geom::Point2D*>(this->hdlg->graphics_context->coordinate_transform->board_to_screen(corner1));
    java::awt::geom::Point2D* sc_corner2 = java::narrow<java::awt::geom::Point2D*>(this->hdlg->graphics_context->coordinate_transform->board_to_screen(corner2));
    this->hdlg->get_panel()->zoom_frame(java::narrow<java::awt::geom::Point2D*>(sc_corner1), java::narrow<java::awt::geom::Point2D*>(sc_corner2));
}
}
