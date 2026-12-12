#include "gui/WindowRouteParameter.h"
#include "gui/fr_package.h"
#include "board/PolylineTrace.h"
#include "geometry/planar/Polyline.h"
#include "board/AngleRestriction.h"
#include "board/Trace.h"
#include "board/TestLevel.h"
#include "rules/BoardRules.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowRouteParameter::WindowRouteParameter(gui::BoardFrame* p_board_frame) {
    this->key_input_completed = true;
    (java::fr_assign(this->board_handling, p_board_frame->board_panel->board_handling));
    (java::fr_assign(this->current_locale, p_board_frame->get_locale()));
    (java::fr_assign(this->detail_window, new gui::WindowRouteDetail(p_board_frame)));
    (java::fr_assign(this->manual_rule_window, new gui::WindowManualRules(p_board_frame)));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x52\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 34), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    this->setDefaultCloseOperation(DISPOSE_ON_CLOSE);    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);

    java::swing::JLabel* snap_angle_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65", 10))));
    snap_angle_label->setToolTipText(resources.getString(QString::fromUtf8("\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 18)));
    lay->addWidget(snap_angle_label);
    (java::fr_assign(this->snap_angle_90_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x39\x30\x5f\x64\x65\x67\x72\x65\x65", 9)))));
    (java::fr_assign(this->snap_angle_45_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x34\x35\x5f\x64\x65\x67\x72\x65\x65", 9)))));
    (java::fr_assign(this->snap_angle_none_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6e\x6f\x6e\x65", 4)))));
    snap_angle_90_button->addActionListener(new gui::WindowRouteParameter_SnapAngle90Listener(this));
    snap_angle_45_button->addActionListener(new gui::WindowRouteParameter_SnapAngle45Listener(this));
    snap_angle_none_button->addActionListener(new gui::WindowRouteParameter_SnapAngleNoneListener(this));
    java::swing::ButtonGroup* snap_angle_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    snap_angle_button_group->add(this->snap_angle_90_button);
    snap_angle_button_group->add(this->snap_angle_45_button);
    snap_angle_button_group->add(this->snap_angle_none_button);
    snap_angle_none_button->setSelected(true);
    lay->addWidget(this->snap_angle_90_button);
    lay->addWidget(this->snap_angle_45_button);
    lay->addWidget(this->snap_angle_none_button);
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    java::swing::JLabel* route_mode_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x65\x5f\x6d\x6f\x64\x65", 10))));
    lay->addWidget(route_mode_label);
    (java::fr_assign(this->dynamic_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x64\x79\x6e\x61\x6d\x69\x63", 7)))));
    (java::fr_assign(this->stitch_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x73\x74\x69\x74\x63\x68\x69\x6e\x67", 9)))));
    dynamic_button->addActionListener(new gui::WindowRouteParameter_DynamicRouteListener(this));
    stitch_button->addActionListener(new gui::WindowRouteParameter_StitchRouteListener(this));
    java::swing::ButtonGroup* route_mode_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    route_mode_button_group->add(this->dynamic_button);
    route_mode_button_group->add(this->stitch_button);
    dynamic_button->setSelected(true);
    lay->addWidget(this->dynamic_button);
    lay->addWidget(this->stitch_button);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    java::swing::JLabel* trace_widths_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x72\x75\x6c\x65\x5f\x73\x65\x6c\x65\x63\x74\x69\x6f\x6e", 14))));
    lay->addWidget(trace_widths_label);
    (java::fr_assign(this->automatic_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x6d\x61\x74\x69\x63", 9)))));
    (java::fr_assign(this->manual_button, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6d\x61\x6e\x75\x61\x6c", 6)))));
    automatic_button->addActionListener(new gui::WindowRouteParameter_AutomaticTraceWidthListener(this));
    (java::fr_assign(this->manual_trace_width_listener, new gui::WindowRouteParameter_ManualTraceWidthListener(this)));
    manual_button->addActionListener(this->manual_trace_width_listener);
    java::swing::ButtonGroup* trace_widths_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    trace_widths_button_group->add(this->automatic_button);
    trace_widths_button_group->add(this->manual_button);
    automatic_button->setSelected(true);
    lay->addWidget(this->automatic_button);
    lay->addWidget(this->manual_button);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->shove_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x70\x75\x73\x68\x26\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64", 18)))));
    this->shove_check_box->addActionListener(new gui::WindowRouteParameter_ShoveListener(this));
    this->shove_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x70\x75\x73\x68\x26\x73\x68\x6f\x76\x65\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 26)));
    lay->addWidget(this->shove_check_box);
    (java::fr_assign(this->drag_component_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64", 23)))));
    this->drag_component_check_box->addActionListener(new gui::WindowRouteParameter_DragComponentListener(this));
    this->drag_component_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x64\x72\x61\x67\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73\x5f\x65\x6e\x61\x62\x6c\x65\x64\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 31)));
    lay->addWidget(this->drag_component_check_box);
    (java::fr_assign(this->via_snap_to_smd_center_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x73\x6e\x61\x70\x5f\x74\x6f\x5f\x73\x6d\x64\x5f\x63\x65\x6e\x74\x65\x72", 22)))));
    this->via_snap_to_smd_center_check_box->addActionListener(new gui::WindowRouteParameter_ViaSnapToSMDCenterListener(this));
    this->via_snap_to_smd_center_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x73\x6e\x61\x70\x5f\x74\x6f\x5f\x73\x6d\x64\x5f\x63\x65\x6e\x74\x65\x72\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 30)));
    lay->addWidget(this->via_snap_to_smd_center_check_box);
    (java::fr_assign(this->hilight_routing_obstacle_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x68\x69\x6c\x69\x67\x68\x74\x5f\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65", 24)))));
    this->hilight_routing_obstacle_check_box->addActionListener(new gui::WindowRouteParameter_HilightObstacleListener(this));
    this->hilight_routing_obstacle_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x68\x69\x6c\x69\x67\x68\x74\x5f\x72\x6f\x75\x74\x69\x6e\x67\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 32)));
    lay->addWidget(this->hilight_routing_obstacle_check_box);
    (java::fr_assign(this->ignore_conduction_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61\x73", 23)))));
    this->ignore_conduction_check_box->addActionListener(new gui::WindowRouteParameter_IgnoreConductionListener(this));
    this->ignore_conduction_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x69\x67\x6e\x6f\x72\x65\x5f\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61\x73\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 31)));
    lay->addWidget(this->ignore_conduction_check_box);
    (java::fr_assign(this->neckdown_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x5f\x6e\x65\x63\x6b\x64\x6f\x77\x6e", 18)))));
    this->neckdown_check_box->addActionListener(new gui::WindowRouteParameter_NeckDownListener(this));
    this->neckdown_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x5f\x6e\x65\x63\x6b\x64\x6f\x77\x6e\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 26)));
    lay->addWidget(this->neckdown_check_box);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    (java::fr_assign(this->restrict_pin_exit_directions_check_box, new java::swing::JCheckBox(resources.getString(QString::fromUtf8("\x72\x65\x73\x74\x72\x69\x63\x74\x5f\x70\x69\x6e\x5f\x65\x78\x69\x74\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x73", 28)))));
    this->restrict_pin_exit_directions_check_box->addActionListener(new gui::WindowRouteParameter_RestrictPinExitDirectionsListener(this));
    this->restrict_pin_exit_directions_check_box->setToolTipText(resources.getString(QString::fromUtf8("\x72\x65\x73\x74\x72\x69\x63\x74\x5f\x70\x69\x6e\x5f\x65\x78\x69\x74\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x73\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 36)));
    lay->addWidget(this->restrict_pin_exit_directions_check_box);
    java::swing::JLabel* pin_exit_edge_to_turn_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x70\x61\x64\x5f\x74\x6f\x5f\x74\x75\x72\x6e\x5f\x67\x61\x70", 19))));
    pin_exit_edge_to_turn_label->setToolTipText(QString::fromUtf8("\x70\x69\x6e\x5f\x70\x61\x64\x5f\x74\x6f\x5f\x74\x75\x72\x6e\x5f\x67\x61\x70\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 27));
    lay->addWidget(pin_exit_edge_to_turn_label);
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_board_frame->get_locale()));
    number_format->setMaximumFractionDigits(7);
    (java::fr_assign(this->edge_to_turn_dist_field, new java::swing::JFormattedTextField(number_format)));
    this->edge_to_turn_dist_field->setColumns(5);
    lay->addWidget(this->edge_to_turn_dist_field);
    edge_to_turn_dist_field->addKeyListener(new gui::WindowRouteParameter_EdgeToTurnDistFieldKeyListener(this));
    edge_to_turn_dist_field->addFocusListener(new gui::WindowRouteParameter_EdgeToTurnDistFieldFocusListener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 42))));
    lay->addWidget(separator);
    java::swing::JLabel* pull_tight_region_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e", 17))));
    pull_tight_region_label->setToolTipText(resources.getString(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x5f\x72\x65\x67\x69\x6f\x6e\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 25)));
    lay->addWidget(pull_tight_region_label);
    (java::fr_assign(this->region_width_field, new java::swing::JFormattedTextField(number_format)));
    this->region_width_field->setColumns(3);
    lay->addWidget(this->region_width_field);
    region_width_field->addKeyListener(new gui::WindowRouteParameter_RegionWidthFieldKeyListener(this));
    region_width_field->addFocusListener(new gui::WindowRouteParameter_RegionWidthFieldFocusListener(this));
    this->region_slider = new QSlider(Qt::Horizontal);
    region_slider->setMaximum(this->c_max_slider_value);
    QObject::connect(region_slider, &QSlider::valueChanged, this, [this](int) {
        WindowRouteParameter_SliderChangeListener lis(this);
        javax::swing::event::ChangeEvent ev;
        lis.stateChanged(&ev);
    });
    lay->addWidget(this->region_slider);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 42))));
    lay->addWidget(separator);
    java::swing::JButton* detail_button = java::narrow<java::swing::JButton*>(new java::swing::JButton(resources.getString(QString::fromUtf8("\x64\x65\x74\x61\x69\x6c\x5f\x70\x61\x72\x61\x6d\x65\x74\x65\x72", 16))));
    (java::fr_assign(this->detail_listener, new gui::WindowRouteParameter_DetailListener(this)));
    detail_button->addActionListener(this->detail_listener);
    if ((!java::fr_eq(this->board_handling->get_routing_board()->get_test_level(), board::TestLevel::RELEASE_VERSION))) {
        lay->addWidget(detail_button);
    }
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x52\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 20));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

WindowRouteParameter::WindowRouteParameter() {
    this->key_input_completed = true;
}

void WindowRouteParameter::dispose() {
    detail_window->dispose();
    manual_rule_window->dispose();
    gui::BoardSavableSubWindow::dispose();
}

bool WindowRouteParameter::read(java::io::ObjectInputStream* p_object_stream) {
    bool read_ok = java::fr_num(gui::BoardSavableSubWindow::read(p_object_stream));
    if (!read_ok) {
        return java::fr_num(false);
    }
    (java::fr_assign(read_ok, manual_rule_window->read(java::narrow<java::io::ObjectInputStream*>(p_object_stream))));
    if (!read_ok) {
        return java::fr_num(false);
    }
    (java::fr_assign(read_ok, detail_window->read(java::narrow<java::io::ObjectInputStream*>(p_object_stream))));
    if (!read_ok) {
        return java::fr_num(false);
    }
    (java::fr_assign(this->manual_trace_width_listener->first_time, false));
    (java::fr_assign(this->detail_listener->first_time, false));
    this->refresh();
    return java::fr_num(true);
}

void WindowRouteParameter::save(java::io::ObjectOutputStream* p_object_stream) {
    gui::BoardSavableSubWindow::save(p_object_stream);
    manual_rule_window->save(java::narrow<java::io::ObjectOutputStream*>(p_object_stream));
    detail_window->save(java::narrow<java::io::ObjectOutputStream*>(p_object_stream));
}

void WindowRouteParameter::refresh() {
    board::AngleRestriction* snap_angle = java::narrow<board::AngleRestriction*>(this->board_handling->get_routing_board()->rules->get_trace_angle_restriction());
    if (java::fr_eq(snap_angle, board::AngleRestriction::NINETY_DEGREE)) {
        snap_angle_90_button->setSelected(true);
    } else     if (java::fr_eq(snap_angle, board::AngleRestriction::FORTYFIVE_DEGREE)) {
        snap_angle_45_button->setSelected(true);
    } else {
        snap_angle_none_button->setSelected(true);
    }
    if (this->board_handling->settings->get_is_stitch_route()) {
        stitch_button->setSelected(true);
    } else {
        dynamic_button->setSelected(true);
    }
    if (this->board_handling->settings->get_manual_rule_selection()) {
        manual_button->setSelected(true);
        if ((!java::fr_eq(this->manual_rule_window, nullptr))) {
            this->manual_rule_window->setVisible(true);
        }
    } else {
        automatic_button->setSelected(true);
    }
    this->shove_check_box->setSelected(this->board_handling->settings->get_push_enabled());
    this->drag_component_check_box->setSelected(this->board_handling->settings->get_drag_components_enabled());
    this->via_snap_to_smd_center_check_box->setSelected(this->board_handling->settings->get_via_snap_to_smd_center());
    this->ignore_conduction_check_box->setSelected(this->board_handling->get_routing_board()->rules->get_ignore_conduction());
    this->hilight_routing_obstacle_check_box->setSelected(this->board_handling->settings->get_hilight_routing_obstacle());
    this->neckdown_check_box->setSelected(this->board_handling->settings->get_automatic_neckdown());
    double edge_to_turn_dist = java::fr_num(this->board_handling->get_routing_board()->rules->get_pin_edge_to_turn_dist());
    (java::fr_assign(edge_to_turn_dist, this->board_handling->coordinate_transform->board_to_user(edge_to_turn_dist)));
    this->edge_to_turn_dist_field->setValue(edge_to_turn_dist);
    this->restrict_pin_exit_directions_check_box->setSelected((java::fr_cmp(edge_to_turn_dist, 0) > 0));
    int32_t region_slider_value = java::fr_num((this->board_handling->settings->get_trace_pull_tight_region_width() / this->c_region_scale_factor));
    (java::fr_assign(region_slider_value, java::lang::Math::min(region_slider_value, this->c_max_slider_value)));
    region_slider->setValue(region_slider_value);
    region_width_field->setValue(region_slider_value);
    if ((!java::fr_eq(this->manual_rule_window, nullptr))) {
        this->manual_rule_window->refresh();
    }
    if ((!java::fr_eq(this->detail_window, nullptr))) {
        this->detail_window->refresh();
    }
}

void WindowRouteParameter::parent_iconified() {
    manual_rule_window->parent_iconified();
    detail_window->parent_iconified();
    gui::BoardSavableSubWindow::parent_iconified();
}

void WindowRouteParameter::parent_deiconified() {
    manual_rule_window->parent_deiconified();
    detail_window->parent_deiconified();
    gui::BoardSavableSubWindow::parent_deiconified();
}

void WindowRouteParameter::set_pull_tight_region_width(int32_t p_slider_value) {
    int32_t slider_value = java::fr_num(java::lang::Math::max(p_slider_value, 0));
    (java::fr_assign(slider_value, java::lang::Math::min(p_slider_value, this->c_max_slider_value)));
    int32_t new_tidy_width;
    if ((java::fr_cmp(slider_value, (0.9 * this->c_max_slider_value)) >= 0)) {
        (java::fr_assign(p_slider_value, this->c_max_slider_value));
        (java::fr_assign(new_tidy_width, java::lang::Integer::MAX_VALUE));
    } else {
        (java::fr_assign(new_tidy_width, (slider_value * this->c_region_scale_factor)));
    }
    region_slider->setValue(slider_value);
    region_width_field->setValue(slider_value);
    this->board_handling->settings->set_current_pull_tight_region_width(java::fr_num(new_tidy_width));
}

WindowRouteParameter_SnapAngle90Listener::WindowRouteParameter_SnapAngle90Listener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_SnapAngle90Listener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_handling != nullptr && this$0->board_handling->gui_blocked_by_routing())
        return;
    if (java::fr_eq(this$0->board_handling->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
        return;
    }
    java::util::Collection<board::Trace*>* trace_list = java::narrow<java::util::Collection<board::Trace*>*>(this$0->board_handling->get_routing_board()->get_traces());
    bool free_angle_traces_found = java::fr_num(false);
    for (auto* fr_fe_curr_trace : java::iterate(trace_list)) {
        board::Trace* curr_trace = java::narrow<board::Trace*>(fr_fe_curr_trace);
{
        if ((java::narrow<board::PolylineTrace*>(curr_trace) != nullptr)) {
            if (!java::narrow<board::PolylineTrace*>(curr_trace)->polyline()->is_orthogonal()) {
                (java::fr_assign(free_angle_traces_found, true));
                break;
            }
        }
    }
    }
    if (free_angle_traces_found) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x52\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 34), this$0->current_locale);
        QString curr_message = resources.getString(QString::fromUtf8("\x63\x68\x61\x6e\x67\x65\x5f\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65\x5f\x39\x30", 20));
        if (!gui::WindowMessage::confirm(curr_message)) {
            this$0->refresh();
            return;
        }
    }
    this$0->board_handling->set_current_snap_angle(java::narrow<board::AngleRestriction*>(board::AngleRestriction::NINETY_DEGREE));
}

