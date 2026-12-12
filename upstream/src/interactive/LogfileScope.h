#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "interactive/LogfileScope.h"
namespace interactive {
class LogfileScope : public virtual java::lang::Object {
public:
    static interactive::LogfileScope* UNDO;
    static interactive::LogfileScope* REDO;
    static interactive::LogfileScope* GENERATE_SNAPSHOT;
    static interactive::LogfileScope* SET_CLEARANCE_COMPENSATION;
    static interactive::LogfileScope* SET_DRAG_COMPONENTS_ENABLED;
    static interactive::LogfileScope* SET_LAYER;
    static interactive::LogfileScope* SET_MANUAL_TRACE_CLEARANCE_CLASS;
    static interactive::LogfileScope* SET_MANUAL_TRACE_HALF_WIDTH;
    static interactive::LogfileScope* SET_MANUAL_TRACEWITH_SELECTION;
    static interactive::LogfileScope* SET_PULL_TIGHT_ACCURACY;
    static interactive::LogfileScope* SET_PULL_TIGHT_REGION_WIDTH;
    static interactive::LogfileScope* SET_PUSH_ENABLED;
    static interactive::LogfileScope* SET_SNAP_ANGLE;
    static interactive::LogfileScope* SET_SELECTABLE;
    static interactive::LogfileScope* SET_SELECT_ON_ALL_LAYER;
    static interactive::LogfileScope* SET_STITCH_ROUTE;
    static interactive::LogfileScope* SET_TRACE_HALF_WIDTH;
    static interactive::LogfileScope* SET_IGNORE_CONDUCTION;
    static interactive::LogfileScope* START_SELECT;
    static interactive::LogfileScope* TOGGLE_SELECT;
    static interactive::LogfileScope* SELECT_REGION;
    static interactive::LogfileScope* EXTEND_TO_WHOLE_CONNECTED_SETS;
    static interactive::LogfileScope* EXTEND_TO_WHOLE_CONNECTIONS;
    static interactive::LogfileScope* EXTEND_TO_WHOLE_COMPONENTS;
    static interactive::LogfileScope* EXTEND_TO_WHOLE_NETS;
    static interactive::LogfileScope* ASSIGN_CLEARANCE_CLASS;
    static interactive::LogfileScope* ASSIGN_SELECTED_TO_NEW_NET;
    static interactive::LogfileScope* ASSIGN_SELECTED_TO_NEW_GROUP;
    static interactive::LogfileScope* FIX_SELECTED_ITEMS;
    static interactive::LogfileScope* UNFIX_SELECTED_ITEMS;
    static interactive::LogfileScope* DELETE_SELECTED;
    static interactive::LogfileScope* CUTOUT_ROUTE;
    static interactive::LogfileScope* OPTIMIZE_SELECTED;
    static interactive::LogfileScope* AUTOROUTE_SELECTED;
    static interactive::LogfileScope* FANOUT_SELECTED;
    static interactive::LogfileScope* COMPLETE_SCOPE;
    static interactive::LogfileScope* CANCEL_SCOPE;
    static interactive::LogfileScope* CREATING_TILE;
    static interactive::LogfileScope* CREATING_CIRCLE;
    static interactive::LogfileScope* CREATING_POLYGONSHAPE;
    static interactive::LogfileScope* ADDING_HOLE;
    static interactive::LogfileScope* CREATING_TRACE;
    static interactive::LogfileScope* CHANGE_LAYER;
    static interactive::LogfileScope* DRAGGING_ITEMS;
    static interactive::LogfileScope* MAKING_SPACE;
    static interactive::LogfileScope* COPYING_ITEMS;
    static interactive::LogfileScope* MOVE_ITEMS;
    static interactive::LogfileScope* TURN_90_DEGREE;
    static interactive::LogfileScope* ROTATE;
    static interactive::LogfileScope* CHANGE_PLACEMENT_SIDE;
    static interactive::LogfileScope* SET_ZOOM_WITH_WHEEL;
    static interactive::LogfileScope* CENTER_DISPLAY;
    static interactive::LogfileScope* ZOOM_FRAME;
    static java::Array<interactive::LogfileScope*> arr;
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) = 0;
    static interactive::LogfileScope* get_scope(QString p_name);
    LogfileScope(QString p_name);
    virtual bool is_end_scope();
    QString name{};
    LogfileScope() = default;
    virtual ~LogfileScope() = default;
};
class LogfileScope_CornerlistScope : public interactive::LogfileScope {
public:
    LogfileScope_CornerlistScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling) = 0;
    using interactive::LogfileScope::read_scope;
    LogfileScope_CornerlistScope() = default;
    virtual ~LogfileScope_CornerlistScope() = default;
};
class LogfileScope_CreateTraceScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_CreateTraceScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_CreateTraceScope() = default;
    virtual ~LogfileScope_CreateTraceScope() = default;
};
class LogfileScope_CreateTileScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_CreateTileScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_CreateTileScope() = default;
    virtual ~LogfileScope_CreateTileScope() = default;
};
class LogfileScope_CreateCircleScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_CreateCircleScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_CreateCircleScope() = default;
    virtual ~LogfileScope_CreateCircleScope() = default;
};
class LogfileScope_CreatePolygonShapeScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_CreatePolygonShapeScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_CreatePolygonShapeScope() = default;
    virtual ~LogfileScope_CreatePolygonShapeScope() = default;
};
class LogfileScope_AddHoleScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_AddHoleScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_AddHoleScope() = default;
    virtual ~LogfileScope_AddHoleScope() = default;
};
class LogfileScope_DragItemScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_DragItemScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_DragItemScope() = default;
    virtual ~LogfileScope_DragItemScope() = default;
};
class LogfileScope_MakeSpaceScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_MakeSpaceScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_MakeSpaceScope() = default;
    virtual ~LogfileScope_MakeSpaceScope() = default;
};
class LogfileScope_CopyItemScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_CopyItemScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_CopyItemScope() = default;
    virtual ~LogfileScope_CopyItemScope() = default;
};
class LogfileScope_MoveItemScope : public interactive::LogfileScope_CornerlistScope {
public:
    LogfileScope_MoveItemScope(QString p_name);
    virtual interactive::InteractiveState* start_scope(geometry::planar::FloatPoint* p_location, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope_CornerlistScope::read_scope;
    using interactive::LogfileScope_CornerlistScope::start_scope;
    LogfileScope_MoveItemScope() = default;
    virtual ~LogfileScope_MoveItemScope() = default;
};
class LogfileScope_Turn90DegreeScope : public interactive::LogfileScope {
public:
    LogfileScope_Turn90DegreeScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_Turn90DegreeScope() = default;
    virtual ~LogfileScope_Turn90DegreeScope() = default;
};
class LogfileScope_RotateScope : public interactive::LogfileScope {
public:
    LogfileScope_RotateScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_RotateScope() = default;
    virtual ~LogfileScope_RotateScope() = default;
};
class LogfileScope_ChangePlacementSideScope : public interactive::LogfileScope {
public:
    LogfileScope_ChangePlacementSideScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ChangePlacementSideScope() = default;
    virtual ~LogfileScope_ChangePlacementSideScope() = default;
};
class LogfileScope_SetZoomWithWheelScope : public interactive::LogfileScope {
public:
    LogfileScope_SetZoomWithWheelScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetZoomWithWheelScope() = default;
    virtual ~LogfileScope_SetZoomWithWheelScope() = default;
};
class LogfileScope_ChangeLayerScope : public interactive::LogfileScope {
public:
    LogfileScope_ChangeLayerScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ChangeLayerScope() = default;
    virtual ~LogfileScope_ChangeLayerScope() = default;
};
class LogfileScope_StartSelectScope : public interactive::LogfileScope {
public:
    LogfileScope_StartSelectScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_StartSelectScope() = default;
    virtual ~LogfileScope_StartSelectScope() = default;
};
class LogfileScope_ToggleSelectScope : public interactive::LogfileScope {
public:
    LogfileScope_ToggleSelectScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ToggleSelectScope() = default;
    virtual ~LogfileScope_ToggleSelectScope() = default;
};
class LogfileScope_SelectRegionScope : public interactive::LogfileScope {
public:
    LogfileScope_SelectRegionScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SelectRegionScope() = default;
    virtual ~LogfileScope_SelectRegionScope() = default;
};
class LogfileScope_CutoutRouteScope : public interactive::LogfileScope {
public:
    LogfileScope_CutoutRouteScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_CutoutRouteScope() = default;
    virtual ~LogfileScope_CutoutRouteScope() = default;
};
class LogfileScope_DeleteSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_DeleteSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_DeleteSelectedScope() = default;
    virtual ~LogfileScope_DeleteSelectedScope() = default;
};
class LogfileScope_OptimizeSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_OptimizeSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_OptimizeSelectedScope() = default;
    virtual ~LogfileScope_OptimizeSelectedScope() = default;
};
class LogfileScope_AutorouteSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_AutorouteSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_AutorouteSelectedScope() = default;
    virtual ~LogfileScope_AutorouteSelectedScope() = default;
};
class LogfileScope_FanoutSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_FanoutSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_FanoutSelectedScope() = default;
    virtual ~LogfileScope_FanoutSelectedScope() = default;
};
class LogfileScope_AssignClearanceClassScope : public interactive::LogfileScope {
public:
    LogfileScope_AssignClearanceClassScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_AssignClearanceClassScope() = default;
    virtual ~LogfileScope_AssignClearanceClassScope() = default;
};
class LogfileScope_AssignSelectedToNewNetScope : public interactive::LogfileScope {
public:
    LogfileScope_AssignSelectedToNewNetScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_AssignSelectedToNewNetScope() = default;
    virtual ~LogfileScope_AssignSelectedToNewNetScope() = default;
};
class LogfileScope_AssignSelectedToNewGroupScope : public interactive::LogfileScope {
public:
    LogfileScope_AssignSelectedToNewGroupScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_AssignSelectedToNewGroupScope() = default;
    virtual ~LogfileScope_AssignSelectedToNewGroupScope() = default;
};
class LogfileScope_ExtendToWholeConnectedSetsScope : public interactive::LogfileScope {
public:
    LogfileScope_ExtendToWholeConnectedSetsScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ExtendToWholeConnectedSetsScope() = default;
    virtual ~LogfileScope_ExtendToWholeConnectedSetsScope() = default;
};
class LogfileScope_ExtendToWholeComponentsScope : public interactive::LogfileScope {
public:
    LogfileScope_ExtendToWholeComponentsScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ExtendToWholeComponentsScope() = default;
    virtual ~LogfileScope_ExtendToWholeComponentsScope() = default;
};
class LogfileScope_ExtendToWholeNetsScope : public interactive::LogfileScope {
public:
    LogfileScope_ExtendToWholeNetsScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ExtendToWholeNetsScope() = default;
    virtual ~LogfileScope_ExtendToWholeNetsScope() = default;
};
class LogfileScope_ExtendToWholeConnectionsScope : public interactive::LogfileScope {
public:
    LogfileScope_ExtendToWholeConnectionsScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ExtendToWholeConnectionsScope() = default;
    virtual ~LogfileScope_ExtendToWholeConnectionsScope() = default;
};
class LogfileScope_FixSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_FixSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_FixSelectedScope() = default;
    virtual ~LogfileScope_FixSelectedScope() = default;
};
class LogfileScope_UnfixSelectedScope : public interactive::LogfileScope {
public:
    LogfileScope_UnfixSelectedScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_UnfixSelectedScope() = default;
    virtual ~LogfileScope_UnfixSelectedScope() = default;
};
class LogfileScope_CompleteScope : public interactive::LogfileScope {
public:
    LogfileScope_CompleteScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_CompleteScope() = default;
    virtual ~LogfileScope_CompleteScope() = default;
};
class LogfileScope_CancelScope : public interactive::LogfileScope {
public:
    LogfileScope_CancelScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_CancelScope() = default;
    virtual ~LogfileScope_CancelScope() = default;
};
class LogfileScope_SetTraceHalfWidthScope : public interactive::LogfileScope {
public:
    LogfileScope_SetTraceHalfWidthScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetTraceHalfWidthScope() = default;
    virtual ~LogfileScope_SetTraceHalfWidthScope() = default;
};
class LogfileScope_SetPullTightRegionWidthScope : public interactive::LogfileScope {
public:
    LogfileScope_SetPullTightRegionWidthScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetPullTightRegionWidthScope() = default;
    virtual ~LogfileScope_SetPullTightRegionWidthScope() = default;
};
class LogfileScope_SetPushEnabledScope : public interactive::LogfileScope {
public:
    LogfileScope_SetPushEnabledScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetPushEnabledScope() = default;
    virtual ~LogfileScope_SetPushEnabledScope() = default;
};
class LogfileScope_SetDragComponentsEnabledScope : public interactive::LogfileScope {
public:
    LogfileScope_SetDragComponentsEnabledScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetDragComponentsEnabledScope() = default;
    virtual ~LogfileScope_SetDragComponentsEnabledScope() = default;
};
class LogfileScope_SetPullTightAccuracyScope : public interactive::LogfileScope {
public:
    LogfileScope_SetPullTightAccuracyScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetPullTightAccuracyScope() = default;
    virtual ~LogfileScope_SetPullTightAccuracyScope() = default;
};
class LogfileScope_SetIgnoreConductionScope : public interactive::LogfileScope {
public:
    LogfileScope_SetIgnoreConductionScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetIgnoreConductionScope() = default;
    virtual ~LogfileScope_SetIgnoreConductionScope() = default;
};
class LogfileScope_SetLayerScope : public interactive::LogfileScope {
public:
    LogfileScope_SetLayerScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetLayerScope() = default;
    virtual ~LogfileScope_SetLayerScope() = default;
};
class LogfileScope_SetClearanceCompensationScope : public interactive::LogfileScope {
public:
    LogfileScope_SetClearanceCompensationScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetClearanceCompensationScope() = default;
    virtual ~LogfileScope_SetClearanceCompensationScope() = default;
};
class LogfileScope_SetManualTraceHalfWidthScope : public interactive::LogfileScope {
public:
    LogfileScope_SetManualTraceHalfWidthScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetManualTraceHalfWidthScope() = default;
    virtual ~LogfileScope_SetManualTraceHalfWidthScope() = default;
};
class LogfileScope_SetManualTraceClearanceClassScope : public interactive::LogfileScope {
public:
    LogfileScope_SetManualTraceClearanceClassScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetManualTraceClearanceClassScope() = default;
    virtual ~LogfileScope_SetManualTraceClearanceClassScope() = default;
};
class LogfileScope_SetManualTraceWidthSelectionScope : public interactive::LogfileScope {
public:
    LogfileScope_SetManualTraceWidthSelectionScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetManualTraceWidthSelectionScope() = default;
    virtual ~LogfileScope_SetManualTraceWidthSelectionScope() = default;
};
class LogfileScope_SetSnapAngleScope : public interactive::LogfileScope {
public:
    LogfileScope_SetSnapAngleScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetSnapAngleScope() = default;
    virtual ~LogfileScope_SetSnapAngleScope() = default;
};
class LogfileScope_SetSelectOnAllLayerScope : public interactive::LogfileScope {
public:
    LogfileScope_SetSelectOnAllLayerScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetSelectOnAllLayerScope() = default;
    virtual ~LogfileScope_SetSelectOnAllLayerScope() = default;
};
class LogfileScope_SetStitchRouteScope : public interactive::LogfileScope {
public:
    LogfileScope_SetStitchRouteScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetStitchRouteScope() = default;
    virtual ~LogfileScope_SetStitchRouteScope() = default;
};
class LogfileScope_SetSelectableScope : public interactive::LogfileScope {
public:
    LogfileScope_SetSelectableScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_SetSelectableScope() = default;
    virtual ~LogfileScope_SetSelectableScope() = default;
};
class LogfileScope_UndoScope : public interactive::LogfileScope {
public:
    LogfileScope_UndoScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_UndoScope() = default;
    virtual ~LogfileScope_UndoScope() = default;
};
class LogfileScope_RedoScope : public interactive::LogfileScope {
public:
    LogfileScope_RedoScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_RedoScope() = default;
    virtual ~LogfileScope_RedoScope() = default;
};
class LogfileScope_GenerateSnapshotScope : public interactive::LogfileScope {
public:
    LogfileScope_GenerateSnapshotScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_GenerateSnapshotScope() = default;
    virtual ~LogfileScope_GenerateSnapshotScope() = default;
};
class LogfileScope_CenterDisplayScope : public interactive::LogfileScope {
public:
    LogfileScope_CenterDisplayScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_CenterDisplayScope() = default;
    virtual ~LogfileScope_CenterDisplayScope() = default;
};
class LogfileScope_ZoomFrameScope : public interactive::LogfileScope {
public:
    LogfileScope_ZoomFrameScope(QString p_name);
    virtual interactive::InteractiveState* read_scope(interactive::Logfile* p_logfile, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling);
    using interactive::LogfileScope::read_scope;
    LogfileScope_ZoomFrameScope() = default;
    virtual ~LogfileScope_ZoomFrameScope() = default;
};
}
