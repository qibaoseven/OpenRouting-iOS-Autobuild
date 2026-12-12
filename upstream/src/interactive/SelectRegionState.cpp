#include "interactive/SelectRegionState.h"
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
SelectRegionState::SelectRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->corner1 = nullptr;
    this->corner2 = nullptr;

}

SelectRegionState::SelectRegionState() {
    this->corner1 = nullptr;
    this->corner2 = nullptr;
}

interactive::InteractiveState* SelectRegionState::button_released() {
    this->hdlg->screen_messages->set_status_message(QString());
    return java::narrow<interactive::InteractiveState*>(this->complete());
}

interactive::InteractiveState* SelectRegionState::mouse_dragged(geometry::planar::FloatPoint* p_point) {
    if (java::fr_eq(this->corner1, nullptr)) {
        (java::fr_assign(this->corner1, p_point));
        if ((!java::fr_eq(logfile, nullptr))) {
            this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(this->corner1));
        }
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

void SelectRegionState::draw(java::awt::Graphics* p_graphics) {
    this->return_state->draw(java::narrow<java::awt::Graphics*>(p_graphics));
    geometry::planar::FloatPoint* current_mouse_position = java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position());
    if ((java::fr_eq(this->corner1, nullptr) || java::fr_eq(current_mouse_position, nullptr))) {
        return;
    }
    (java::fr_assign(this->corner2, current_mouse_position));
    this->hdlg->graphics_context->draw_rectangle(java::narrow<geometry::planar::FloatPoint*>(this->corner1), java::narrow<geometry::planar::FloatPoint*>(this->corner2), java::fr_num(1), java::fr_deref(java::awt::Color::white), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(1));
}
}
