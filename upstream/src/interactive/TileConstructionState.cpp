#include "interactive/TileConstructionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/TileShape.h"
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
#include "geometry/planar/Side.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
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
TileConstructionState::TileConstructionState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::CornerItemConstructionState(p_parent_state, p_board_handling, p_logfile) {
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CREATING_TILE));
    }
    this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
}

interactive::TileConstructionState* TileConstructionState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    return java::narrow<interactive::TileConstructionState*>(new interactive::TileConstructionState(p_location, p_parent_state, p_board_handling, p_logfile));
}

interactive::InteractiveState* TileConstructionState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    interactive::CornerItemConstructionState::left_button_clicked(p_location);
    this->remove_concave_corners();
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* TileConstructionState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this->left_button_clicked(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}

interactive::InteractiveState* TileConstructionState::complete() {
    this->remove_concave_corners_at_close();
    int32_t corner_count = java::fr_num(this->corner_list->size());
    bool construction_succeeded = java::fr_num((java::fr_cmp(corner_count, 2) > 0));
    if (construction_succeeded) {
        java::Array<geometry::planar::Line*> edge_lines = java::Array<geometry::planar::Line*>(corner_count);
        java::util::Iterator<geometry::planar::IntPoint*>* it = java::narrow<java::util::Iterator<geometry::planar::IntPoint*>*>(this->corner_list->iterator());
        geometry::planar::IntPoint* first_corner = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(it->next()));
        geometry::planar::IntPoint* prev_corner = java::narrow<geometry::planar::IntPoint*>(first_corner);
        for (int32_t i = 0; (java::fr_cmp(i, (corner_count - 1)) < 0); ++i) {
            geometry::planar::IntPoint* next_corner = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(it->next()));
            (java::fr_assign(edge_lines[i], new geometry::planar::Line(prev_corner, next_corner)));
            (java::fr_assign(prev_corner, next_corner));
        }
        (java::fr_assign(edge_lines[(corner_count - 1)], new geometry::planar::Line(prev_corner, first_corner)));
        geometry::planar::TileShape* obstacle_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(edge_lines));
        board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board());
        int32_t layer = java::fr_num(this->hdlg->settings->layer);
        int32_t cl_class = java::fr_num(rules::BoardRules::clearance_class_none());
        (java::fr_assign(construction_succeeded, board->check_shape(obstacle_shape, layer, java::Array<int32_t>(0), cl_class)));
        if (construction_succeeded) {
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
        }
    }
    if (construction_succeeded) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x73\x75\x63\x63\x65\x73\x73\x66\x75\x6c\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 28)));
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74\x5f\x63\x61\x6e\x63\x65\x6c\x6c\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6f\x66\x5f\x6f\x76\x65\x72\x6c\x61\x70\x73", 37)));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void TileConstructionState::remove_concave_corners() {
    java::Array<geometry::planar::IntPoint*> corner_arr = java::Array<geometry::planar::IntPoint*>(this->corner_list->size());
    java::util::Iterator<geometry::planar::IntPoint*>* it = java::narrow<java::util::Iterator<geometry::planar::IntPoint*>*>(this->corner_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(corner_arr[i], java::narrow<geometry::planar::IntPoint*>(it->next())));
    }
    int32_t new_length = java::fr_num(corner_arr.length);
    if ((java::fr_cmp(new_length, 3) < 0)) {
        return;
    }
    geometry::planar::IntPoint* last_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[(new_length - 1)]);
    geometry::planar::IntPoint* curr_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[(new_length - 2)]);
    while ((java::fr_cmp(new_length, 2) > 0)) {
            geometry::planar::IntPoint* prev_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[(new_length - 3)]);
            geometry::planar::Side* last_corner_side = java::narrow<geometry::planar::Side*>(last_corner->side_of(prev_corner, curr_corner));
            if (java::fr_eq(last_corner_side, geometry::planar::Side::ON_THE_LEFT)) {
                break;
            }
            if ((!java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE))) {
                (java::fr_assign(corner_arr[(new_length - 2)], last_corner));
            }
            --new_length;
            if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
                geometry::planar::IntPoint* prev_prev_corner = nullptr;
                if ((java::fr_cmp(new_length, 3) >= 0)) {
                    (java::fr_assign(prev_prev_corner, corner_arr[(new_length - 3)]));
                }
                if (((!java::fr_eq(prev_prev_corner, nullptr)) && java::fr_eq(prev_prev_corner->x, prev_corner->x))) {
                    (java::fr_assign(corner_arr[(new_length - 2)], new geometry::planar::IntPoint(prev_corner->x, last_corner->y)));
                } else {
                    (java::fr_assign(corner_arr[(new_length - 2)], new geometry::planar::IntPoint(last_corner->x, prev_corner->y)));
                }
            }
            (java::fr_assign(curr_corner, prev_corner));
        }
    if ((java::fr_cmp(new_length, corner_arr.length) < 0)) {
        (java::fr_assign(corner_list, new java::util::LinkedList<geometry::planar::IntPoint*>()));
        for (int32_t i = 0; (java::fr_cmp(i, new_length) < 0); ++i) {
            this->corner_list->add(corner_arr[i]);
        }
    }
}

void TileConstructionState::remove_concave_corners_at_close() {
    this->add_corner_for_snap_angle();
    if ((java::fr_cmp(this->corner_list->size(), 4) < 0)) {
        return;
    }
    java::Array<geometry::planar::IntPoint*> corner_arr = java::Array<geometry::planar::IntPoint*>(this->corner_list->size());
    java::util::Iterator<geometry::planar::IntPoint*>* it = java::narrow<java::util::Iterator<geometry::planar::IntPoint*>*>(this->corner_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(corner_arr[i], java::narrow<geometry::planar::IntPoint*>(it->next())));
    }
    int32_t new_length = java::fr_num(corner_arr.length);
    geometry::planar::IntPoint* first_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[0]);
    geometry::planar::IntPoint* second_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[1]);
    while ((java::fr_cmp(new_length, 3) > 0)) {
            geometry::planar::IntPoint* last_corner = java::narrow<geometry::planar::IntPoint*>(corner_arr[(new_length - 1)]);
            if ((!java::fr_eq(last_corner->side_of(second_corner, first_corner), geometry::planar::Side::ON_THE_LEFT))) {
                break;
            }
            --new_length;
        }
    if ((!java::fr_eq(new_length, corner_arr.length))) {
        (java::fr_assign(corner_list, new java::util::LinkedList<geometry::planar::IntPoint*>()));
        for (int32_t i = 0; (java::fr_cmp(i, new_length) < 0); ++i) {
            this->corner_list->add(corner_arr[i]);
        }
        this->add_corner_for_snap_angle();
    }
}

void TileConstructionState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x67\x5f\x74\x69\x6c\x65", 12)));
}
}
