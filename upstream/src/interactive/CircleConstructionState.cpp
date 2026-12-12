#include "interactive/CircleConstructionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "rules/BoardRules.h"
#include "board/AngleRestriction.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/FixedState.h"
#include "board/AngleRestriction.h"
#include "board/RoutingBoard.h"
#include "rules/BoardRules.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/ConvexShape.h"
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
CircleConstructionState::CircleConstructionState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->circle_radius = 0;
    this->observers_activated = false;
    (java::fr_assign(this->circle_center, p_location));
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CREATING_CIRCLE), p_location);
    }
}

CircleConstructionState::CircleConstructionState() {
    this->circle_radius = 0;
    this->observers_activated = false;
}

interactive::CircleConstructionState* CircleConstructionState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    p_board_handling->remove_ratsnest();
    return java::narrow<interactive::CircleConstructionState*>(new interactive::CircleConstructionState(p_location, p_parent_state, p_board_handling, p_logfile));
}

interactive::InteractiveState* CircleConstructionState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
    }
    return java::narrow<interactive::InteractiveState*>(this->complete());
}

interactive::InteractiveState* CircleConstructionState::mouse_moved() {
    interactive::InteractiveState::mouse_moved();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* CircleConstructionState::complete() {
    geometry::planar::IntPoint* center = java::narrow<geometry::planar::IntPoint*>(this->circle_center->round());
    int32_t radius = java::fr_num(static_cast<int32_t>(java::lang::Math::round(this->circle_radius)));
    int32_t layer = java::fr_num(this->hdlg->settings->layer);
    int32_t cl_class;
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board());
    (java::fr_assign(cl_class, rules::BoardRules::clearance_class_none()));
    bool construction_succeeded = java::fr_num((java::fr_cmp(this->circle_radius, 0) > 0));
    geometry::planar::ConvexShape* obstacle_shape = nullptr;
    if (construction_succeeded) {
        (java::fr_assign(obstacle_shape, new geometry::planar::Circle(center, radius)));
        if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(obstacle_shape, obstacle_shape->bounding_box()));
        } else         if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
            (java::fr_assign(obstacle_shape, obstacle_shape->bounding_octagon()));
        }
        (java::fr_assign(construction_succeeded, board->check_shape(obstacle_shape, layer, java::Array<int32_t>(0), cl_class)));
    }
    if (construction_succeeded) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x73\x75\x63\x63\x65\x73\x73\x66\x75\x6c\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 28)));
        (java::fr_assign(this->observers_activated, !this->hdlg->get_routing_board()->observers_active()));
        if (this->observers_activated) {
            this->hdlg->get_routing_board()->start_notify_observers();
        }
        board->generate_snapshot();
        board->insert_obstacle(obstacle_shape, layer, cl_class, board::FixedState::UNFIXED);
        if (this->observers_activated) {
            this->hdlg->get_routing_board()->end_notify_observers();
            (java::fr_assign(this->observers_activated, false));
        }
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x63\x61\x6e\x63\x65\x6c\x6c\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6f\x66\x5f\x6f\x76\x65\x72\x6c\x61\x70\x73", 37)));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* CircleConstructionState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    (java::fr_assign(this->circle_radius, circle_center->distance(java::narrow<geometry::planar::FloatPoint*>(p_point))));
    return java::narrow<interactive::InteractiveState*>(this);
}

void CircleConstructionState::draw(java::awt::Graphics* p_graphics) {
    geometry::planar::FloatPoint* current_mouse_position = java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position());
    if (java::fr_eq(current_mouse_position, nullptr)) {
        return;
    }
    (java::fr_assign(this->circle_radius, circle_center->distance(java::narrow<geometry::planar::FloatPoint*>(current_mouse_position))));
    this->hdlg->graphics_context->draw_circle(java::narrow<geometry::planar::FloatPoint*>(this->circle_center), java::fr_num(this->circle_radius), java::fr_num(300), java::fr_deref(java::awt::Color::gray), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(1));
}

java::swing::JPopupMenu* CircleConstructionState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_insert_cancel);
}

void CircleConstructionState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x6e\x67\x5f\x63\x69\x72\x63\x6c\x65", 15)));
}
}
