#include "interactive/SelectMenuState.h"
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
SelectMenuState::SelectMenuState(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::MenuState(p_board_handling, p_logfile) {

}

interactive::SelectMenuState* SelectMenuState::get_instance(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::SelectMenuState* new_state = java::narrow<interactive::SelectMenuState*>(new interactive::SelectMenuState(p_board_handling, p_logfile));
    return java::narrow<interactive::SelectMenuState*>(new_state);
}

interactive::InteractiveState* SelectMenuState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this->select_items(java::narrow<geometry::planar::FloatPoint*>(p_location)));
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* SelectMenuState::mouse_dragged(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(interactive::SelectItemsInRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile)));
}

void SelectMenuState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x69\x6e\x5f\x73\x65\x6c\x65\x63\x74\x5f\x6d\x65\x6e\x75", 14)));
}

QString SelectMenuState::get_help_id() {
    return QString::fromUtf8("\x4d\x65\x6e\x75\x53\x74\x61\x74\x65\x5f\x53\x65\x6c\x65\x63\x74\x4d\x65\x6e\x75\x53\x74\x61\x74\x65", 25);
}
}
