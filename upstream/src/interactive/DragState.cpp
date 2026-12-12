#include "interactive/DragState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Trace.h"
#include "board/DrillItem.h"
#include "board/Item.h"
#include "board/DrillItem.h"
#include "board/Trace.h"
#include "board/Item.h"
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
DragState::DragState(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    this->something_dragged = false;
    this->observers_activated = false;
    (java::fr_assign(this->previous_location, p_location));
}

DragState::DragState() {
    this->something_dragged = false;
    this->observers_activated = false;
}

interactive::DragState* DragState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    p_board_handling->display_layer_messsage();
    board::Item* item_to_move = nullptr;
    int32_t try_count = java::fr_num(1);
    if (p_board_handling->settings->select_on_all_visible_layers) {
        (try_count += p_board_handling->get_layer_count());
    }
    int32_t curr_layer = java::fr_num(p_board_handling->settings->layer);
    int32_t pick_layer = java::fr_num(curr_layer);
    bool item_found = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, try_count) < 0); ++i) {
        if ((java::fr_eq(i, 0) || ((!java::fr_eq(pick_layer, curr_layer)) && (java::fr_cmp(p_board_handling->graphics_context->get_layer_visibility(java::fr_num(pick_layer)), 0) > 0)))) {
            java::util::Collection<board::Item*>* found_items = java::narrow<java::util::Collection<board::Item*>*>(p_board_handling->get_routing_board()->pick_items(p_location->round(), pick_layer, p_board_handling->settings->item_selection_filter));
            java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(found_items->iterator());
            while (it->hasNext()) {
                    (java::fr_assign(item_found, true));
                    board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                    if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
                        continue;
                    }
                    if ((!p_board_handling->settings->drag_components_enabled && (!java::fr_eq(curr_item->get_component_no(), 0)))) {
                        continue;
                    }
                    (java::fr_assign(item_to_move, curr_item));
                    if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                        break;
                    }
                }
            if ((!java::fr_eq(item_to_move, nullptr))) {
                break;
            }
        }
        (java::fr_assign(pick_layer, i));
    }
    interactive::DragState* result = nullptr;
    if ((!java::fr_eq(item_to_move, nullptr))) {
        (java::fr_assign(result, new interactive::DragItemState(item_to_move, p_location, p_parent_state, p_board_handling, p_logfile)));
    } else     if (!item_found) {
        (java::fr_assign(result, new interactive::MakeSpaceState(p_location, p_parent_state, p_board_handling, p_logfile)));
    } else {
        (java::fr_assign(result, nullptr));
    }
    if ((!java::fr_eq(result, nullptr))) {
        p_board_handling->hide_ratsnest();
    }
    return java::narrow<interactive::DragState*>(result);
}

interactive::InteractiveState* DragState::mouse_dragged(geometry::planar::FloatPoint* p_point) {
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this->move_to(java::narrow<geometry::planar::FloatPoint*>(p_point)));
    if ((!java::fr_eq(result, this))) {
        java::util::TreeSet<java::lang::Integer*>* changed_nets = java::narrow<java::util::TreeSet<java::lang::Integer*>*>(new java::util::TreeSet<java::lang::Integer*>());
        this->hdlg->get_routing_board()->undo(changed_nets);
        for (auto* fr_fe_changed_net : java::iterate(changed_nets)) {
            java::lang::Integer* changed_net = java::narrow<java::lang::Integer*>(fr_fe_changed_net);
{
            this->hdlg->update_ratsnest(java::fr_num(changed_net));
        }
        }
    }
    if (this->something_dragged) {
        if ((!java::fr_eq(logfile, nullptr))) {
            this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_point));
        }
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* DragState::complete() {
    return java::narrow<interactive::InteractiveState*>(this->button_released());
}

interactive::InteractiveState* DragState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this->move_to(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}
}
