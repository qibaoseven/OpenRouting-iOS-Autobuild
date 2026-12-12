#include "interactive/LogfileScope.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/AngleRestriction.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "board/ItemSelectionFilter.h"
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
interactive::LogfileScope* LogfileScope::UNDO = new interactive::LogfileScope_UndoScope(QString::fromUtf8("\x75\x6e\x64\x6f", 4));

interactive::LogfileScope* LogfileScope::REDO = new interactive::LogfileScope_RedoScope(QString::fromUtf8("\x72\x65\x64\x6f", 4));

interactive::LogfileScope* LogfileScope::GENERATE_SNAPSHOT = new interactive::LogfileScope_GenerateSnapshotScope(QString::fromUtf8("\x67\x65\x6e\x65\x72\x61\x74\x65\x5f\x73\x6e\x61\x70\x73\x68\x6f\x74", 17));

interactive::LogfileScope* LogfileScope::SET_CLEARANCE_COMPENSATION = new interactive::LogfileScope_SetClearanceCompensationScope(QString::fromUtf8("\x73\x65\x74\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6f\x6d\x70\x65\x6e\x73\x61\x74\x69\x6f\x6e", 26));

interactive::LogfileScope* LogfileScope::SET_DRAG_COMPONENTS_ENABLED = new interactive::LogfileScope_SetDragComponentsEnabledScope(QString::fromUtf8("\x73\x65\x74\x5f\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64", 27));

interactive::LogfileScope* LogfileScope::SET_LAYER = new interactive::LogfileScope_SetLayerScope(QString::fromUtf8("\x73\x65\x74\x5f\x6c\x61\x79\x65\x72", 9));

