#include "interactive/MakeSpaceState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "board/AngleRestriction.h"
#include "board/BasicBoard.h"
#include "board/BasicBoard.h"
#include "board/AngleRestriction.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/Nets.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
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
MakeSpaceState::MakeSpaceState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::DragState(p_location, p_parent_state, p_board_handling, p_logfile) {
    java::Array<int32_t> shove_trace_width_arr = java::Array<int32_t>(this->hdlg->get_routing_board()->get_layer_count());
    java::Array<int8_t> layer_active_arr = java::Array<bool>(shove_trace_width_arr.length);
    int32_t shove_trace_width = java::fr_num(java::lang::Math::min(100, (this->hdlg->get_routing_board()->get_min_trace_half_width() / 10)));
    (java::fr_assign(shove_trace_width, java::lang::Math::max(shove_trace_width, 5)));
    for (int32_t i = 0; (java::fr_cmp(i, shove_trace_width_arr.length) < 0); ++i) {
        (java::fr_assign(shove_trace_width_arr[i], shove_trace_width));
        (java::fr_assign(layer_active_arr[i], true));
    }
    java::Array<int32_t> route_net_no_arr = java::Array<int32_t>(1);
    (java::fr_assign(route_net_no_arr[0], rules::Nets::hidden_net_no));
    (java::fr_assign(this->route, new interactive::Route(p_location->round(), this->hdlg->settings->layer, shove_trace_width_arr, layer_active_arr, route_net_no_arr, 0, rules::ViaRule::EMPTY, true, this->hdlg->settings->trace_pull_tight_region_width, this->hdlg->settings->trace_pull_tight_accuracy, nullptr, nullptr, this->hdlg->get_routing_board(), false, false, false, this->hdlg->settings->hilight_routing_obstacle)));
}

interactive::InteractiveState* MakeSpaceState::move_to(geometry::planar::FloatPoint* p_to_location) {
    if (!something_dragged) {
        (java::fr_assign(this->observers_activated, !this->hdlg->get_routing_board()->observers_active()));
        if (this->observers_activated) {
            this->hdlg->get_routing_board()->start_notify_observers();
        }
        this->hdlg->get_routing_board()->generate_snapshot();
        if ((!java::fr_eq(logfile, nullptr))) {
            this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::MAKING_SPACE), previous_location);
        }
        (java::fr_assign(something_dragged, true));
    }
    route->next_corner(java::narrow<geometry::planar::FloatPoint*>(p_to_location));
    geometry::planar::Point* route_end = java::narrow<geometry::planar::Point*>(route->get_last_corner());
    if ((java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NONE) && !route_end->equals(p_to_location->round()))) {
        this->hdlg->move_mouse(java::narrow<geometry::planar::FloatPoint*>(route_end->to_float()));
    }
    this->hdlg->recalculate_length_violations();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* MakeSpaceState::button_released() {
    int32_t delete_net_no = java::fr_num(rules::Nets::hidden_net_no);
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(this->hdlg->get_routing_board());
    board->remove_items(board->get_connectable_items(java::fr_num(delete_net_no)), java::fr_num(false));
    if (this->observers_activated) {
        this->hdlg->get_routing_board()->end_notify_observers();
        (java::fr_assign(this->observers_activated, false));
    }
    if (((!java::fr_eq(logfile, nullptr)) && something_dragged)) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    this->hdlg->show_ratsnest();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void MakeSpaceState::draw(java::awt::Graphics* p_graphics) {
    if ((!java::fr_eq(this->route, nullptr))) {
        route->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context));
    }
}
}
