#include "interactive/Settings.h"
#include "interactive/fr_package.h"
#include "board/ItemSelectionFilter.h"
#include "board/RoutingBoard.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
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
Settings::Settings(board::RoutingBoard* p_board, interactive::Logfile* p_logfile) {
    this->read_only = false;
    (java::fr_assign(this->logfile, p_logfile));
    (java::fr_assign(this->layer, 0));
    (java::fr_assign(this->push_enabled, true));
    (java::fr_assign(this->drag_components_enabled, true));
    (java::fr_assign(this->select_on_all_visible_layers, true));
    (java::fr_assign(this->is_stitch_route, false));
    (java::fr_assign(this->trace_pull_tight_region_width, java::lang::Integer::MAX_VALUE));
    (java::fr_assign(this->trace_pull_tight_accuracy, 500));
    (java::fr_assign(this->via_snap_to_smd_center, true));
    (java::fr_assign(this->horizontal_component_grid, 0));
    (java::fr_assign(this->vertical_component_grid, 0));
    (java::fr_assign(this->automatic_neckdown, true));
    (java::fr_assign(this->manual_rule_selection, false));
    (java::fr_assign(this->hilight_routing_obstacle, false));
    (java::fr_assign(this->manual_trace_clearance_class, 1));
    (java::fr_assign(this->manual_via_rule_index, 0));
    (java::fr_assign(this->zoom_with_wheel, true));
    (java::fr_assign(this->manual_trace_half_width_arr, java::Array<int32_t>(p_board->get_layer_count())));
    for (int32_t i = 0; (java::fr_cmp(i, manual_trace_half_width_arr.length) < 0); ++i) {
        (java::fr_assign(this->manual_trace_half_width_arr[i], 1000));
    }
    (java::fr_assign(this->autoroute_settings, new interactive::AutorouteSettings(p_board)));
    (java::fr_assign(this->item_selection_filter, new board::ItemSelectionFilter()));
    (java::fr_assign(this->snapshot_attributes, new interactive::SnapShot_Attributes()));
}

Settings::Settings(interactive::Settings* p_settings) {
    this->read_only = false;
    (java::fr_assign(this->logfile, p_settings->logfile));
    (java::fr_assign(this->read_only, p_settings->read_only));
    (java::fr_assign(this->layer, p_settings->layer));
    (java::fr_assign(this->push_enabled, p_settings->push_enabled));
    (java::fr_assign(this->drag_components_enabled, p_settings->drag_components_enabled));
    (java::fr_assign(this->select_on_all_visible_layers, p_settings->select_on_all_visible_layers));
    (java::fr_assign(this->is_stitch_route, p_settings->is_stitch_route));
    (java::fr_assign(this->trace_pull_tight_region_width, p_settings->trace_pull_tight_region_width));
    (java::fr_assign(this->trace_pull_tight_accuracy, p_settings->trace_pull_tight_accuracy));
    (java::fr_assign(this->via_snap_to_smd_center, p_settings->via_snap_to_smd_center));
    (java::fr_assign(this->horizontal_component_grid, p_settings->horizontal_component_grid));
    (java::fr_assign(this->vertical_component_grid, p_settings->vertical_component_grid));
    (java::fr_assign(this->automatic_neckdown, p_settings->automatic_neckdown));
    (java::fr_assign(this->manual_rule_selection, p_settings->manual_rule_selection));
    (java::fr_assign(this->hilight_routing_obstacle, p_settings->hilight_routing_obstacle));
    (java::fr_assign(this->zoom_with_wheel, p_settings->zoom_with_wheel));
    (java::fr_assign(this->manual_trace_clearance_class, p_settings->manual_trace_clearance_class));
    (java::fr_assign(this->manual_via_rule_index, p_settings->manual_via_rule_index));
    (java::fr_assign(this->manual_trace_half_width_arr, java::Array<int32_t>(p_settings->manual_trace_half_width_arr.length)));
    java::arraycopy(p_settings->manual_trace_half_width_arr, 0, this->manual_trace_half_width_arr, 0, this->manual_trace_half_width_arr.length);
    (java::fr_assign(this->autoroute_settings, new interactive::AutorouteSettings(p_settings->autoroute_settings)));
    (java::fr_assign(this->item_selection_filter, new board::ItemSelectionFilter(p_settings->item_selection_filter)));
    (java::fr_assign(this->snapshot_attributes, new interactive::SnapShot_Attributes(p_settings->snapshot_attributes)));
}