interactive::LogfileScope* LogfileScope::SET_MANUAL_TRACE_CLEARANCE_CLASS = new interactive::LogfileScope_SetManualTraceClearanceClassScope(QString::fromUtf8("\x73\x65\x74\x5f\x6d\x61\x6e\x75\x61\x6c\x5f\x74\x72\x61\x63\x65\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 32));

interactive::LogfileScope* LogfileScope::SET_MANUAL_TRACE_HALF_WIDTH = new interactive::LogfileScope_SetManualTraceHalfWidthScope(QString::fromUtf8("\x73\x65\x74\x5f\x6d\x61\x6e\x75\x61\x6c\x5f\x74\x72\x61\x63\x65\x5f\x68\x61\x6c\x66\x5f\x77\x69\x64\x74\x68", 27));

interactive::LogfileScope* LogfileScope::SET_MANUAL_TRACEWITH_SELECTION = new interactive::LogfileScope_SetManualTraceWidthSelectionScope(QString::fromUtf8("\x73\x65\x74\x5f\x6d\x61\x6e\x75\x61\x6c\x5f\x74\x72\x61\x63\x65\x77\x69\x64\x74\x68\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e", 31));

interactive::LogfileScope* LogfileScope::SET_PULL_TIGHT_ACCURACY = new interactive::LogfileScope_SetPullTightAccuracyScope(QString::fromUtf8("\x73\x65\x74\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x61\x63\x63\x75\x72\x61\x63\x79", 23));

interactive::LogfileScope* LogfileScope::SET_PULL_TIGHT_REGION_WIDTH = new interactive::LogfileScope_SetPullTightRegionWidthScope(QString::fromUtf8("\x73\x65\x74\x5f\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x5f\x77\x69\x64\x74\x68", 27));

interactive::LogfileScope* LogfileScope::SET_PUSH_ENABLED = new interactive::LogfileScope_SetPushEnabledScope(QString::fromUtf8("\x73\x65\x74\x5f\x70\x75\x73\x68\x5f\x65\x6e\x61\x62\x6c\x65\x64", 16));

interactive::LogfileScope* LogfileScope::SET_SNAP_ANGLE = new interactive::LogfileScope_SetSnapAngleScope(QString::fromUtf8("\x73\x65\x74\x5f\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65", 14));

interactive::LogfileScope* LogfileScope::SET_SELECTABLE = new interactive::LogfileScope_SetSelectableScope(QString::fromUtf8("\x20\x73\x65\x74\x5f\x73\x65\x6c\x65\x63\x74\x61\x62\x6c\x65", 15));

interactive::LogfileScope* LogfileScope::SET_SELECT_ON_ALL_LAYER = new interactive::LogfileScope_SetSelectOnAllLayerScope(QString::fromUtf8("\x20\x73\x65\x74\x5f\x73\x65\x6c\x65\x63\x74\x5f\x6f\x6e\x5f\x61\x6c\x6c\x5f\x6c\x61\x79\x65\x72", 24));

interactive::LogfileScope* LogfileScope::SET_STITCH_ROUTE = new interactive::LogfileScope_SetStitchRouteScope(QString::fromUtf8("\x20\x73\x65\x74\x5f\x73\x74\x69\x74\x63\x68\x5f\x72\x6f\x75\x74\x65", 17));

interactive::LogfileScope* LogfileScope::SET_TRACE_HALF_WIDTH = new interactive::LogfileScope_SetTraceHalfWidthScope(QString::fromUtf8("\x73\x65\x74\x5f\x74\x72\x61\x63\x65\x5f\x68\x61\x6c\x66\x77\x69\x64\x74\x68", 19));

interactive::LogfileScope* LogfileScope::SET_IGNORE_CONDUCTION = new interactive::LogfileScope_SetIgnoreConductionScope(QString::fromUtf8("\x73\x65\x74\x5f\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e", 21));

interactive::LogfileScope* LogfileScope::START_SELECT = new interactive::LogfileScope_StartSelectScope(QString::fromUtf8("\x73\x74\x61\x72\x74\x5f\x73\x65\x6c\x65\x63\x74", 12));

interactive::LogfileScope* LogfileScope::TOGGLE_SELECT = new interactive::LogfileScope_ToggleSelectScope(QString::fromUtf8("\x74\x6f\x67\x67\x6c\x65\x5f\x73\x65\x6c\x65\x63\x74", 13));

interactive::LogfileScope* LogfileScope::SELECT_REGION = new interactive::LogfileScope_SelectRegionScope(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x5f\x72\x65\x67\x69\x6f\x6e", 13));

interactive::LogfileScope* LogfileScope::EXTEND_TO_WHOLE_CONNECTED_SETS = new interactive::LogfileScope_ExtendToWholeConnectedSetsScope(QString::fromUtf8("\x65\x78\x74\x65\x6e\x64\x5f\x74\x6f\x5f\x77\x68\x6f\x6c\x65\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64\x5f\x73\x65\x74\x73", 30));

interactive::LogfileScope* LogfileScope::EXTEND_TO_WHOLE_CONNECTIONS = new interactive::LogfileScope_ExtendToWholeConnectionsScope(QString::fromUtf8("\x65\x78\x74\x65\x6e\x64\x5f\x74\x6f\x5f\x77\x68\x6f\x6c\x65\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73", 27));

interactive::LogfileScope* LogfileScope::EXTEND_TO_WHOLE_COMPONENTS = new interactive::LogfileScope_ExtendToWholeComponentsScope(QString::fromUtf8("\x65\x78\x74\x65\x6e\x64\x5f\x74\x6f\x5f\x77\x68\x6f\x6c\x65\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73", 26));

interactive::LogfileScope* LogfileScope::EXTEND_TO_WHOLE_NETS = new interactive::LogfileScope_ExtendToWholeNetsScope(QString::fromUtf8("\x65\x78\x74\x65\x6e\x64\x5f\x74\x6f\x5f\x77\x68\x6f\x6c\x65\x5f\x6e\x65\x74\x73", 20));

interactive::LogfileScope* LogfileScope::ASSIGN_CLEARANCE_CLASS = new interactive::LogfileScope_AssignClearanceClassScope(QString::fromUtf8("\x61\x73\x73\x69\x67\x6e\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 22));

interactive::LogfileScope* LogfileScope::ASSIGN_SELECTED_TO_NEW_NET = new interactive::LogfileScope_AssignSelectedToNewNetScope(QString::fromUtf8("\x61\x73\x73\x69\x67\x6e\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x74\x6f\x5f\x6e\x65\x77\x5f\x6e\x65\x74", 26));

interactive::LogfileScope* LogfileScope::ASSIGN_SELECTED_TO_NEW_GROUP = new interactive::LogfileScope_AssignSelectedToNewGroupScope(QString::fromUtf8("\x61\x73\x73\x69\x67\x6e\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x74\x6f\x5f\x6e\x65\x77\x5f\x67\x72\x6f\x75\x70", 28));

interactive::LogfileScope* LogfileScope::FIX_SELECTED_ITEMS = new interactive::LogfileScope_FixSelectedScope(QString::fromUtf8("\x66\x69\x78\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x69\x74\x65\x6d\x73", 18));

interactive::LogfileScope* LogfileScope::UNFIX_SELECTED_ITEMS = new interactive::LogfileScope_UnfixSelectedScope(QString::fromUtf8("\x75\x6e\x66\x69\x78\x5f\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x69\x74\x65\x6d\x73", 20));

interactive::LogfileScope* LogfileScope::DELETE_SELECTED = new interactive::LogfileScope_DeleteSelectedScope(QString::fromUtf8("\x64\x65\x6c\x65\x74\x65\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 15));

interactive::LogfileScope* LogfileScope::CUTOUT_ROUTE = new interactive::LogfileScope_CutoutRouteScope(QString::fromUtf8("\x63\x75\x74\x6f\x75\x74\x5f\x72\x6f\x75\x74\x65", 12));

interactive::LogfileScope* LogfileScope::OPTIMIZE_SELECTED = new interactive::LogfileScope_OptimizeSelectedScope(QString::fromUtf8("\x6f\x70\x74\x6d\x69\x7a\x65\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 16));

interactive::LogfileScope* LogfileScope::AUTOROUTE_SELECTED = new interactive::LogfileScope_AutorouteSelectedScope(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 18));

interactive::LogfileScope* LogfileScope::FANOUT_SELECTED = new interactive::LogfileScope_FanoutSelectedScope(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 15));

interactive::LogfileScope* LogfileScope::COMPLETE_SCOPE = new interactive::LogfileScope_CompleteScope(QString::fromUtf8("\x63\x6f\x6d\x70\x6c\x65\x74\x65\x5f\x73\x63\x6f\x70\x65", 14));

interactive::LogfileScope* LogfileScope::CANCEL_SCOPE = new interactive::LogfileScope_CancelScope(QString::fromUtf8("\x63\x61\x6e\x63\x65\x6c\x5f\x73\x63\x6f\x70\x65", 12));

interactive::LogfileScope* LogfileScope::CREATING_TILE = new interactive::LogfileScope_CreateTileScope(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x6e\x67\x5f\x74\x69\x6c\x65", 13));

interactive::LogfileScope* LogfileScope::CREATING_CIRCLE = new interactive::LogfileScope_CreateCircleScope(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x6e\x67\x5f\x63\x69\x72\x63\x6c\x65", 15));

interactive::LogfileScope* LogfileScope::CREATING_POLYGONSHAPE = new interactive::LogfileScope_CreatePolygonShapeScope(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x6e\x67\x5f\x70\x6f\x6c\x79\x67\x6f\x6e\x73\x68\x61\x70\x65", 21));

interactive::LogfileScope* LogfileScope::ADDING_HOLE = new interactive::LogfileScope_AddHoleScope(QString::fromUtf8("\x61\x64\x64\x69\x6e\x67\x5f\x68\x6f\x6c\x65", 11));

interactive::LogfileScope* LogfileScope::CREATING_TRACE = new interactive::LogfileScope_CreateTraceScope(QString::fromUtf8("\x63\x72\x65\x61\x74\x69\x6e\x67\x5f\x74\x72\x61\x63\x65", 14));

interactive::LogfileScope* LogfileScope::CHANGE_LAYER = new interactive::LogfileScope_ChangeLayerScope(QString::fromUtf8("\x63\x68\x61\x6e\x67\x65\x5f\x6c\x61\x79\x65\x72", 12));

interactive::LogfileScope* LogfileScope::DRAGGING_ITEMS = new interactive::LogfileScope_DragItemScope(QString::fromUtf8("\x64\x72\x61\x67\x67\x69\x6e\x67\x5f\x69\x74\x65\x6d\x73", 14));

interactive::LogfileScope* LogfileScope::MAKING_SPACE = new interactive::LogfileScope_MakeSpaceScope(QString::fromUtf8("\x6d\x61\x6b\x69\x6e\x67\x5f\x73\x70\x61\x63\x65", 12));

interactive::LogfileScope* LogfileScope::COPYING_ITEMS = new interactive::LogfileScope_CopyItemScope(QString::fromUtf8("\x63\x6f\x70\x79\x69\x6e\x67\x5f\x69\x74\x65\x6d\x73", 13));

interactive::LogfileScope* LogfileScope::MOVE_ITEMS = new interactive::LogfileScope_MoveItemScope(QString::fromUtf8("\x6d\x6f\x76\x69\x6e\x67\x5f\x69\x74\x65\x6d\x73", 12));

interactive::LogfileScope* LogfileScope::TURN_90_DEGREE = new interactive::LogfileScope_Turn90DegreeScope(QString::fromUtf8("\x74\x75\x72\x6e\x5f\x39\x30\x5f\x64\x65\x67\x72\x65\x65", 14));

interactive::LogfileScope* LogfileScope::ROTATE = new interactive::LogfileScope_RotateScope(QString::fromUtf8("\x72\x6f\x74\x61\x74\x65", 6));

interactive::LogfileScope* LogfileScope::CHANGE_PLACEMENT_SIDE = new interactive::LogfileScope_ChangePlacementSideScope(QString::fromUtf8("\x63\x68\x61\x6e\x67\x65\x5f\x70\x6c\x61\x63\x65\x6d\x65\x6e\x74\x5f\x73\x69\x64\x65", 21));

interactive::LogfileScope* LogfileScope::SET_ZOOM_WITH_WHEEL = new interactive::LogfileScope_SetZoomWithWheelScope(QString::fromUtf8("\x73\x65\x74\x5f\x7a\x6f\x6f\x6d\x5f\x77\x69\x74\x68\x5f\x77\x68\x65\x65\x6c", 19));

interactive::LogfileScope* LogfileScope::CENTER_DISPLAY = new interactive::LogfileScope_CenterDisplayScope(QString::fromUtf8("\x63\x65\x6e\x74\x65\x72\x5f\x64\x69\x73\x70\x6c\x61\x79", 14));

interactive::LogfileScope* LogfileScope::ZOOM_FRAME = new interactive::LogfileScope_ZoomFrameScope(QString::fromUtf8("\x7a\x6f\x6f\x6d\x5f\x66\x72\x61\x6d\x65", 10));

java::Array<interactive::LogfileScope*> LogfileScope::arr({LogfileScope::UNDO, LogfileScope::REDO, LogfileScope::GENERATE_SNAPSHOT, LogfileScope::SET_CLEARANCE_COMPENSATION, LogfileScope::SET_LAYER, LogfileScope::SET_MANUAL_TRACE_CLEARANCE_CLASS, LogfileScope::SET_MANUAL_TRACE_HALF_WIDTH, LogfileScope::SET_MANUAL_TRACEWITH_SELECTION, LogfileScope::SET_SNAP_ANGLE, LogfileScope::SET_SELECTABLE, LogfileScope::SET_SELECT_ON_ALL_LAYER, LogfileScope::SET_STITCH_ROUTE, LogfileScope::SET_TRACE_HALF_WIDTH, LogfileScope::SET_PULL_TIGHT_REGION_WIDTH, LogfileScope::SET_PULL_TIGHT_ACCURACY, LogfileScope::SET_PUSH_ENABLED, LogfileScope::SET_IGNORE_CONDUCTION, LogfileScope::START_SELECT, LogfileScope::TOGGLE_SELECT, LogfileScope::SELECT_REGION, LogfileScope::EXTEND_TO_WHOLE_CONNECTED_SETS, LogfileScope::EXTEND_TO_WHOLE_CONNECTIONS, LogfileScope::EXTEND_TO_WHOLE_COMPONENTS, LogfileScope::EXTEND_TO_WHOLE_NETS, LogfileScope::ASSIGN_SELECTED_TO_NEW_NET, LogfileScope::ASSIGN_SELECTED_TO_NEW_GROUP, LogfileScope::FIX_SELECTED_ITEMS, LogfileScope::UNFIX_SELECTED_ITEMS, LogfileScope::DELETE_SELECTED, LogfileScope::CUTOUT_ROUTE, LogfileScope::OPTIMIZE_SELECTED, LogfileScope::AUTOROUTE_SELECTED, LogfileScope::FANOUT_SELECTED, LogfileScope::COMPLETE_SCOPE, LogfileScope::CANCEL_SCOPE, LogfileScope::CREATING_TILE, LogfileScope::CREATING_CIRCLE, LogfileScope::CREATING_POLYGONSHAPE, LogfileScope::ADDING_HOLE, LogfileScope::CREATING_TRACE, LogfileScope::CHANGE_LAYER, LogfileScope::DRAGGING_ITEMS, LogfileScope::MAKING_SPACE, LogfileScope::COPYING_ITEMS, LogfileScope::MOVE_ITEMS, LogfileScope::TURN_90_DEGREE, LogfileScope::ROTATE, LogfileScope::CHANGE_PLACEMENT_SIDE, LogfileScope::SET_ZOOM_WITH_WHEEL, LogfileScope::ASSIGN_CLEARANCE_CLASS, LogfileScope::CENTER_DISPLAY, LogfileScope::ZOOM_FRAME});

LogfileScope::LogfileScope(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

interactive::LogfileScope* LogfileScope::get_scope(QString p_name) {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (java::fr_eq(LogfileScope::arr[i]->name.compare(p_name), 0)) {
            return java::narrow<interactive::LogfileScope*>(LogfileScope::arr[i]);
        }
    }
    return nullptr;
}

bool LogfileScope::is_end_scope() {
    return java::fr_num((java::fr_eq(this, this->COMPLETE_SCOPE) || java::fr_eq(this, this->CANCEL_SCOPE)));
}

LogfileScope_CornerlistScope::LogfileScope_CornerlistScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CornerlistScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(location, nullptr)) {
        return nullptr;
    }
    interactive::InteractiveState* interactive_state = java::narrow<interactive::InteractiveState*>(this->start_scope(java::narrow<geometry::planar::FloatPoint*>(location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling)));
    if (java::fr_eq(interactive_state, nullptr)) {
        return nullptr;
    }
    (java::fr_assign(p_board_handling->interactive_state, interactive_state));
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(p_return_state);
    for (; ; ) {
        (java::fr_assign(location, p_logfile->read_corner()));
        if ((!java::fr_eq(location, nullptr))) {
            interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive_state->process_logfile_point(java::narrow<geometry::planar::FloatPoint*>(location)));
            if ((!java::fr_eq(new_state, interactive_state))) {
                (java::fr_assign(return_state, new_state));
                break;
            }
        } else {
            interactive::LogfileScope* next_scope = java::narrow<interactive::LogfileScope*>(p_logfile->start_read_scope());
            if (java::fr_eq(next_scope, nullptr)) {
                break;
            }
            interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(next_scope->read_scope(java::narrow<interactive::Logfile*>(p_logfile), java::narrow<interactive::InteractiveState*>(interactive_state), java::narrow<interactive::BoardHandling*>(p_board_handling)));
            if (next_scope->is_end_scope()) {
                (java::fr_assign(return_state, new_state));
                break;
            }
        }
    }
    return java::narrow<interactive::InteractiveState*>(return_state);
}

LogfileScope_CreateTraceScope::LogfileScope_CreateTraceScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CreateTraceScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::RouteState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_CreateTileScope::LogfileScope_CreateTileScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CreateTileScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::TileConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_CreateCircleScope::LogfileScope_CreateCircleScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CreateCircleScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::CircleConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_CreatePolygonShapeScope::LogfileScope_CreatePolygonShapeScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CreatePolygonShapeScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::PolygonShapeConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_AddHoleScope::LogfileScope_AddHoleScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_AddHoleScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::HoleConstructionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_DragItemScope::LogfileScope_DragItemScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_DragItemScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::DragItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_MakeSpaceScope::LogfileScope_MakeSpaceScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_MakeSpaceScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(interactive::MakeSpaceState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
}

LogfileScope_CopyItemScope::LogfileScope_CopyItemScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CopyItemScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(java::narrow<interactive::SelectedItemState*>(p_return_state)->get_item_list());
        (java::fr_assign(result, interactive::CopyItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), item_list, java::narrow<interactive::InteractiveState*>(p_return_state->return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x70\x79\x49\x74\x65\x6d\x53\x63\x6f\x70\x65\x2e\x73\x74\x61\x72\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 52));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_MoveItemScope::LogfileScope_MoveItemScope(QString p_name) : interactive::LogfileScope_CornerlistScope(p_name) {

}

interactive::InteractiveState* LogfileScope_MoveItemScope::start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(java::narrow<interactive::SelectedItemState*>(p_return_state)->get_item_list());
        (java::fr_assign(result, interactive::MoveItemState::get_instance(java::narrow<geometry::planar::FloatPoint*>(p_location), item_list, java::narrow<interactive::InteractiveState*>(p_return_state->return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4d\x6f\x76\x65\x43\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x2e\x73\x74\x61\x72\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 52));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* LogfileScope_MoveItemScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(interactive::LogfileScope_CornerlistScope::read_scope(p_logfile, p_return_state, p_board_handling));
    if (java::fr_eq(new_state, nullptr)) {
        return nullptr;
    }
    return java::narrow<interactive::InteractiveState*>(new_state->return_state);
}

LogfileScope_Turn90DegreeScope::LogfileScope_Turn90DegreeScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_Turn90DegreeScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::MoveItemState*>(p_return_state) != nullptr)) {
        int32_t factor = java::fr_num(p_logfile->read_int());
        java::narrow<interactive::MoveItemState*>(p_return_state)->turn_90_degree(java::fr_num(factor));
        return java::narrow<interactive::InteractiveState*>(p_return_state);
    }
    java::lang::System::out.println(QString::fromUtf8("\x54\x75\x72\x6e\x39\x30\x44\x65\x67\x72\x65\x65\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 55));
    return nullptr;
}

LogfileScope_RotateScope::LogfileScope_RotateScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_RotateScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::MoveItemState*>(p_return_state) != nullptr)) {
        int32_t angle = java::fr_num(p_logfile->read_int());
        java::narrow<interactive::MoveItemState*>(p_return_state)->rotate(java::fr_num(angle));
        return java::narrow<interactive::InteractiveState*>(p_return_state);
    }
    java::lang::System::out.println(QString::fromUtf8("\x52\x6f\x74\x61\x74\x65\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 49));
    return nullptr;
}

LogfileScope_ChangePlacementSideScope::LogfileScope_ChangePlacementSideScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ChangePlacementSideScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::MoveItemState*>(p_return_state) != nullptr)) {
        java::narrow<interactive::MoveItemState*>(p_return_state)->change_placement_side();
        return java::narrow<interactive::InteractiveState*>(p_return_state);
    }
    java::lang::System::out.println(QString::fromUtf8("\x43\x68\x61\x6e\x67\x65\x50\x6c\x61\x63\x65\x6d\x65\x6e\x74\x53\x69\x64\x65\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 62));
    return nullptr;
}

LogfileScope_SetZoomWithWheelScope::LogfileScope_SetZoomWithWheelScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetZoomWithWheelScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::MoveItemState*>(p_return_state) != nullptr)) {
        int32_t int_value = java::fr_num(p_logfile->read_int());
        if (java::fr_eq(int_value, 0)) {
            p_board_handling->settings->set_zoom_with_wheel(java::fr_num(false));
        } else {
            p_board_handling->settings->set_zoom_with_wheel(java::fr_num(true));
        }
        return java::narrow<interactive::InteractiveState*>(p_return_state);
    }
    java::lang::System::out.println(QString::fromUtf8("\x53\x65\x74\x52\x6f\x74\x61\x74\x65\x57\x69\x74\x68\x57\x68\x65\x65\x6c\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x70\x5f\x72\x65\x74\x75\x72\x6e\x5f\x73\x74\x61\x74\x65", 61));
    return nullptr;
}

LogfileScope_ChangeLayerScope::LogfileScope_ChangeLayerScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ChangeLayerScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_layer = java::fr_num(p_logfile->read_int());
    p_return_state->change_layer_action(java::fr_num(new_layer));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_StartSelectScope::LogfileScope_StartSelectScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_StartSelectScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    while (!(java::narrow<interactive::MenuState*>(p_return_state) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x74\x61\x72\x74\x53\x65\x6c\x65\x63\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6d\x65\x6e\x75\x20\x73\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
            (java::fr_assign(p_return_state, p_return_state->return_state));
        }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(location, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x74\x61\x72\x74\x53\x65\x6c\x65\x63\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x63\x6f\x72\x6e\x65\x72", 50));
        return nullptr;
    }
    return java::narrow<interactive::InteractiveState*>(java::narrow<interactive::MenuState*>(p_return_state)->select_items(java::narrow<geometry::planar::FloatPoint*>(location)));
}

LogfileScope_ToggleSelectScope::LogfileScope_ToggleSelectScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ToggleSelectScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if (!(java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x6f\x67\x67\x6c\x65\x53\x65\x6c\x65\x63\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 56));
        return nullptr;
    }
    geometry::planar::FloatPoint* location = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(location, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x6f\x67\x67\x6c\x65\x53\x65\x6c\x65\x63\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x63\x6f\x72\x6e\x65\x72", 51));
        return nullptr;
    }
    return java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(p_return_state)->toggle_select(java::narrow<geometry::planar::FloatPoint*>(location)));
}