WindowRouteParameter_SnapAngle45Listener::WindowRouteParameter_SnapAngle45Listener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_SnapAngle45Listener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_handling != nullptr && this$0->board_handling->gui_blocked_by_routing())
        return;
    if (java::fr_eq(this$0->board_handling->get_routing_board()->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
        return;
    }
    java::util::Collection<board::Trace*>* trace_list = java::narrow<java::util::Collection<board::Trace*>*>(this$0->board_handling->get_routing_board()->get_traces());
    bool free_angle_traces_found = java::fr_num(false);
    for (auto* fr_fe_curr_trace : java::iterate(trace_list)) {
        board::Trace* curr_trace = java::narrow<board::Trace*>(fr_fe_curr_trace);
{
        if ((java::narrow<board::PolylineTrace*>(curr_trace) != nullptr)) {
            if (!java::narrow<board::PolylineTrace*>(curr_trace)->polyline()->is_multiple_of_45_degree()) {
                (java::fr_assign(free_angle_traces_found, true));
                break;
            }
        }
    }
    }
    if (free_angle_traces_found) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x52\x6f\x75\x74\x65\x50\x61\x72\x61\x6d\x65\x74\x65\x72", 34), this$0->current_locale);
        QString curr_message = resources.getString(QString::fromUtf8("\x63\x68\x61\x6e\x67\x65\x5f\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65\x5f\x34\x35", 20));
        if (!gui::WindowMessage::confirm(curr_message)) {
            this$0->refresh();
            return;
        }
    }
    this$0->board_handling->set_current_snap_angle(java::narrow<board::AngleRestriction*>(board::AngleRestriction::FORTYFIVE_DEGREE));
}

