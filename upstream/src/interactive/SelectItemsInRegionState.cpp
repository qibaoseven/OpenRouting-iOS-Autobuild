#include "interactive/SelectItemsInRegionState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "board/Item.h"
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
SelectItemsInRegionState::SelectItemsInRegionState(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::SelectRegionState(p_parent_state, p_board_handling, p_logfile) {
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SELECT_REGION));
    }
}

interactive::SelectItemsInRegionState* SelectItemsInRegionState::get_instance(interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    return java::narrow<interactive::SelectItemsInRegionState*>(SelectItemsInRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(nullptr), java::narrow<interactive::InteractiveState*>(p_parent_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile)));
}

interactive::SelectItemsInRegionState* SelectItemsInRegionState::get_instance(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    p_board_handling->display_layer_messsage();
    interactive::SelectItemsInRegionState* new_instance = java::narrow<interactive::SelectItemsInRegionState*>(new interactive::SelectItemsInRegionState(p_parent_state, p_board_handling, p_logfile));
    (java::fr_assign(new_instance->corner1, p_location));
    if ((!java::fr_eq(new_instance->logfile, nullptr))) {
        new_instance->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(p_location));
    }
    new_instance->hdlg->screen_messages->set_status_message(new_instance->resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x6c\x65\x66\x74\x5f\x6d\x6f\x75\x73\x65\x5f\x62\x75\x74\x74\x6f\x6e\x5f\x74\x6f\x5f\x73\x65\x6c\x65\x63\x74\x73\x5f\x69\x74\x65\x6d\x73\x5f\x69\x6e\x5f\x72\x65\x67\x69\x6f\x6e", 49)));
    return java::narrow<interactive::SelectItemsInRegionState*>(new_instance);
}

interactive::InteractiveState* SelectItemsInRegionState::complete() {
    if (!this->hdlg->is_board_read_only()) {
        this->hdlg->screen_messages->set_status_message(QString());
        (java::fr_assign(corner2, this->hdlg->get_current_mouse_position()));
        if ((!java::fr_eq(logfile, nullptr))) {
            this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(corner2));
        }
        this->select_all_in_region();
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void SelectItemsInRegionState::select_all_in_region() {
    geometry::planar::IntPoint* p1 = java::narrow<geometry::planar::IntPoint*>(this->corner1->round());
    geometry::planar::IntPoint* p2 = java::narrow<geometry::planar::IntPoint*>(this->corner2->round());
    geometry::planar::IntBox* b = java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(java::lang::Math::min(p1->x, p2->x), java::lang::Math::min(p1->y, p2->y), java::lang::Math::max(p1->x, p2->x), java::lang::Math::max(p1->y, p2->y)));
    int32_t select_layer;
    if (this->hdlg->settings->select_on_all_visible_layers) {
        (java::fr_assign(select_layer, -1));
    } else {
        (java::fr_assign(select_layer, this->hdlg->settings->layer));
    }
    java::util::TreeSet<board::Item*>* found_items = java::narrow<java::util::TreeSet<board::Item*>*>(this->hdlg->settings->item_selection_filter->filter(this->hdlg->get_routing_board()->overlapping_items(b, select_layer)));
    if (this->hdlg->settings->select_on_all_visible_layers) {
        java::util::TreeSet<board::Item*>* visible_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(found_items->iterator());
        while (it->hasNext()) {
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                for (int32_t i = curr_item->first_layer(); (java::fr_cmp(i, curr_item->last_layer()) <= 0); ++i) {
                    if ((java::fr_cmp(this->hdlg->graphics_context->get_layer_visibility(java::fr_num(i)), 0) > 0)) {
                        visible_items->add(curr_item);
                        break;
                    }
                }
            }
        (java::fr_assign(found_items, visible_items));
    }
    bool something_found = java::fr_num((java::fr_cmp(found_items->size(), 0) > 0));
    if (something_found) {
        if ((java::narrow<interactive::SelectedItemState*>(this->return_state) != nullptr)) {
            java::narrow<interactive::SelectedItemState*>(this->return_state)->get_item_list()->addAll(found_items);
        } else {
            (java::fr_assign(this->return_state, interactive::SelectedItemState::get_instance(found_items, java::narrow<interactive::InteractiveState*>(this->return_state), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
        }
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x6f\x74\x68\x69\x6e\x67\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 16)));
    }
}
}