LogfileScope_SelectRegionScope::LogfileScope_SelectRegionScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SelectRegionScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if (!(java::narrow<interactive::MenuState*>(p_return_state) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x6c\x65\x63\x74\x52\x65\x67\x69\x6f\x6e\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6d\x65\x6e\x75\x20\x73\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 49));
    }
    geometry::planar::FloatPoint* lower_left = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(lower_left, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x6c\x65\x63\x74\x52\x65\x67\x69\x6f\x6e\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x63\x6f\x72\x6e\x65\x72", 51));
        return nullptr;
    }
    interactive::InteractiveState* curr_state = java::narrow<interactive::InteractiveState*>(interactive::SelectItemsInRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(lower_left), java::narrow<interactive::InteractiveState*>(p_return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
    geometry::planar::FloatPoint* upper_right = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(upper_right, nullptr)) {
        return java::narrow<interactive::InteractiveState*>(curr_state);
    }
    p_board_handling->set_current_mouse_position(java::narrow<geometry::planar::FloatPoint*>(upper_right));
    return java::narrow<interactive::InteractiveState*>(curr_state->complete());
}

LogfileScope_CutoutRouteScope::LogfileScope_CutoutRouteScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CutoutRouteScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if (!(java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x75\x74\x6f\x75\x74\x52\x6f\x75\x74\x65\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 54));
    }
    java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(java::narrow<interactive::SelectedItemState*>(p_return_state)->get_item_list());
    geometry::planar::FloatPoint* lower_left = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(lower_left, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x75\x74\x6f\x75\x74\x52\x6f\x75\x74\x65\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x61\x64\x20\x63\x6f\x72\x6e\x65\x72", 50));
        return nullptr;
    }
    interactive::InteractiveState* curr_state = java::narrow<interactive::InteractiveState*>(interactive::CutoutRouteState::get_instance(item_list, java::narrow<geometry::planar::FloatPoint*>(lower_left), java::narrow<interactive::InteractiveState*>(p_return_state->return_state), java::narrow<interactive::BoardHandling*>(p_board_handling), java::narrow<interactive::Logfile*>(nullptr)));
    geometry::planar::FloatPoint* upper_right = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    if (java::fr_eq(upper_right, nullptr)) {
        return java::narrow<interactive::InteractiveState*>(curr_state);
    }
    p_board_handling->set_current_mouse_position(java::narrow<geometry::planar::FloatPoint*>(upper_right));
    return java::narrow<interactive::InteractiveState*>(curr_state->complete());
}

