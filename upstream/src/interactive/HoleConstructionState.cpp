#include "interactive/HoleConstructionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/Shape.h"
#include "board/ObstacleArea.h"
#include "board/ItemSelectionFilter.h"
#include "board/FixedState.h"
#include "board/ObstacleArea.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/Polygon.h"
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
HoleConstructionState::HoleConstructionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::CornerItemConstructionState(p_parent_state, p_board_handling, p_logfile) {
    this->item_to_modify = nullptr;

}

HoleConstructionState::HoleConstructionState() {
    this->item_to_modify = nullptr;
}

interactive::HoleConstructionState* HoleConstructionState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::HoleConstructionState* new_instance = java::narrow<interactive::HoleConstructionState*>(new interactive::HoleConstructionState(p_parent_state, p_board_handling, p_logfile));
    if (!new_instance->start_ok(java::narrow<geometry::planar::FloatPoint*>(p_location))) {
        (java::fr_assign(new_instance, nullptr));
    }
    return java::narrow<interactive::HoleConstructionState*>(new_instance);
}

bool HoleConstructionState::start_ok(geometry::planar::FloatPoint* p_location) {
    geometry::planar::IntPoint* pick_location = java::narrow<geometry::planar::IntPoint*>(p_location->round());
    java::Array<board::ItemSelectionFilter_SelectableChoices*> selectable_choices = {board::ItemSelectionFilter_SelectableChoices::KEEPOUT, board::ItemSelectionFilter_SelectableChoices::VIA_KEEPOUT, board::ItemSelectionFilter_SelectableChoices::CONDUCTION};
    board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(selectable_choices));
    java::util::Collection<board::Item*>* found_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->get_routing_board()->pick_items(pick_location, this->hdlg->settings->layer, selection_filter));
    if ((!java::fr_eq(found_items->size(), 1))) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x69\x74\x65\x6d\x5f\x66\x6f\x75\x6e\x64\x5f\x66\x6f\x72\x5f\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65", 29)));
        return java::fr_num(false);
    }
    board::Item* found_item = java::narrow<board::Item*>(java::narrow<board::Item*>(found_items->iterator()->next()));
    if (!(java::narrow<board::ObstacleArea*>(found_item) != nullptr)) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x61\x72\x65\x61\x5f\x66\x6f\x75\x6e\x64\x5f\x66\x6f\x72\x5f\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65", 38)));
        return java::fr_num(false);
    }
    (java::fr_assign(this->item_to_modify, java::narrow<board::ObstacleArea*>(found_item)));
    if ((java::narrow<geometry::planar::Circle*>(item_to_modify->get_area()) != nullptr)) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65\x5f\x74\x6f\x5f\x63\x69\x72\x63\x6c\x65\x5f\x6e\x6f\x74\x5f\x79\x65\x74\x5f\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 41)));
        return java::fr_num(false);
    }
    if ((!java::fr_eq(this->logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::ADDING_HOLE));
    }
        this->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
        return java::fr_num(true);
    }

interactive::InteractiveState* HoleConstructionState::left_button_clicked(geometry::planar::FloatPoint* p_next_corner) {
    if (java::fr_eq(this->item_to_modify, nullptr)) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    if (item_to_modify->get_area()->contains(p_next_corner)) {
        interactive::CornerItemConstructionState::add_corner(p_next_corner);
        this->hdlg->repaint();
    }
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* HoleConstructionState::complete() {
    if (java::fr_eq(this->item_to_modify, nullptr)) {
        return java::narrow<interactive::InteractiveState*>(this->return_state);
    }
    this->add_corner_for_snap_angle();
    int32_t corner_count = java::fr_num(this->corner_list->size());
    bool construction_succeeded = java::fr_num((java::fr_cmp(corner_count, 2) > 0));
    java::Array<geometry::planar::PolylineShape*> new_holes = nullptr;
    geometry::planar::PolylineShape* new_border = nullptr;
    if (construction_succeeded) {
        geometry::planar::Area* obs_area = java::narrow<geometry::planar::Area*>(item_to_modify->get_area());
        java::Array<geometry::planar::Shape*> old_holes = obs_area->get_holes();
        (java::fr_assign(new_border, java::narrow<geometry::planar::PolylineShape*>(obs_area->get_border())));
        if (java::fr_eq(new_border, nullptr)) {
            (java::fr_assign(construction_succeeded, false));
        } else {
            (java::fr_assign(new_holes, java::Array<geometry::planar::PolylineShape*>((old_holes.length + 1))));
            for (int32_t i = 0; (java::fr_cmp(i, old_holes.length) < 0); ++i) {
                (java::fr_assign(new_holes[i], java::narrow<geometry::planar::PolylineShape*>(old_holes[i])));
                if (java::fr_eq(new_holes[i], nullptr)) {
                    (java::fr_assign(construction_succeeded, false));
                    break;
                }
            }
        }
    }
    if (construction_succeeded) {
        java::Array<geometry::planar::IntPoint*> new_hole_corners = java::Array<geometry::planar::IntPoint*>(corner_count);
        java::util::Iterator<geometry::planar::IntPoint*>* it = java::narrow<java::util::Iterator<geometry::planar::IntPoint*>*>(this->corner_list->iterator());
        for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
            (java::fr_assign(new_hole_corners[i], java::narrow<geometry::planar::IntPoint*>(it->next())));
        }
        (java::fr_assign(new_holes[(new_holes.length - 1)], new geometry::planar::PolygonShape(new_hole_corners)));
        geometry::planar::PolylineArea* new_obs_area = java::narrow<geometry::planar::PolylineArea*>(new geometry::planar::PolylineArea(new_border, new_holes));
        if (java::fr_eq(new_obs_area->split_to_convex(), nullptr)) {
            (java::fr_assign(construction_succeeded, false));
        } else {
            (java::fr_assign(this->observers_activated, !this->hdlg->get_routing_board()->observers_active()));
            if (this->observers_activated) {
                this->hdlg->get_routing_board()->start_notify_observers();
            }
            this->hdlg->get_routing_board()->generate_snapshot();
            this->hdlg->get_routing_board()->remove_item(this->item_to_modify);
            this->hdlg->get_routing_board()->insert_obstacle(new_obs_area, item_to_modify->get_layer(), item_to_modify->clearance_class_no(), board::FixedState::UNFIXED);
            if (this->observers_activated) {
                this->hdlg->get_routing_board()->end_notify_observers();
                (java::fr_assign(this->observers_activated, false));
            }
        }
    }
    if (construction_succeeded) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 21)));
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65\x5f\x66\x61\x69\x6c\x65\x64", 18)));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void HoleConstructionState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65\x5f\x74\x6f\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x61\x72\x65\x61", 28)));
}
}