Settings::Settings() {
    this->read_only = false;
}

int32_t Settings::get_layer() {
    return java::fr_num(this->layer);
}

bool Settings::get_push_enabled() {
    return java::fr_num(this->push_enabled);
}

bool Settings::get_is_stitch_route() {
    return java::fr_num(this->is_stitch_route);
}

bool Settings::get_drag_components_enabled() {
    return java::fr_num(this->drag_components_enabled);
}

bool Settings::get_select_on_all_visible_layers() {
    return java::fr_num(this->select_on_all_visible_layers);
}

bool Settings::get_manual_rule_selection() {
    return java::fr_num(this->manual_rule_selection);
}

bool Settings::get_via_snap_to_smd_center() {
    return java::fr_num(this->via_snap_to_smd_center);
}

bool Settings::get_hilight_routing_obstacle() {
    return java::fr_num(this->hilight_routing_obstacle);
}

bool Settings::get_automatic_neckdown() {
    return java::fr_num(this->automatic_neckdown);
}

bool Settings::get_zoom_with_wheel() {
    return java::fr_num(this->zoom_with_wheel);
}

board::ItemSelectionFilter* Settings::get_item_selection_filter() {
    return java::narrow<board::ItemSelectionFilter*>(this->item_selection_filter);
}

int32_t Settings::get_trace_pull_tight_region_width() {
    return java::fr_num(this->trace_pull_tight_region_width);
}

int32_t Settings::get_horizontal_component_grid() {
    return java::fr_num(this->horizontal_component_grid);
}

int32_t Settings::get_vertical_component_grid() {
    return java::fr_num(this->vertical_component_grid);
}

int32_t Settings::get_manual_trace_clearance_class() {
    return java::fr_num(this->manual_trace_clearance_class);
}

int32_t Settings::get_manual_via_rule_index() {
    return java::fr_num(this->manual_via_rule_index);
}

int32_t Settings::get_trace_pull_tight_accuracy() {
    return java::fr_num(this->trace_pull_tight_accuracy);
}

interactive::SnapShot_Attributes* Settings::get_snapshot_attributes() {
    return java::narrow<interactive::SnapShot_Attributes*>(this->snapshot_attributes);
}

int32_t Settings::get_manual_trace_half_width(int32_t p_layer_no) {
    if (((java::fr_cmp(p_layer_no, 0) < 0) || (java::fr_cmp(p_layer_no, this->manual_trace_half_width_arr.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x67\x65\x74\x5f\x6d\x61\x6e\x75\x61\x6c\x5f\x74\x72\x61\x63\x65\x5f\x68\x61\x6c\x66\x5f\x77\x69\x64\x74\x68\x20\x70\x5f\x6c\x61\x79\x65\x72\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 60));
        return java::fr_num(0);
    }
    return java::fr_num(this->manual_trace_half_width_arr[p_layer_no]);
}

void Settings::set_manual_via_rule_index(int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->manual_via_rule_index, p_value));
}

void Settings::set_horizontal_component_grid(int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->horizontal_component_grid, p_value));
}

void Settings::set_vertical_component_grid(int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->vertical_component_grid, p_value));
}

void Settings::set_hilight_routing_obstacle(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->hilight_routing_obstacle, p_value));
}

void Settings::set_automatic_neckdown(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->automatic_neckdown, p_value));
}

