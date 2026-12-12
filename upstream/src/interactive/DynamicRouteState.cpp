#include "interactive/DynamicRouteState.h"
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
DynamicRouteState::DynamicRouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::RouteState(p_parent_state, p_board_handling, p_logfile) {

}

interactive::InteractiveState* DynamicRouteState::mouse_moved() {
    interactive::RouteState::mouse_moved();
    return java::narrow<interactive::InteractiveState*>(this->add_corner(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position())));
}

interactive::InteractiveState* DynamicRouteState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    if (this->observers_activated) {
        this->hdlg->get_routing_board()->end_notify_observers();
        (java::fr_assign(this->observers_activated, false));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    for (auto fr_fe_curr_net_no : java::iterate(this->route->net_no_arr)) {
        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
        this->hdlg->update_ratsnest(java::fr_num(curr_net_no));
    }
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* DynamicRouteState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* curr_return_state = java::narrow<interactive::InteractiveState*>(this);
    if (java::fr_eq(p_key_char, 's')) {
        this->hdlg->generate_snapshot();
    } else {
        (java::fr_assign(curr_return_state, interactive::RouteState::key_typed(p_key_char)));
    }
    return java::narrow<interactive::InteractiveState*>(curr_return_state);
}

java::swing::JPopupMenu* DynamicRouteState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_dynamic_route);
}

QString DynamicRouteState::get_help_id() {
    return QString::fromUtf8("\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65\x5f\x44\x79\x6e\x61\x6d\x69\x63\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65", 28);
}
}
