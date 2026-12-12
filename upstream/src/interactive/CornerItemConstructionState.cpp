#include "interactive/CornerItemConstructionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "board/AngleRestriction.h"
#include "board/AngleRestriction.h"
#include "geometry/planar/IntPoint.h"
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
CornerItemConstructionState::CornerItemConstructionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->corner_list = new java::util::LinkedList<geometry::planar::IntPoint*>();
    this->observers_activated = false;
    p_board_handling->remove_ratsnest();
}

CornerItemConstructionState::CornerItemConstructionState() {
    this->corner_list = new java::util::LinkedList<geometry::planar::IntPoint*>();
    this->observers_activated = false;
}

interactive::InteractiveState* CornerItemConstructionState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location)));
}

interactive::InteractiveState* CornerItemConstructionState::add_corner(geometry::planar::FloatPoint* p_location) {
    geometry::planar::IntPoint* location = java::narrow<geometry::planar::IntPoint*>(this->snap(java::narrow<geometry::planar::IntPoint*>(p_location->round())));
    this->corner_list->add(location);
    this->hdlg->repaint();
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
    }
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* CornerItemConstructionState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}

interactive::InteractiveState* CornerItemConstructionState::mouse_moved() {
    interactive::InteractiveState::mouse_moved();
    geometry::planar::IntPoint* curr_mouse_pos = java::narrow<geometry::planar::IntPoint*>(this->hdlg->get_current_mouse_position()->round());
    (java::fr_assign(this->snapped_mouse_position, this->snap(java::narrow<geometry::planar::IntPoint*>(curr_mouse_pos))->to_float()));
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

java::swing::JPopupMenu* CornerItemConstructionState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_corneritem_construction);
}

void CornerItemConstructionState::draw(java::awt::Graphics* p_graphics) {
    int32_t corner_count = java::fr_num(corner_list->size());
    if ((!java::fr_eq(this->snapped_mouse_position, nullptr))) {
        ++corner_count;
    }
    java::Array<geometry::planar::FloatPoint*> corners = java::Array<geometry::planar::FloatPoint*>(corner_count);
    java::util::Iterator<geometry::planar::IntPoint*>* it = java::narrow<java::util::Iterator<geometry::planar::IntPoint*>*>(corner_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, (corners.length - 1)) < 0); ++i) {
        (java::fr_assign(corners[i], java::narrow<geometry::planar::IntPoint*>(it->next())->to_float()));
    }
    if (java::fr_eq(this->snapped_mouse_position, nullptr)) {
        (java::fr_assign(corners[(corners.length - 1)], java::narrow<geometry::planar::IntPoint*>(it->next())->to_float()));
    } else {
        (java::fr_assign(corners[(corners.length - 1)], this->snapped_mouse_position));
    }
    this->hdlg->graphics_context->draw(corners, java::fr_num(300), java::fr_deref(java::awt::Color::gray), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(0.5));
}

void CornerItemConstructionState::add_corner_for_snap_angle() {
    if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NONE)) {
        return;
    }
    geometry::planar::IntPoint* first_corner = java::narrow<geometry::planar::IntPoint*>(corner_list->getFirst());
    geometry::planar::IntPoint* last_corner = java::narrow<geometry::planar::IntPoint*>(corner_list->getLast());
    geometry::planar::IntPoint* add_corner = nullptr;
    if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        (java::fr_assign(add_corner, last_corner->ninety_degree_corner(java::narrow<geometry::planar::IntPoint*>(first_corner), java::fr_num(true))));
    } else     if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
        (java::fr_assign(add_corner, last_corner->fortyfive_degree_corner(java::narrow<geometry::planar::IntPoint*>(first_corner), java::fr_num(true))));
    }
    if ((!java::fr_eq(add_corner, nullptr))) {
        corner_list->add(add_corner);
    }
}

geometry::planar::IntPoint* CornerItemConstructionState::snap(geometry::planar::IntPoint* p_point) {
    geometry::planar::IntPoint* result = nullptr;
    bool list_empty = java::fr_num(java::fr_eq(corner_list->size(), 0));
    if ((java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE) && !list_empty)) {
        geometry::planar::IntPoint* last_corner = java::narrow<geometry::planar::IntPoint*>(corner_list->getLast());
        (java::fr_assign(result, p_point->orthogonal_projection(java::narrow<geometry::planar::IntPoint*>(last_corner))));
    } else     if ((java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE) && !list_empty)) {
        geometry::planar::IntPoint* last_corner = java::narrow<geometry::planar::IntPoint*>(corner_list->getLast());
        (java::fr_assign(result, p_point->fortyfive_degree_projection(java::narrow<geometry::planar::IntPoint*>(last_corner))));
    } else {
        (java::fr_assign(result, p_point));
    }
    return java::narrow<geometry::planar::IntPoint*>(result);
}
}