void Settings::set_item_selection_filter(board::ItemSelectionFilter* p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->item_selection_filter, p_value));
}

void Settings::set_push_enabled(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->push_enabled, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_PUSH_ENABLED), p_value);
}

void Settings::set_drag_components_enabled(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->drag_components_enabled, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_DRAG_COMPONENTS_ENABLED), p_value);
}

void Settings::set_select_on_all_visible_layers(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->select_on_all_visible_layers, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_SELECT_ON_ALL_LAYER), p_value);
}

void Settings::set_stitch_route(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->is_stitch_route, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_STITCH_ROUTE), p_value);
}

void Settings::set_current_pull_tight_region_width(int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->trace_pull_tight_region_width, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_PULL_TIGHT_REGION_WIDTH), p_value);
}

void Settings::set_current_pull_tight_accuracy(int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->trace_pull_tight_accuracy, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_PULL_TIGHT_ACCURACY), p_value);
}

void Settings::set_via_snap_to_smd_center(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->via_snap_to_smd_center, p_value));
}

void Settings::set_manual_tracewidth_selection(bool p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->manual_rule_selection, p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_MANUAL_TRACEWITH_SELECTION), p_value);
}

void Settings::set_manual_trace_half_width(int32_t p_layer_no, int32_t p_value) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->manual_trace_half_width_arr[p_layer_no], p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_MANUAL_TRACE_HALF_WIDTH), p_layer_no);
    logfile->add_int(java::fr_num(p_value));
}

void Settings::set_manual_trace_clearance_class(int32_t p_index) {
    if (this->read_only) {
        return;
    }
    (java::fr_assign(this->manual_trace_clearance_class, p_index));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_MANUAL_TRACE_CLEARANCE_CLASS), p_index);
}

void Settings::set_zoom_with_wheel(bool p_value) {
    if (this->read_only) {
        return;
    }
    if ((!java::fr_eq(this->zoom_with_wheel, p_value))) {
        (java::fr_assign(this->zoom_with_wheel, p_value));
        if ((!java::fr_eq(this->logfile, nullptr))) {
            logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_ZOOM_WITH_WHEEL), p_value);
        }
    }
}

void Settings::set_selectable(board::ItemSelectionFilter_SelectableChoices* p_item_type, bool p_value) {
    if (this->read_only) {
        return;
    }
    item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(p_item_type), java::fr_num(p_value));
    logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::SET_SELECTABLE), p_item_type->ordinal());
    int32_t logged_value;
    if (p_value) {
        (java::fr_assign(logged_value, 1));
    } else {
        (java::fr_assign(logged_value, 0));
    }
    logfile->add_int(java::fr_num(logged_value));
}

void Settings::set_read_only(java::lang::Boolean* p_value) {
    (java::fr_assign(this->read_only, p_value));
}

void Settings::set_logfile(interactive::Logfile* p_logfile) {
    (java::fr_assign(this->logfile, p_logfile));
}

void Settings::readObject(java::io::ObjectInputStream* p_stream) {
    p_stream->defaultReadObject();
    if (java::fr_eq(this->item_selection_filter, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x4f\x62\x6a\x65\x63\x74\x3a\x20\x69\x74\x65\x6d\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e\x5f\x66\x69\x6c\x74\x65\x72\x20\x69\x73\x20\x6e\x75\x6c\x6c", 50));
        (java::fr_assign(this->item_selection_filter, new board::ItemSelectionFilter()));
    }
    if (java::fr_eq(this->snapshot_attributes, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x4f\x62\x6a\x65\x63\x74\x3a\x20\x73\x6e\x61\x70\x73\x68\x6f\x74\x5f\x61\x74\x74\x72\x69\x62\x75\x74\x65\x73\x20\x69\x73\x20\x6e\x75\x6c\x6c", 48));
        (java::fr_assign(this->snapshot_attributes, new interactive::SnapShot_Attributes()));
    }
    (java::fr_assign(this->read_only, false));
}
}