WindowRouteParameter_SnapAngleNoneListener::WindowRouteParameter_SnapAngleNoneListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_SnapAngleNoneListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->set_current_snap_angle(java::narrow<board::AngleRestriction*>(board::AngleRestriction::NONE));
}

WindowRouteParameter_DynamicRouteListener::WindowRouteParameter_DynamicRouteListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_DynamicRouteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_stitch_route(java::fr_num(false));
}

WindowRouteParameter_StitchRouteListener::WindowRouteParameter_StitchRouteListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_StitchRouteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_stitch_route(java::fr_num(true));
}

WindowRouteParameter_DetailListener::WindowRouteParameter_DetailListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
    this->first_time = true;
}

void WindowRouteParameter_DetailListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this->first_time) {
        java::awt::Point location = this$0->getLocation();
        this$0->detail_window->setLocation((static_cast<int32_t>(location.getX()) + 200), (static_cast<int32_t>(location.getY()) + 300));
        (java::fr_assign(this->first_time, false));
    }
    this$0->detail_window->setVisible(true);
}

WindowRouteParameter_AutomaticTraceWidthListener::WindowRouteParameter_AutomaticTraceWidthListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_AutomaticTraceWidthListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->manual_rule_window->setVisible(false);
    this$0->board_handling->settings->set_manual_tracewidth_selection(java::fr_num(false));
}