LogfileScope_DeleteSelectedScope::LogfileScope_DeleteSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_DeleteSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->delete_items()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x65\x6c\x65\x74\x65\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 58));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_OptimizeSelectedScope::LogfileScope_OptimizeSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_OptimizeSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->pull_tight(java::narrow<datastructures::Stoppable*>(nullptr))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x65\x6c\x65\x74\x65\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 58));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_AutorouteSelectedScope::LogfileScope_AutorouteSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_AutorouteSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->autoroute(java::narrow<datastructures::Stoppable*>(nullptr))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_FanoutSelectedScope::LogfileScope_FanoutSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_FanoutSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->fanout(java::narrow<datastructures::Stoppable*>(nullptr))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x46\x61\x6e\x6f\x75\x74\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 58));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_AssignClearanceClassScope::LogfileScope_AssignClearanceClassScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_AssignClearanceClassScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        int32_t int_value = java::fr_num(p_logfile->read_int());
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->assign_clearance_class(java::fr_num(int_value))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x41\x73\x73\x69\x67\x6e\x53\x65\x6c\x65\x63\x74\x65\x64\x54\x6f\x4e\x65\x77\x4e\x65\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 66));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_AssignSelectedToNewNetScope::LogfileScope_AssignSelectedToNewNetScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_AssignSelectedToNewNetScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->assign_items_to_new_net()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x41\x73\x73\x69\x67\x6e\x53\x65\x6c\x65\x63\x74\x65\x64\x54\x6f\x4e\x65\x77\x4e\x65\x74\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 66));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_AssignSelectedToNewGroupScope::LogfileScope_AssignSelectedToNewGroupScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_AssignSelectedToNewGroupScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* result = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(result, java::narrow<interactive::SelectedItemState*>(p_return_state)->assign_items_to_new_group()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x41\x73\x73\x69\x67\x6e\x53\x65\x6c\x65\x63\x74\x65\x64\x54\x6f\x4e\x65\x77\x47\x72\x6f\x75\x70\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 68));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

