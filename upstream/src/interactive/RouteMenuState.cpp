#include "interactive/RouteMenuState.h"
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
RouteMenuState::RouteMenuState(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::MenuState(p_board_handling, p_logfile) {

}

interactive::RouteMenuState* RouteMenuState::get_instance(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::RouteMenuState* new_state = java::narrow<interactive::RouteMenuState*>(new interactive::RouteMenuState(p_board_handling, p_logfile));
    return java::narrow<interactive::RouteMenuState*>(new_state);
}

interactive::InteractiveState* RouteMenuState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(interactive::RouteState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile)));
}

void RouteMenuState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(QString::fromUtf8("\x20\x69\x6e\x20\x72\x6f\x75\x74\x65\x20\x6d\x65\x6e\x75", 14));
}

QString RouteMenuState::get_help_id() {
    return QString::fromUtf8("\x4d\x65\x6e\x75\x53\x74\x61\x74\x65\x5f\x52\x6f\x75\x74\x65\x4d\x65\x6e\x75\x53\x74\x61\x74\x65", 24);
}
}