WindowRouteParameter_ManualTraceWidthListener::WindowRouteParameter_ManualTraceWidthListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
    this->first_time = true;
}

void WindowRouteParameter_ManualTraceWidthListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this->first_time) {
        java::awt::Point location = this$0->getLocation();
        this$0->manual_rule_window->setLocation((static_cast<int32_t>(location.getX()) + 200), (static_cast<int32_t>(location.getY()) + 200));
        (java::fr_assign(this->first_time, false));
    }
    this$0->manual_rule_window->setVisible(true);
    this$0->board_handling->settings->set_manual_tracewidth_selection(java::fr_num(true));
}

WindowRouteParameter_ShoveListener::WindowRouteParameter_ShoveListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_ShoveListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_push_enabled(java::fr_num(this$0->shove_check_box->isSelected()));
    this$0->refresh();
}

WindowRouteParameter_ViaSnapToSMDCenterListener::WindowRouteParameter_ViaSnapToSMDCenterListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_ViaSnapToSMDCenterListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_via_snap_to_smd_center(java::fr_num(this$0->via_snap_to_smd_center_check_box->isSelected()));
}

WindowRouteParameter_IgnoreConductionListener::WindowRouteParameter_IgnoreConductionListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_IgnoreConductionListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->set_ignore_conduction(java::fr_num(this$0->ignore_conduction_check_box->isSelected()));
}