LogfileScope_ExtendToWholeConnectedSetsScope::LogfileScope_ExtendToWholeConnectedSetsScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ExtendToWholeConnectedSetsScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* return_state = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(return_state, java::narrow<interactive::SelectedItemState*>(p_return_state)->extent_to_whole_connected_sets()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x45\x78\x74\x65\x6e\x64\x54\x6f\x57\x68\x6f\x6c\x65\x43\x6f\x6e\x6e\x65\x63\x74\x65\x64\x53\x65\x74\x73\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 70));
    }
    return java::narrow<interactive::InteractiveState*>(return_state);
}

LogfileScope_ExtendToWholeComponentsScope::LogfileScope_ExtendToWholeComponentsScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ExtendToWholeComponentsScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* return_state = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(return_state, java::narrow<interactive::SelectedItemState*>(p_return_state)->extent_to_whole_components()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x45\x78\x74\x65\x6e\x64\x54\x6f\x57\x68\x6f\x6c\x65\x47\x72\x6f\x75\x70\x73\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 63));
    }
    return java::narrow<interactive::InteractiveState*>(return_state);
}

LogfileScope_ExtendToWholeNetsScope::LogfileScope_ExtendToWholeNetsScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ExtendToWholeNetsScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* return_state = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(return_state, java::narrow<interactive::SelectedItemState*>(p_return_state)->extent_to_whole_nets()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x45\x78\x74\x65\x6e\x64\x54\x6f\x57\x68\x6f\x6c\x65\x4e\x65\x74\x73\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
    }
    return java::narrow<interactive::InteractiveState*>(return_state);
}

