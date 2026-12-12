#include "interactive/CutoutRouteState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "board/Item.h"
#include "board/PolylineTrace.h"
#include "board/ShapeTraceEntries.h"
#include "board/PolylineTrace.h"
#include "board/Item.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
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
CutoutRouteState::CutoutRouteState(java::util::Collection<board::PolylineTrace*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::SelectRegionState(p_parent_state, p_board_handling, p_logfile) {
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CUTOUT_ROUTE));
    }
    (java::fr_assign(this->trace_list, p_item_list));
}

interactive::CutoutRouteState* CutoutRouteState::get_instance(java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    return java::narrow<interactive::CutoutRouteState*>(CutoutRouteState::get_instance(p_item_list, java::narrow<geometry::planar::FloatPoint*>(nullptr), java::narrow<interactive::InteractiveState*>(p_parent_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile)));
}

interactive::CutoutRouteState* CutoutRouteState::get_instance(java::util::Collection<board::Item*>* p_item_list, geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    p_board_handling->display_layer_messsage();
    java::util::Collection<board::PolylineTrace*>* item_list = java::narrow<java::util::Collection<board::PolylineTrace*>*>(new java::util::LinkedList<board::PolylineTrace*>());
    for (auto* fr_fe_curr_item : java::iterate(p_item_list)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((!curr_item->is_user_fixed() && (java::narrow<board::PolylineTrace*>(curr_item) != nullptr))) {
            item_list->add(java::narrow<board::PolylineTrace*>(curr_item));
        }
    }
    }
    interactive::CutoutRouteState* new_instance = java::narrow<interactive::CutoutRouteState*>(new interactive::CutoutRouteState(item_list, p_parent_state, p_board_handling, p_logfile));
    (java::fr_assign(new_instance->corner1, p_location));
    if (((!java::fr_eq(p_location, nullptr)) && (!java::fr_eq(new_instance->logfile, nullptr)))) {
        new_instance->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
    }
    new_instance->hdlg->screen_messages->set_status_message(new_instance->resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x6c\x65\x66\x74\x5f\x6d\x6f\x75\x73\x65\x5f\x62\x75\x74\x74\x6f\x6e\x5f\x74\x6f\x5f\x73\x65\x6c\x65\x63\x74\x5f\x63\x75\x74\x6f\x75\x74\x5f\x72\x65\x63\x74\x61\x6e\x67\x6c\x65", 49)));
    return java::narrow<interactive::CutoutRouteState*>(new_instance);
}

interactive::InteractiveState* CutoutRouteState::complete() {
    this->hdlg->screen_messages->set_status_message(QString());
    (java::fr_assign(corner2, this->hdlg->get_current_mouse_position()));
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(corner2));
    }
    this->cutout_route();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void CutoutRouteState::cutout_route() {
    if ((java::fr_eq(this->corner1, nullptr) || java::fr_eq(this->corner2, nullptr))) {
        return;
    }
    this->hdlg->get_routing_board()->generate_snapshot();
    geometry::planar::IntPoint* p1 = java::narrow<geometry::planar::IntPoint*>(this->corner1->round());
    geometry::planar::IntPoint* p2 = java::narrow<geometry::planar::IntPoint*>(this->corner2->round());
    geometry::planar::IntBox* cut_box = java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(java::lang::Math::min(p1->x, p2->x), java::lang::Math::min(p1->y, p2->y), java::lang::Math::max(p1->x, p2->x), java::lang::Math::max(p1->y, p2->y)));
    java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
    for (auto* fr_fe_curr_trace : java::iterate(this->trace_list)) {
        board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(fr_fe_curr_trace);
{
        board::ShapeTraceEntries::cutout_trace(curr_trace, cut_box, 0);
        for (int32_t i = 0; (java::fr_cmp(i, curr_trace->net_count()) < 0); ++i) {
            changed_nets->add(curr_trace->get_net_no(i));
        }
    }
    }
    for (auto* fr_fe_changed_net : java::iterate(changed_nets)) {
        java::lang::Integer* changed_net = java::narrow<java::lang::Integer*>(fr_fe_changed_net);
{
        this->hdlg->update_ratsnest(java::fr_num(changed_net));
    }
    }
}

void CutoutRouteState::draw(java::awt::Graphics* p_graphics) {
    if (java::fr_eq(this->trace_list, nullptr)) {
        return;
    }
    for (auto* fr_fe_curr_trace : java::iterate(this->trace_list)) {
        board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(fr_fe_curr_trace);
{
        curr_trace->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context), this->hdlg->graphics_context->get_hilight_color(), java::fr_num(this->hdlg->graphics_context->get_hilight_color_intensity()));
    }
    }
    interactive::SelectRegionState::draw(p_graphics);
}
}