WindowRouteParameter_HilightObstacleListener::WindowRouteParameter_HilightObstacleListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_HilightObstacleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_hilight_routing_obstacle(java::fr_num(this$0->hilight_routing_obstacle_check_box->isSelected()));
}

WindowRouteParameter_DragComponentListener::WindowRouteParameter_DragComponentListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_DragComponentListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_drag_components_enabled(java::fr_num(this$0->drag_component_check_box->isSelected()));
    this$0->refresh();
}

WindowRouteParameter_NeckDownListener::WindowRouteParameter_NeckDownListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_NeckDownListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_handling->settings->set_automatic_neckdown(java::fr_num(this$0->neckdown_check_box->isSelected()));
}

WindowRouteParameter_RestrictPinExitDirectionsListener::WindowRouteParameter_RestrictPinExitDirectionsListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_RestrictPinExitDirectionsListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->restrict_pin_exit_directions_check_box->isSelected()) {
        rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_handling->get_routing_board()->rules);
        double edge_to_turn_dist = java::fr_num(this$0->board_handling->coordinate_transform->board_to_user(board_rules->get_min_trace_half_width()));
        this$0->board_handling->set_pin_edge_to_turn_dist(java::fr_num(edge_to_turn_dist));
    } else {
        this$0->board_handling->set_pin_edge_to_turn_dist(java::fr_num(0));
    }
    this$0->refresh();
}