LogfileScope_ExtendToWholeConnectionsScope::LogfileScope_ExtendToWholeConnectionsScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ExtendToWholeConnectionsScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    interactive::InteractiveState* return_state = nullptr;
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        (java::fr_assign(return_state, java::narrow<interactive::SelectedItemState*>(p_return_state)->extent_to_whole_connections()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x45\x78\x74\x65\x6e\x64\x54\x6f\x57\x68\x6f\x6c\x65\x43\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x73\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 68));
    }
    return java::narrow<interactive::InteractiveState*>(return_state);
}

LogfileScope_FixSelectedScope::LogfileScope_FixSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_FixSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::narrow<interactive::SelectedItemState*>(p_return_state)->fix_items();
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x46\x69\x78\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 55));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_UnfixSelectedScope::LogfileScope_UnfixSelectedScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_UnfixSelectedScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
        java::narrow<interactive::SelectedItemState*>(p_return_state)->unfix_items();
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x55\x6e\x66\x69\x78\x53\x65\x6c\x65\x63\x74\x65\x64\x53\x63\x6f\x70\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x65\x6c\x65\x63\x74\x65\x64\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 57));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_CompleteScope::LogfileScope_CompleteScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CompleteScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(p_return_state->complete());
}

LogfileScope_CancelScope::LogfileScope_CancelScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CancelScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveState*>(p_return_state->cancel());
}

