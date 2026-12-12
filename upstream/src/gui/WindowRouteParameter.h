#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowRouteParameter : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777206LL;
    WindowRouteParameter(gui::BoardFrame* p_board_frame);
    virtual void dispose();
    virtual bool read(java::io::ObjectInputStream* p_object_stream);
    virtual void save(java::io::ObjectOutputStream* p_object_stream);
    virtual void refresh();
    virtual void parent_iconified();
    virtual void parent_deiconified();
    virtual void set_pull_tight_region_width(int32_t p_slider_value);
    interactive::BoardHandling* board_handling = nullptr;
    java::util::Locale current_locale{};
    gui::WindowManualRules* manual_rule_window = nullptr;
    gui::WindowRouteDetail* detail_window = nullptr;
    QSlider* region_slider = nullptr;
    java::swing::JFormattedTextField* region_width_field = nullptr;
    java::swing::JFormattedTextField* edge_to_turn_dist_field = nullptr;
    java::swing::JRadioButton* snap_angle_90_button = nullptr;
    java::swing::JRadioButton* snap_angle_45_button = nullptr;
    java::swing::JRadioButton* snap_angle_none_button = nullptr;
    java::swing::JRadioButton* dynamic_button = nullptr;
    java::swing::JRadioButton* stitch_button = nullptr;
    java::swing::JRadioButton* automatic_button = nullptr;
    java::swing::JRadioButton* manual_button = nullptr;
    java::swing::JCheckBox* shove_check_box = nullptr;
    java::swing::JCheckBox* drag_component_check_box = nullptr;
    java::swing::JCheckBox* ignore_conduction_check_box = nullptr;
    java::swing::JCheckBox* via_snap_to_smd_center_check_box = nullptr;
    java::swing::JCheckBox* hilight_routing_obstacle_check_box = nullptr;
    java::swing::JCheckBox* neckdown_check_box = nullptr;
    java::swing::JCheckBox* restrict_pin_exit_directions_check_box = nullptr;
    gui::WindowRouteParameter_DetailListener* detail_listener = nullptr;
    gui::WindowRouteParameter_ManualTraceWidthListener* manual_trace_width_listener = nullptr;
    bool key_input_completed = false;
    static constexpr int32_t c_max_slider_value = 999;
    static constexpr int32_t c_region_scale_factor = 200;
    using gui::BoardSavableSubWindow::read;
    using gui::BoardSubWindow::parent_deiconified;
    using gui::BoardSubWindow::parent_iconified;
    using gui::BoardSavableSubWindow::refresh;
    using gui::BoardSavableSubWindow::save;
    WindowRouteParameter();
    virtual ~WindowRouteParameter() = default;
};
class WindowRouteParameter_SnapAngle90Listener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_SnapAngle90Listener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_SnapAngle90Listener() = default;
    virtual ~WindowRouteParameter_SnapAngle90Listener() = default;
};
class WindowRouteParameter_SnapAngle45Listener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_SnapAngle45Listener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_SnapAngle45Listener() = default;
    virtual ~WindowRouteParameter_SnapAngle45Listener() = default;
};
class WindowRouteParameter_SnapAngleNoneListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_SnapAngleNoneListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_SnapAngleNoneListener() = default;
    virtual ~WindowRouteParameter_SnapAngleNoneListener() = default;
};
class WindowRouteParameter_DynamicRouteListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_DynamicRouteListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_DynamicRouteListener() = default;
    virtual ~WindowRouteParameter_DynamicRouteListener() = default;
};
class WindowRouteParameter_StitchRouteListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_StitchRouteListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_StitchRouteListener() = default;
    virtual ~WindowRouteParameter_StitchRouteListener() = default;
};
class WindowRouteParameter_DetailListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    bool first_time = false;
    WindowRouteParameter_DetailListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_DetailListener() = default;
    virtual ~WindowRouteParameter_DetailListener() = default;
};
class WindowRouteParameter_AutomaticTraceWidthListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_AutomaticTraceWidthListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_AutomaticTraceWidthListener() = default;
    virtual ~WindowRouteParameter_AutomaticTraceWidthListener() = default;
};
class WindowRouteParameter_ManualTraceWidthListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    bool first_time = false;
    WindowRouteParameter_ManualTraceWidthListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_ManualTraceWidthListener() = default;
    virtual ~WindowRouteParameter_ManualTraceWidthListener() = default;
};
class WindowRouteParameter_ShoveListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_ShoveListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_ShoveListener() = default;
    virtual ~WindowRouteParameter_ShoveListener() = default;
};
class WindowRouteParameter_ViaSnapToSMDCenterListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_ViaSnapToSMDCenterListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_ViaSnapToSMDCenterListener() = default;
    virtual ~WindowRouteParameter_ViaSnapToSMDCenterListener() = default;
};
class WindowRouteParameter_IgnoreConductionListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_IgnoreConductionListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_IgnoreConductionListener() = default;
    virtual ~WindowRouteParameter_IgnoreConductionListener() = default;
};
class WindowRouteParameter_HilightObstacleListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_HilightObstacleListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_HilightObstacleListener() = default;
    virtual ~WindowRouteParameter_HilightObstacleListener() = default;
};
class WindowRouteParameter_DragComponentListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_DragComponentListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_DragComponentListener() = default;
    virtual ~WindowRouteParameter_DragComponentListener() = default;
};
class WindowRouteParameter_NeckDownListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_NeckDownListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_NeckDownListener() = default;
    virtual ~WindowRouteParameter_NeckDownListener() = default;
};
class WindowRouteParameter_RestrictPinExitDirectionsListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowRouteParameter_RestrictPinExitDirectionsListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_RestrictPinExitDirectionsListener() = default;
    virtual ~WindowRouteParameter_RestrictPinExitDirectionsListener() = default;
};
class WindowRouteParameter_EdgeToTurnDistFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowRouteParameter_EdgeToTurnDistFieldKeyListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_EdgeToTurnDistFieldKeyListener() = default;
    virtual ~WindowRouteParameter_EdgeToTurnDistFieldKeyListener() = default;
};
class WindowRouteParameter_EdgeToTurnDistFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowRouteParameter_EdgeToTurnDistFieldFocusListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_EdgeToTurnDistFieldFocusListener() = default;
    virtual ~WindowRouteParameter_EdgeToTurnDistFieldFocusListener() = default;
};
class WindowRouteParameter_RegionWidthFieldKeyListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void keyTyped(java::awt::event::KeyEvent p_evt);
    WindowRouteParameter_RegionWidthFieldKeyListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_RegionWidthFieldKeyListener() = default;
    virtual ~WindowRouteParameter_RegionWidthFieldKeyListener() = default;
};
class WindowRouteParameter_RegionWidthFieldFocusListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void focusLost(java::awt::event::FocusEvent p_evt);
    virtual void focusGained(java::awt::event::FocusEvent p_evt);
    WindowRouteParameter_RegionWidthFieldFocusListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_RegionWidthFieldFocusListener() = default;
    virtual ~WindowRouteParameter_RegionWidthFieldFocusListener() = default;
};
class WindowRouteParameter_SliderChangeListener : public virtual java::lang::Object {
public:
    gui::WindowRouteParameter* this$0 = nullptr;
    virtual void stateChanged(javax::swing::event::ChangeEvent* evt);
    WindowRouteParameter_SliderChangeListener(gui::WindowRouteParameter* p_this$0);
    WindowRouteParameter_SliderChangeListener() = default;
    virtual ~WindowRouteParameter_SliderChangeListener() = default;
};
}
