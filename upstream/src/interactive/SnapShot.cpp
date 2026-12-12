#include "interactive/SnapShot.h"
#include "interactive/fr_package.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/ColorIntensityTable.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "gui/BoardFrame.h"
#include "gui/BoardFrame.h"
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
SnapShot::SnapShot(QString p_name, interactive::BoardHandling* p_board_handling) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->settings, new interactive::Settings(p_board_handling->settings)));
    (java::fr_assign(this->interactive_state_no, this->get_no(java::narrow<interactive::InteractiveState*>(p_board_handling->interactive_state))));
    (java::fr_assign(this->graphics_context, new boardgraphics::GraphicsContext(p_board_handling->graphics_context)));
    (java::fr_assign(this->viewport_position, QPoint(p_board_handling->get_panel()->get_viewport_position())));
    (java::fr_assign(this->subwindow_filters, p_board_handling->get_panel()->board_frame->get_snapshot_subwindow_selections()));
}

interactive::SnapShot* SnapShot::get_instance(QString p_name, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* interactive_state = java::narrow<interactive::InteractiveState*>(p_board_handling->interactive_state);
    if (!(java::narrow<interactive::MenuState*>(interactive_state) != nullptr)) {
        return nullptr;
    }
    return java::narrow<interactive::SnapShot*>(new interactive::SnapShot(p_name, p_board_handling));
}

QString SnapShot::toString() {
    return this->name;
}

QPoint SnapShot::copy_viewport_position() {
    if (java::fr_eq(this->viewport_position, nullptr)) {
        return QPoint();
    }
    return QPoint(this->viewport_position);
}

void SnapShot::go_to(interactive::BoardHandling* p_board_handling) {
    interactive::SnapShot_Attributes* snapshot_attributes = java::narrow<interactive::SnapShot_Attributes*>(this->settings->snapshot_attributes);
    if (snapshot_attributes->object_visibility) {
        (java::fr_assign(p_board_handling->graphics_context->color_intensity_table, new boardgraphics::ColorIntensityTable(this->graphics_context->color_intensity_table)));
    }
    if (snapshot_attributes->layer_visibility) {
        p_board_handling->graphics_context->set_layer_visibility_arr(this->graphics_context->copy_layer_visibility_arr());
    }
    if (snapshot_attributes->interactive_state) {
        p_board_handling->set_interactive_state(java::narrow<interactive::InteractiveState*>(this->get_interactive_state(java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_board_handling->logfile))));
    }
    if (snapshot_attributes->selection_layers) {
        (java::fr_assign(p_board_handling->settings->select_on_all_visible_layers, this->settings->select_on_all_visible_layers));
    }
    if (snapshot_attributes->selectable_items) {
        (java::fr_assign(p_board_handling->settings->item_selection_filter, new board::ItemSelectionFilter(this->settings->item_selection_filter)));
    }
    if (snapshot_attributes->current_layer) {
        (java::fr_assign(p_board_handling->settings->layer, this->settings->layer));
    }
    if (snapshot_attributes->rule_selection) {
        (java::fr_assign(p_board_handling->settings->manual_rule_selection, this->settings->manual_rule_selection));
    }
    if (snapshot_attributes->manual_rule_settings) {
        (java::fr_assign(p_board_handling->settings->manual_trace_clearance_class, this->settings->manual_trace_clearance_class));
        (java::fr_assign(p_board_handling->settings->manual_via_rule_index, this->settings->manual_via_rule_index));
        java::arraycopy(this->settings->manual_trace_half_width_arr, 0, p_board_handling->settings->manual_trace_half_width_arr, 0, p_board_handling->settings->manual_trace_half_width_arr.length);
    }
    if (snapshot_attributes->push_and_shove_enabled) {
        (java::fr_assign(p_board_handling->settings->push_enabled, this->settings->push_enabled));
    }
    if (snapshot_attributes->drag_components_enabled) {
        (java::fr_assign(p_board_handling->settings->drag_components_enabled, this->settings->drag_components_enabled));
    }
    if (snapshot_attributes->pull_tight_region) {
        (java::fr_assign(p_board_handling->settings->trace_pull_tight_region_width, this->settings->trace_pull_tight_region_width));
    }
    if (snapshot_attributes->component_grid) {
        (java::fr_assign(p_board_handling->settings->horizontal_component_grid, this->settings->horizontal_component_grid));
        (java::fr_assign(p_board_handling->settings->vertical_component_grid, this->settings->vertical_component_grid));
    }
    if (snapshot_attributes->info_list_selections) {
        p_board_handling->get_panel()->board_frame->set_snapshot_subwindow_selections(java::narrow<gui::BoardFrame_SubwindowSelections*>(this->subwindow_filters));
    }
}