LogfileScope_SetTraceHalfWidthScope::LogfileScope_SetTraceHalfWidthScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetTraceHalfWidthScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t layer = java::fr_num(p_logfile->read_int());
    int32_t new_half_width = java::fr_num(p_logfile->read_int());
    p_board_handling->get_routing_board()->rules->set_default_trace_half_width(java::fr_num(layer), java::fr_num(new_half_width));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetPullTightRegionWidthScope::LogfileScope_SetPullTightRegionWidthScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetPullTightRegionWidthScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_tidy_width = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->trace_pull_tight_region_width, new_tidy_width));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetPushEnabledScope::LogfileScope_SetPushEnabledScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetPushEnabledScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t int_value = java::fr_num(p_logfile->read_int());
    if (java::fr_eq(int_value, 0)) {
        (java::fr_assign(p_board_handling->settings->push_enabled, false));
    } else {
        (java::fr_assign(p_board_handling->settings->push_enabled, true));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetDragComponentsEnabledScope::LogfileScope_SetDragComponentsEnabledScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetDragComponentsEnabledScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t int_value = java::fr_num(p_logfile->read_int());
    if (java::fr_eq(int_value, 0)) {
        (java::fr_assign(p_board_handling->settings->drag_components_enabled, false));
    } else {
        (java::fr_assign(p_board_handling->settings->drag_components_enabled, true));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetPullTightAccuracyScope::LogfileScope_SetPullTightAccuracyScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetPullTightAccuracyScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_accuracy = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->trace_pull_tight_accuracy, new_accuracy));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetIgnoreConductionScope::LogfileScope_SetIgnoreConductionScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetIgnoreConductionScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t int_value = java::fr_num(p_logfile->read_int());
    p_board_handling->get_routing_board()->change_conduction_is_obstacle(java::fr_num(java::fr_eq(int_value, 0)));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetLayerScope::LogfileScope_SetLayerScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetLayerScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_layer = java::fr_num(p_logfile->read_int());
    p_board_handling->set_layer(java::fr_num(new_layer));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetClearanceCompensationScope::LogfileScope_SetClearanceCompensationScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetClearanceCompensationScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_clearance_type = java::fr_num(p_logfile->read_int());
    if (java::fr_eq(new_clearance_type, 0)) {
        p_board_handling->get_routing_board()->search_tree_manager->set_clearance_compensation_used(java::fr_num(false));
    } else {
        p_board_handling->get_routing_board()->search_tree_manager->set_clearance_compensation_used(java::fr_num(true));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetManualTraceHalfWidthScope::LogfileScope_SetManualTraceHalfWidthScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetManualTraceHalfWidthScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t layer = java::fr_num(p_logfile->read_int());
    int32_t half_width = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->manual_trace_half_width_arr[layer], half_width));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetManualTraceClearanceClassScope::LogfileScope_SetManualTraceClearanceClassScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetManualTraceClearanceClassScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t index = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->manual_trace_clearance_class, index));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetManualTraceWidthSelectionScope::LogfileScope_SetManualTraceWidthSelectionScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetManualTraceWidthSelectionScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t manual_selection = java::fr_num(p_logfile->read_int());
    if (java::fr_eq(manual_selection, 0)) {
        (java::fr_assign(p_board_handling->settings->manual_rule_selection, false));
    } else {
        (java::fr_assign(p_board_handling->settings->manual_rule_selection, true));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetSnapAngleScope::LogfileScope_SetSnapAngleScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetSnapAngleScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_snap_angle_no = java::fr_num(p_logfile->read_int());
    p_board_handling->get_routing_board()->rules->set_trace_angle_restriction(java::narrow<board::AngleRestriction*>(board::AngleRestriction::arr[new_snap_angle_no]));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetSelectOnAllLayerScope::LogfileScope_SetSelectOnAllLayerScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetSelectOnAllLayerScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_value = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->select_on_all_visible_layers, (!java::fr_eq(new_value, 0))));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetStitchRouteScope::LogfileScope_SetStitchRouteScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetStitchRouteScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t new_value = java::fr_num(p_logfile->read_int());
    (java::fr_assign(p_board_handling->settings->is_stitch_route, (!java::fr_eq(new_value, 0))));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_SetSelectableScope::LogfileScope_SetSelectableScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_SetSelectableScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    int32_t item_type_no = java::fr_num(p_logfile->read_int());
    int32_t selection = java::fr_num(p_logfile->read_int());
    board::ItemSelectionFilter_SelectableChoices* item_type = java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::values()[item_type_no]);
    if (java::fr_eq(selection, 0)) {
        p_board_handling->settings->item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(item_type), java::fr_num(false));
        if ((java::narrow<interactive::SelectedItemState*>(p_return_state) != nullptr)) {
            java::narrow<interactive::SelectedItemState*>(p_return_state)->filter();
        }
    } else {
        p_board_handling->settings->item_selection_filter->set_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(item_type), java::fr_num(true));
    }
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_UndoScope::LogfileScope_UndoScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_UndoScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    p_board_handling->get_routing_board()->undo(nullptr);
    p_board_handling->repaint();
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_RedoScope::LogfileScope_RedoScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_RedoScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    p_board_handling->get_routing_board()->redo(nullptr);
    p_board_handling->repaint();
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_GenerateSnapshotScope::LogfileScope_GenerateSnapshotScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_GenerateSnapshotScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    p_board_handling->get_routing_board()->generate_snapshot();
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_CenterDisplayScope::LogfileScope_CenterDisplayScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_CenterDisplayScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    geometry::planar::FloatPoint* curr_location = java::narrow<geometry::planar::FloatPoint*>(p_logfile->read_corner());
    java::awt::geom::Point2D* new_center = java::narrow<java::awt::geom::Point2D*>(new java::awt::geom::Point2D(curr_location->x, curr_location->y));
    p_board_handling->get_panel()->center_display(java::narrow<java::awt::geom::Point2D*>(new_center));
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}

LogfileScope_ZoomFrameScope::LogfileScope_ZoomFrameScope(QString p_name) : interactive::LogfileScope(p_name) {

}

interactive::InteractiveState* LogfileScope_ZoomFrameScope::read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) {
    java::awt::geom::Point2D* lower_left = java::narrow<java::awt::geom::Point2D*>(p_board_handling->graphics_context->coordinate_transform->board_to_screen(p_logfile->read_corner()));
    java::awt::geom::Point2D* upper_right = java::narrow<java::awt::geom::Point2D*>(p_board_handling->graphics_context->coordinate_transform->board_to_screen(p_logfile->read_corner()));
    p_board_handling->get_panel()->zoom_frame(java::narrow<java::awt::geom::Point2D*>(lower_left), java::narrow<java::awt::geom::Point2D*>(upper_right));
    p_board_handling->repaint();
    return java::narrow<interactive::InteractiveState*>(p_return_state);
}
}
