#include "gui/WindowDisplayMisc.h"
#include "gui/fr_package.h"
#include "boardgraphics/CoordinateTransform.h"
#include "geometry/planar/FloatPoint.h"

namespace gui {
WindowDisplayMisc::WindowDisplayMisc(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->panel, p_board_frame->board_panel));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x69\x73\x70\x6c\x61\x79\x4d\x69\x73\x63", 25), p_board_frame->get_locale());
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(4);

    java::swing::JLabel* cursor_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel((QString::fromUtf8("\x20\x20\x20", 3) + resources.getString(QString::fromUtf8("\x63\x72\x6f\x73\x73\x5f\x68\x61\x69\x72\x5f\x63\x75\x72\x73\x6f\x72", 17)))));
    lay->addWidget(cursor_label);

    (java::fr_assign(this->small_cursor_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x73\x6d\x61\x6c\x6c", 5)))));
    small_cursor_checkbox->setToolTipText(resources.getString(QString::fromUtf8("\x63\x75\x72\x73\x6f\x72\x5f\x63\x68\x65\x63\x6b\x62\x6f\x78\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 23)));
    small_cursor_checkbox->addActionListener(new gui::WindowDisplayMisc_SmallCursorListener(this));
    lay->addWidget(this->small_cursor_checkbox);
    (java::fr_assign(this->big_cursor_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x62\x69\x67", 3)))));
    big_cursor_checkbox->addActionListener(new gui::WindowDisplayMisc_BigCursorListener(this));
    big_cursor_checkbox->setToolTipText(resources.getString(QString::fromUtf8("\x63\x75\x72\x73\x6f\x72\x5f\x63\x68\x65\x63\x6b\x62\x6f\x78\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 23)));
    lay->addWidget(this->big_cursor_checkbox);
    java::swing::ButtonGroup* cursor_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    cursor_button_group->add(this->small_cursor_checkbox);
    cursor_button_group->add(this->big_cursor_checkbox);
    java::swing::JLabel* separator = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44)));
    lay->addWidget(separator);
    java::swing::JLabel* rotation_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel((QString::fromUtf8("\x20\x20\x20", 3) + resources.getString(QString::fromUtf8("\x72\x6f\x74\x61\x74\x69\x6f\x6e", 8)))));
    lay->addWidget(rotation_label);

    (java::fr_assign(this->rotation_none_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6e\x6f\x6e\x65", 4)))));
    lay->addWidget(this->rotation_none_checkbox);
    (java::fr_assign(this->rotation_90_degree_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x39\x30\x5f\x64\x65\x67\x72\x65\x65", 9)))));
    lay->addWidget(this->rotation_90_degree_checkbox);
    (java::fr_assign(this->rotation_180_degree_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x31\x38\x30\x5f\x64\x65\x67\x72\x65\x65", 10)))));
    lay->addWidget(this->rotation_180_degree_checkbox);
    (java::fr_assign(this->rotation_270_degree_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x2d\x39\x30\x5f\x64\x65\x67\x72\x65\x65", 10)))));
    lay->addWidget(this->rotation_270_degree_checkbox);
    java::swing::ButtonGroup* rotation_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    rotation_button_group->add(this->rotation_none_checkbox);
    rotation_button_group->add(this->rotation_90_degree_checkbox);
    rotation_button_group->add(this->rotation_180_degree_checkbox);
    rotation_button_group->add(this->rotation_270_degree_checkbox);
    rotation_none_checkbox->addActionListener(new gui::WindowDisplayMisc_RotationNoneListener(this));
    rotation_90_degree_checkbox->addActionListener(new gui::WindowDisplayMisc_Rotation90Listener(this));
    rotation_180_degree_checkbox->addActionListener(new gui::WindowDisplayMisc_Rotation180Listener(this));
    rotation_270_degree_checkbox->addActionListener(new gui::WindowDisplayMisc_Rotation270Listener(this));
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    java::swing::JLabel* mirroring_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel((QString::fromUtf8("\x20\x20\x20", 3) + resources.getString(QString::fromUtf8("\x62\x6f\x61\x72\x64\x5f\x6d\x69\x72\x72\x6f\x72\x69\x6e\x67", 15)))));
    lay->addWidget(mirroring_label);

    (java::fr_assign(this->mirror_none_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6e\x6f\x6e\x65", 4)))));
    mirror_none_checkbox->addActionListener(new gui::WindowDisplayMisc_MirrorNoneListener(this));
    lay->addWidget(this->mirror_none_checkbox);
    (java::fr_assign(this->vertical_mirror_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x6c\x65\x66\x74\x5f\x72\x69\x67\x68\x74", 10)))));
    vertical_mirror_checkbox->addActionListener(new gui::WindowDisplayMisc_VerticalMirrorListener(this));
    lay->addWidget(this->vertical_mirror_checkbox);
    (java::fr_assign(this->horizontal_mirror_checkbox, new java::swing::JRadioButton(resources.getString(QString::fromUtf8("\x74\x6f\x70\x5f\x62\x6f\x74\x74\x6f\x6d", 10)))));
    horizontal_mirror_checkbox->addActionListener(new gui::WindowDisplayMisc_HorizontalMirrorListener(this));
    lay->addWidget(this->horizontal_mirror_checkbox);
    java::swing::ButtonGroup* mirroring_button_group = java::narrow<java::swing::ButtonGroup*>(new java::swing::ButtonGroup());
    mirroring_button_group->add(this->mirror_none_checkbox);
    mirroring_button_group->add(this->vertical_mirror_checkbox);
    mirroring_button_group->add(this->horizontal_mirror_checkbox);
    (java::fr_assign(separator, new java::swing::JLabel(QString::fromUtf8("\x20\x20\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x2d\x20\x20", 44))));
    lay->addWidget(separator);
    java::swing::JLabel* auto_layer_dim_label = java::narrow<java::swing::JLabel*>(new java::swing::JLabel(resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x64\x69\x6d\x6d\x69\x6e\x67", 13))));
    auto_layer_dim_label->setToolTipText(resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x64\x69\x6d\x6d\x69\x6e\x67\x5f\x74\x6f\x6f\x6c\x74\x69\x70", 21)));
    lay->addWidget(auto_layer_dim_label);
    this->auto_layer_dim_slider = new QSlider(Qt::Horizontal);
    auto_layer_dim_slider->setRange(0, this->MAX_SLIDER_VALUE);
    lay->addWidget(this->auto_layer_dim_slider);
    QObject::connect(this->auto_layer_dim_slider, &QSlider::valueChanged, this, [this](int) {
        WindowDisplayMisc_SliderChangeListener lis(this);
        javax::swing::event::ChangeEvent ev;
        lis.stateChanged(&ev);
    });
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x44\x69\x73\x70\x6c\x61\x79\x5f\x4d\x69\x73\x63\x65\x6c\x6c\x61\x6e\x69\x6f\x75\x73", 27));
    this->refresh();
    this->pack();
    this->setResizable(false);
}

void WindowDisplayMisc::refresh() {
    small_cursor_checkbox->setSelected(!panel->is_custom_cross_hair_cursor());
    big_cursor_checkbox->setSelected(panel->is_custom_cross_hair_cursor());
    int32_t ninety_degree_rotation = java::fr_num(this->panel->board_handling->graphics_context->coordinate_transform->get_90_degree_rotation());
    if (java::fr_eq(ninety_degree_rotation, 0)) {
        rotation_none_checkbox->setSelected(true);
    } else     if (java::fr_eq(ninety_degree_rotation, 1)) {
        rotation_90_degree_checkbox->setSelected(true);
    } else     if (java::fr_eq(ninety_degree_rotation, 2)) {
        rotation_180_degree_checkbox->setSelected(true);
    } else     if (java::fr_eq(ninety_degree_rotation, 3)) {
        rotation_270_degree_checkbox->setSelected(true);
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x44\x69\x73\x70\x6c\x61\x79\x4d\x69\x73\x63\x57\x69\x6e\x64\x6f\x77\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x69\x6e\x65\x74\x79\x5f\x64\x65\x67\x72\x65\x65\x5f\x72\x6f\x74\x61\x74\x69\x6f\x6e", 52));
        rotation_none_checkbox->setSelected(true);
    }
    bool is_mirror_left_right = java::fr_num(this->panel->board_handling->graphics_context->coordinate_transform->is_mirror_left_right());
    bool is_mirror_top_button = java::fr_num(this->panel->board_handling->graphics_context->coordinate_transform->is_mirror_top_bottom());
    mirror_none_checkbox->setSelected(!(is_mirror_left_right || is_mirror_top_button));
    vertical_mirror_checkbox->setSelected(this->panel->board_handling->graphics_context->coordinate_transform->is_mirror_left_right());
    horizontal_mirror_checkbox->setSelected(this->panel->board_handling->graphics_context->coordinate_transform->is_mirror_top_bottom());
    int32_t curr_slider_value = java::fr_num(static_cast<int32_t>(java::lang::Math::round((this->MAX_SLIDER_VALUE * (1 - this->panel->board_handling->graphics_context->get_auto_layer_dim_factor())))));
    auto_layer_dim_slider->setValue(curr_slider_value);
}

WindowDisplayMisc_SmallCursorListener::WindowDisplayMisc_SmallCursorListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_SmallCursorListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->panel->set_custom_crosshair_cursor(java::fr_num(false));
}

WindowDisplayMisc_BigCursorListener::WindowDisplayMisc_BigCursorListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_BigCursorListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->panel->set_custom_crosshair_cursor(java::fr_num(true));
}

WindowDisplayMisc_RotationNoneListener::WindowDisplayMisc_RotationNoneListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_RotationNoneListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    coordinate_transform->set_rotation(java::fr_num(0));
    this$0->panel->repaint();
}

WindowDisplayMisc_Rotation90Listener::WindowDisplayMisc_Rotation90Listener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_Rotation90Listener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    coordinate_transform->set_rotation(java::fr_num((0.5 * java::lang::Math::PI)));
    this$0->panel->repaint();
}

WindowDisplayMisc_Rotation180Listener::WindowDisplayMisc_Rotation180Listener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_Rotation180Listener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    coordinate_transform->set_rotation(java::fr_num(java::lang::Math::PI));
    this$0->panel->repaint();
}

WindowDisplayMisc_Rotation270Listener::WindowDisplayMisc_Rotation270Listener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_Rotation270Listener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    coordinate_transform->set_rotation(java::fr_num((1.5 * java::lang::Math::PI)));
    this$0->panel->repaint();
}

WindowDisplayMisc_MirrorNoneListener::WindowDisplayMisc_MirrorNoneListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_MirrorNoneListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    if (!(coordinate_transform->is_mirror_left_right() || coordinate_transform->is_mirror_top_bottom())) {
        return;
    }
    geometry::planar::FloatPoint* old_viewport_center = java::narrow<geometry::planar::FloatPoint*>(coordinate_transform->screen_to_board(this$0->panel->get_viewport_center()));
    coordinate_transform->set_mirror_left_right(java::fr_num(false));
    coordinate_transform->set_mirror_top_bottom(java::fr_num(false));
    this$0->panel->set_viewport_center(java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(old_viewport_center)));
    this$0->panel->repaint();
}

WindowDisplayMisc_VerticalMirrorListener::WindowDisplayMisc_VerticalMirrorListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_VerticalMirrorListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    if (coordinate_transform->is_mirror_left_right()) {
        return;
    }
    geometry::planar::FloatPoint* old_viewport_center = java::narrow<geometry::planar::FloatPoint*>(coordinate_transform->screen_to_board(this$0->panel->get_viewport_center()));
    coordinate_transform->set_mirror_left_right(java::fr_num(true));
    coordinate_transform->set_mirror_top_bottom(java::fr_num(false));
    this$0->panel->set_viewport_center(java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(old_viewport_center)));
    this$0->panel->repaint();
}

WindowDisplayMisc_HorizontalMirrorListener::WindowDisplayMisc_HorizontalMirrorListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_HorizontalMirrorListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->panel == nullptr || this$0->panel->board_handling == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(this$0->panel->board_handling->view_mutex);
    boardgraphics::CoordinateTransform* coordinate_transform = java::narrow<boardgraphics::CoordinateTransform*>(this$0->panel->board_handling->graphics_context->coordinate_transform);
    if (coordinate_transform->is_mirror_top_bottom()) {
        return;
    }
    geometry::planar::FloatPoint* old_viewport_center = java::narrow<geometry::planar::FloatPoint*>(coordinate_transform->screen_to_board(this$0->panel->get_viewport_center()));
    coordinate_transform->set_mirror_top_bottom(java::fr_num(true));
    coordinate_transform->set_mirror_left_right(java::fr_num(false));
    this$0->panel->set_viewport_center(java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(old_viewport_center)));
    this$0->panel->repaint();
}

WindowDisplayMisc_SliderChangeListener::WindowDisplayMisc_SliderChangeListener(gui::WindowDisplayMisc* p_this$0) : this$0(p_this$0) {
}

void WindowDisplayMisc_SliderChangeListener::stateChanged(javax::swing::event::ChangeEvent* evt) {
    double new_value = java::fr_num((1 - (static_cast<double>(this$0->auto_layer_dim_slider->value()) / static_cast<double>(this$0->MAX_SLIDER_VALUE))));
    this$0->panel->board_handling->graphics_context->set_auto_layer_dim_factor(java::fr_num(new_value));
    this$0->panel->repaint();
}
}