interactive::InteractiveState* SnapShot::get_interactive_state(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::InteractiveState* result = nullptr;
    if (java::fr_eq(this->interactive_state_no, 1)) {
        (java::fr_assign(result, interactive::RouteMenuState::get_instance(java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile))));
    } else     if (java::fr_eq(this->interactive_state_no, 2)) {
        (java::fr_assign(result, interactive::DragMenuState::get_instance(java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile))));
    } else {
        (java::fr_assign(result, interactive::SelectMenuState::get_instance(java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(p_logfile))));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

int32_t SnapShot::get_no(interactive::InteractiveState* p_interactive_state) {
    int32_t result;
    if ((java::narrow<interactive::RouteMenuState*>(p_interactive_state) != nullptr)) {
        (java::fr_assign(result, 1));
    } else     if ((java::narrow<interactive::DragMenuState*>(p_interactive_state) != nullptr)) {
        (java::fr_assign(result, 2));
    } else {
        (java::fr_assign(result, 0));
    }
    return java::fr_num(result);
}

SnapShot_Attributes::SnapShot_Attributes() {
    (java::fr_assign(this->object_colors, true));
    (java::fr_assign(this->object_visibility, true));
    (java::fr_assign(this->layer_visibility, true));
    (java::fr_assign(this->display_region, true));
    (java::fr_assign(this->interactive_state, true));
    (java::fr_assign(this->selection_layers, true));
    (java::fr_assign(this->selectable_items, true));
    (java::fr_assign(this->current_layer, true));
    (java::fr_assign(this->rule_selection, true));
    (java::fr_assign(this->manual_rule_settings, true));
    (java::fr_assign(this->push_and_shove_enabled, true));
    (java::fr_assign(this->drag_components_enabled, true));
    (java::fr_assign(this->pull_tight_region, true));
    (java::fr_assign(this->component_grid, true));
    (java::fr_assign(this->info_list_selections, true));
}

SnapShot_Attributes::SnapShot_Attributes(interactive::SnapShot_Attributes* p_attributes) {
    (java::fr_assign(this->object_colors, p_attributes->object_colors));
    (java::fr_assign(this->object_visibility, p_attributes->object_visibility));
    (java::fr_assign(this->layer_visibility, p_attributes->layer_visibility));
    (java::fr_assign(this->display_region, p_attributes->display_region));
    (java::fr_assign(this->interactive_state, p_attributes->interactive_state));
    (java::fr_assign(this->selection_layers, p_attributes->selection_layers));
    (java::fr_assign(this->selectable_items, p_attributes->selectable_items));
    (java::fr_assign(this->current_layer, p_attributes->current_layer));
    (java::fr_assign(this->rule_selection, p_attributes->rule_selection));
    (java::fr_assign(this->manual_rule_settings, p_attributes->manual_rule_settings));
    (java::fr_assign(this->push_and_shove_enabled, p_attributes->push_and_shove_enabled));
    (java::fr_assign(this->drag_components_enabled, p_attributes->drag_components_enabled));
    (java::fr_assign(this->pull_tight_region, p_attributes->pull_tight_region));
    (java::fr_assign(this->component_grid, p_attributes->component_grid));
    (java::fr_assign(this->info_list_selections, p_attributes->info_list_selections));
}
}
