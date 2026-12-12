#include "interactive/StitchRouteState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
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
StitchRouteState::StitchRouteState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::RouteState(p_parent_state, p_board_handling, p_logfile) {

}

interactive::InteractiveState* StitchRouteState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location)));
}

interactive::InteractiveState* StitchRouteState::add_corner(geometry::planar::FloatPoint* p_location) {
    this->hdlg->get_routing_board()->generate_snapshot();
    return java::narrow<interactive::InteractiveState*>(interactive::RouteState::add_corner(p_location));
}

interactive::InteractiveState* StitchRouteState::mouse_moved() {
    interactive::RouteState::mouse_moved();
    this->route->calc_nearest_target_point(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()));
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

java::swing::JPopupMenu* StitchRouteState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_stitch_route);
}

QString StitchRouteState::get_help_id() {
    return QString::fromUtf8("\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65\x5f\x53\x74\x69\x74\x63\x68\x69\x6e\x67\x52\x6f\x75\x74\x65\x53\x74\x61\x74\x65", 30);
}

void StitchRouteState::draw(java::awt::Graphics* p_graphics) {
    interactive::RouteState::draw(p_graphics);
    if (java::fr_eq(route, nullptr)) {
        return;
    }
    java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
    (java::fr_assign(draw_points[0], this->route->get_last_corner()->to_float()));
    (java::fr_assign(draw_points[1], this->hdlg->get_current_mouse_position()));
    java::awt::Color draw_color = this->hdlg->graphics_context->get_hilight_color();
    double display_width = java::fr_num(this->hdlg->get_trace_halfwidth(java::fr_num(route->net_no_arr[0]), java::fr_num(this->hdlg->settings->layer)));
    int32_t clearance_draw_width = java::fr_num(50);
    double radius_with_clearance = java::fr_num(display_width);
    rules::NetClass* default_net_class = java::narrow<rules::NetClass*>(this->hdlg->get_routing_board()->rules->get_default_net_class());
    int32_t cl_class = java::fr_num(default_net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::TRACE)));
    (radius_with_clearance += this->hdlg->get_routing_board()->clearance_value(cl_class, cl_class, this->hdlg->settings->layer));
    this->hdlg->graphics_context->draw(draw_points, java::fr_num(display_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(0.5));
    this->hdlg->graphics_context->draw_circle(java::narrow<geometry::planar::FloatPoint*>(draw_points[1]), java::fr_num(radius_with_clearance), java::fr_num(clearance_draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(0.5));
}
}