WindowRouteParameter_EdgeToTurnDistFieldKeyListener::WindowRouteParameter_EdgeToTurnDistFieldKeyListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_EdgeToTurnDistFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        (java::fr_assign(this$0->key_input_completed, true));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->edge_to_turn_dist_field->getValue());
        if (!(java::narrow<Number*>(input) != nullptr)) {
            return;
        }
        float input_value = java::fr_num(java::narrow<Number*>(input)->floatValue());
        this$0->board_handling->set_pin_edge_to_turn_dist(java::fr_num(input_value));
        this$0->restrict_pin_exit_directions_check_box->setSelected((java::fr_cmp(input_value, 0) > 0));
        this$0->refresh();
    } else {
        (java::fr_assign(this$0->key_input_completed, false));
    }
}

WindowRouteParameter_EdgeToTurnDistFieldFocusListener::WindowRouteParameter_EdgeToTurnDistFieldFocusListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_EdgeToTurnDistFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->key_input_completed) {
        double edge_to_turn_dist = java::fr_num(this$0->board_handling->get_routing_board()->rules->get_pin_edge_to_turn_dist());
        (java::fr_assign(edge_to_turn_dist, this$0->board_handling->coordinate_transform->board_to_user(edge_to_turn_dist)));
        this$0->edge_to_turn_dist_field->setValue(edge_to_turn_dist);
        (java::fr_assign(this$0->key_input_completed, true));
    }
}

void WindowRouteParameter_EdgeToTurnDistFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowRouteParameter_RegionWidthFieldKeyListener::WindowRouteParameter_RegionWidthFieldKeyListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_RegionWidthFieldKeyListener::keyTyped(java::awt::event::KeyEvent p_evt) {
    if (java::fr_eq(p_evt.getKeyChar(), '\n')) {
        (java::fr_assign(this$0->key_input_completed, true));
        java::lang::Object* input = java::narrow<java::lang::Object*>(this$0->region_width_field->getValue());
        if (!(java::narrow<Number*>(input) != nullptr)) {
            return;
        }
        int32_t input_value = java::fr_num(java::narrow<Number*>(input)->intValue());
        this$0->set_pull_tight_region_width(input_value);
    } else {
        (java::fr_assign(this$0->key_input_completed, false));
    }
}

WindowRouteParameter_RegionWidthFieldFocusListener::WindowRouteParameter_RegionWidthFieldFocusListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_RegionWidthFieldFocusListener::focusLost(java::awt::event::FocusEvent p_evt) {
    if (!this$0->key_input_completed) {
        this$0->region_width_field->setValue(this$0->region_slider->value());
        (java::fr_assign(this$0->key_input_completed, true));
    }
}

void WindowRouteParameter_RegionWidthFieldFocusListener::focusGained(java::awt::event::FocusEvent p_evt) {

}

WindowRouteParameter_SliderChangeListener::WindowRouteParameter_SliderChangeListener(gui::WindowRouteParameter* p_this$0) : this$0(p_this$0) {
}

void WindowRouteParameter_SliderChangeListener::stateChanged(javax::swing::event::ChangeEvent* evt) {
    this$0->set_pull_tight_region_width(this$0->region_slider->value());
}
}
