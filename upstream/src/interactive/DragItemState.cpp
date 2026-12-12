#include "interactive/DragItemState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "board/AngleRestriction.h"
#include "board/Item.h"
#include "board/MoveComponent.h"
#include "board/AngleRestriction.h"
#include "board/MoveComponent.h"
#include "board/Item.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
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
DragItemState::DragItemState(board::Item* p_item_to_move, geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::DragState(p_location, p_parent_state, p_board_handling, p_logfile) {
    this->item_to_move = nullptr;
    (java::fr_assign(this->item_to_move, p_item_to_move));
}

DragItemState::DragItemState() {
    this->item_to_move = nullptr;
}

void DragItemState::display_default_message() {
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x67\x69\x6e\x67\x5f\x69\x74\x65\x6d", 13)));
}

interactive::InteractiveState* DragItemState::move_to(geometry::planar::FloatPoint* p_to_location) {
    geometry::planar::IntPoint* to_location = java::narrow<geometry::planar::IntPoint*>(p_to_location->round());
    geometry::planar::IntPoint* from_location = java::narrow<geometry::planar::IntPoint*>(this->previous_location->round());
    if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        (java::fr_assign(to_location, to_location->orthogonal_projection(java::narrow<geometry::planar::IntPoint*>(from_location))));
    } else     if (java::fr_eq(this->hdlg->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
        (java::fr_assign(to_location, to_location->fortyfive_degree_projection(java::narrow<geometry::planar::IntPoint*>(from_location))));
    }
    if (to_location->equals(from_location)) {
        return java::narrow<interactive::InteractiveState*>(this);
    }
    if (item_to_move->is_user_fixed()) {
        this->hdlg->screen_messages->set_status_message(QString::fromUtf8("\x50\x6c\x65\x61\x73\x65\x20\x75\x6e\x66\x69\x78\x20\x69\x74\x65\x6d\x20\x62\x65\x66\x6f\x72\x65\x20\x64\x72\x61\x67\x67\x69\x6e\x67", 33));
        return java::narrow<interactive::InteractiveState*>(this);
    }
    board::MoveComponent* move_component = nullptr;
    geometry::planar::Vector* rel_coor = java::narrow<geometry::planar::Vector*>(to_location->difference_by(from_location));
    double length = java::fr_num(rel_coor->length_approx());
    bool shove_ok = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(move_component, new board::MoveComponent(this->item_to_move, rel_coor, 99, 5)));
        if (move_component->check()) {
            (java::fr_assign(shove_ok, true));
            break;
        }
        if (java::fr_eq(i, 0)) {
            double sample_width = java::fr_num((2 * this->hdlg->get_routing_board()->get_min_trace_half_width()));
            if ((java::fr_cmp(length, sample_width) > 0)) {
                (java::fr_assign(rel_coor, rel_coor->change_length_approx(java::fr_num(sample_width))));
            }
        }
    }
    if (shove_ok) {
        if (!this->something_dragged) {
            (java::fr_assign(this->observers_activated, !this->hdlg->get_routing_board()->observers_active()));
            if (this->observers_activated) {
                this->hdlg->get_routing_board()->start_notify_observers();
            }
            this->hdlg->get_routing_board()->generate_snapshot();
            if ((!java::fr_eq(logfile, nullptr))) {
                this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::DRAGGING_ITEMS), this->previous_location);
            }
            (java::fr_assign(this->something_dragged, true));
        }
        if (!move_component->insert(java::fr_num(this->hdlg->settings->trace_pull_tight_region_width), java::fr_num(this->hdlg->settings->trace_pull_tight_accuracy))) {
            return java::narrow<interactive::InteractiveState*>(this->return_state);
        }
        this->hdlg->repaint();
    }
    (java::fr_assign(this->previous_location, p_to_location));
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* DragItemState::button_released() {
    if (this->observers_activated) {
        this->hdlg->get_routing_board()->end_notify_observers();
        (java::fr_assign(this->observers_activated, false));
    }
    if (((!java::fr_eq(logfile, nullptr)) && something_dragged)) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    if (something_dragged) {
        if (java::fr_eq(item_to_move->get_component_no(), 0)) {
            for (int32_t i = 0; (java::fr_cmp(i, item_to_move->net_count()) < 0); ++i) {
                this->hdlg->update_ratsnest(java::fr_num(item_to_move->get_net_no(java::fr_num(i))));
            }
        } else {
            java::util::Collection<board::Item*>* moved_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->get_routing_board()->get_component_items(item_to_move->get_component_no()));
            java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
            java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(moved_items->iterator());
            while (it->hasNext()) {
                    board::Item* curr_moved_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                    for (int32_t i = 0; (java::fr_cmp(i, curr_moved_item->net_count()) < 0); ++i) {
                        changed_nets->add(java::lang::Integer::valueOf(curr_moved_item->get_net_no(java::fr_num(i))));
                    }
                }
            for (auto* fr_fe_curr_net_no : java::iterate(changed_nets)) {
                java::lang::Integer* curr_net_no = java::narrow<java::lang::Integer*>(fr_fe_curr_net_no);
{
                this->hdlg->update_ratsnest(java::fr_num(curr_net_no->intValue()));
            }
            }
        }
    } else {
        this->hdlg->show_ratsnest();
    }
    this->hdlg->screen_messages->set_status_message(QString());
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}
}
