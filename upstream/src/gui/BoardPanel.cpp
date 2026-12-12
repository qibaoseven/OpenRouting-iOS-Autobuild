#include <QtCore/QDateTime>
#include "gui/BoardPanel.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"
#include "interactive/ScreenMessages.h"
#include "boardgraphics/OtherColorTableModel.h"
#include "geometry/planar/FloatPoint.h"
#include "interactive/LogfileScope.h"
#include "interactive/Logfile.h"
#include <QtGui/QPaintEvent>
#include <QtGui/QResizeEvent>
#include <QtGui/QWheelEvent>
#include <QtWidgets/QScrollBar>

namespace gui {

BoardPanel::BoardPanel(interactive::ScreenMessages* p_screen_messages, gui::BoardFrame* p_board_frame, java::util::Locale p_locale, bool whiteBackground)
{
    screen_messages = p_screen_messages;
    try {
        robot = new java::awt::Robot();
    } catch (java::awt::AWTException*) {
        java::lang::System::out.println(QStringLiteral("unable to create robot"));
    }
    board_frame = p_board_frame;
    scroll_pane = board_frame->scroll_pane;
    default_init(p_locale, whiteBackground);
}

BoardPanel::BoardPanel() = default;

void BoardPanel::note_view_size()
{
    if (!java::awt::fr_gui_thread()) {
        java::awt::fr_gui_sync(this, [this]() { note_view_size(); });
        return;
    }
    shown_w.store(width(), std::memory_order_release);
    shown_h.store(height(), std::memory_order_release);
    shown_bg.store(palette().color(QPalette::Window).rgba(), std::memory_order_release);
}

void BoardPanel::setBackground(const QColor& c)
{
    QPalette pal = palette();
    pal.setColor(QPalette::Window, c);
    pal.setColor(QPalette::Base, c);
    setPalette(pal);
    setAutoFillBackground(true);
    shown_bg.store(c.rgba(), std::memory_order_release);
}

void BoardPanel::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    note_view_size();
}

void BoardPanel::setPreferredSize(const QSize& s)
{
    preferred_ = s;
    updateGeometry();
}

void BoardPanel::setSize(const QSize& s)
{
    preferred_ = s;
    resize(s);
    updateGeometry();
}

java::awt::Dimension BoardPanel::getSize() const
{
    return java::awt::Dimension(width(), height());
}

java::awt::Dimension BoardPanel::getPreferredSize() const
{
    return java::awt::Dimension(preferred_);
}

void BoardPanel::paintImmediately(java::awt::Rectangle* r)
{
    java::awt::fr_gui_sync(this, [this, r]() {
        QRect rr = r ? QRect(r->x(), r->y(), r->width(), r->height()) : rect();
        if (rr.width() < 1 || rr.height() < 1 || rr.width() > 10000000 || rr.height() > 10000000)
            rr = rect();
        else
            rr = rr.intersected(rect());
        if (rr.width() < 1 || rr.height() < 1)
            rr = rect();
        QWidget::repaint(rr);
    });
}

void BoardPanel::repaint()
{
    java::awt::fr_gui_async(this, [this]() { QWidget::update(); });
}

void BoardPanel::repaint(java::awt::Rectangle* r)
{
    if (!r) {
        repaint();
        return;
    }
    const int x = r->x(), y = r->y(), w = r->width(), h = r->height();
    java::awt::fr_gui_async(this, [this, x, y, w, h]() { QWidget::update(x, y, w, h); });
}

QSize BoardPanel::sizeHint() const
{
    return preferred_;
}

void BoardPanel::default_init(java::util::Locale p_locale, bool whiteBackground)
{
    setBackground(QColor(0, 0, 0));
    if (whiteBackground) {
        setBackground(QColor(255, 255, 255));
        boardgraphics::OtherColorTableModel::whiteBackground = true;
    }
    setMinimumSize(QSize(90, 60));
    preferred_ = QSize(1200, 900);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    board_handling = new interactive::BoardHandling(this, p_locale);
    setCursor(*java::awt::Cursor::getPredefinedCursor(java::awt::Cursor::CROSSHAIR_CURSOR));
}

void BoardPanel::create_popup_menus()
{
    popup_menu_main = new PopupMenuMain(board_frame);
    popup_menu_dynamic_route = new PopupMenuDynamicRoute(board_frame);
    popup_menu_stitch_route = new PopupMenuStitchRoute(board_frame);
    popup_menu_corneritem_construction = new PupupMenuCornerItemConstruction(board_frame);
    popup_menu_select = new PopupMenuSelectedItems(board_frame);
    popup_menu_insert_cancel = new PopupMenuInsertCancel(board_frame);
    popup_menu_copy = new PopupMenuCopy(board_frame);
    popup_menu_move = new PopupMenuMove(board_frame);
}

void BoardPanel::zoom_with_mouse_wheel(java::awt::geom::Point2D* p_point, int32_t p_wheel_rotation)
{
    if (middle_drag_position != nullptr || p_wheel_rotation == 0)
        return;
    double zoom_factor = 1 - (0.1 * p_wheel_rotation);
    zoom_factor = java::lang::Math::max(zoom_factor, 0.5);
    zoom(zoom_factor, p_point);
}

java::awt::event::MouseEvent BoardPanel::make_mouse_ev(QMouseEvent* e, int id)
{
    java::awt::event::MouseEvent ev;
    ev.pt = e->pos();
    ev.id = id;
    Qt::MouseButton b = e->button();
    if (b == Qt::NoButton) {
        if (e->buttons() & Qt::RightButton)
            b = Qt::RightButton;
        else if (e->buttons() & Qt::MiddleButton)
            b = Qt::MiddleButton;
        else if (e->buttons() & Qt::LeftButton)
            b = Qt::LeftButton;
    }
    ev.btn = b == Qt::RightButton ? 3 : (b == Qt::MiddleButton ? 2 : (b == Qt::LeftButton ? 1 : 0));
    ev.popup = ev.btn == 3;
    ev.source = this;
    ev.click_count = click_count_;
    int mods = 0;
    if (e->modifiers() & Qt::ShiftModifier)
        mods |= java::awt::event::MouseEvent::SHIFT_MASK;
    if (e->modifiers() & Qt::ControlModifier)
        mods |= java::awt::event::MouseEvent::CTRL_MASK;
    if (e->modifiers() & Qt::AltModifier)
        mods |= java::awt::event::MouseEvent::ALT_MASK;
    if (e->modifiers() & Qt::MetaModifier)
        mods |= java::awt::event::MouseEvent::META_MASK;
    ev.modifiers = mods;
    return ev;
}

bool BoardPanel::event(QEvent* e)
{
    if (e && e->type() == QEvent::MouseButtonDblClick)
        return true;
    return QWidget::event(e);
}

void BoardPanel::mousePressEvent(QMouseEvent* e)
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if ((e->pos() - last_press_pt_).manhattanLength() < 6 && (now - last_press_ms_) < 400)
        ++click_count_;
    else
        click_count_ = 1;
    last_press_ms_ = now;
    last_press_pt_ = e->pos();
    mouse_dragged_since_press_ = false;
    press_open_ = true;
    QWidget::setFocus();
    mouse_pressed_action(make_mouse_ev(e, java::awt::event::MouseEvent::MOUSE_PRESSED));
}

void BoardPanel::mouseDoubleClickEvent(QMouseEvent* e)
{
    Q_UNUSED(e);
}

void BoardPanel::mouseReleaseEvent(QMouseEvent* e)
{
    const bool had_press = press_open_;
    press_open_ = false;
    if (board_handling)
        board_handling->button_released();
    middle_drag_position = nullptr;
    if (!had_press || mouse_dragged_since_press_)
        return;
    if (e->button() == Qt::LeftButton) {
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        if ((e->pos() - last_click_pt_).manhattanLength() < 6 && (now - last_clicked_ms_) < 400)
            return;
        last_clicked_ms_ = now;
        last_click_pt_ = e->pos();
    }
    mouse_clicked_action(make_mouse_ev(e, java::awt::event::MouseEvent::MOUSE_CLICKED));
}

void BoardPanel::mouseMoveEvent(QMouseEvent* e)
{
    if (e->buttons() != Qt::NoButton) {
        if ((e->pos() - last_press_pt_).manhattanLength() >= 6)
            mouse_dragged_since_press_ = true;
        mouse_dragged_action(make_mouse_ev(e, java::awt::event::MouseEvent::MOUSE_DRAGGED));
    } else {
        if ((e->pos() - last_press_pt_).manhattanLength() < 1)
            return;
        mouse_moved_action(make_mouse_ev(e, java::awt::event::MouseEvent::MOUSE_MOVED));
    }
}

void BoardPanel::wheelEvent(QWheelEvent* e)
{
    e->accept();
    if (!board_handling || middle_drag_position != nullptr)
        return;
    if (e->angleDelta().y() == 0)
        return;
    const QPointF pos = e->position();
    auto* screen_pt = new java::awt::geom::Point2D(pos.x(), pos.y());
    if (board_handling->graphics_context && board_handling->graphics_context->coordinate_transform) {
        std::lock_guard<std::recursive_mutex> view(board_handling->view_mutex);
        board_handling->set_current_mouse_position(
            board_handling->graphics_context->coordinate_transform->screen_to_board(screen_pt));
    }
    if (custom_cursor)
        custom_cursor->set_location(screen_pt);
    const int32_t rot = e->angleDelta().y() > 0 ? -1 : 1;
    board_handling->mouse_wheel_moved(rot);
}

void BoardPanel::keyPressEvent(QKeyEvent* e)
{
    if (!board_handling)
        return;
    java::awt::event::KeyEvent ke;
    ke.key = e->key();
    if (e->key() == Qt::Key_Escape)
        ke.ch = QChar(java::awt::event::KeyEvent::VK_ESCAPE);
    else if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter)
        ke.ch = QChar(java::awt::event::KeyEvent::VK_ENTER);
    else if (e->key() == Qt::Key_Delete)
        ke.ch = QChar(java::awt::event::KeyEvent::VK_DELETE);
    else if (e->key() >= Qt::Key_0 && e->key() <= Qt::Key_9 && e->text().isEmpty())
        ke.ch = QChar(QLatin1Char('0' + (e->key() - Qt::Key_0)));
    else if (!e->text().isEmpty())
        ke.ch = e->text().at(0);
    board_handling->key_typed_action(static_cast<int32_t>(ke.getKeyChar().unicode()));
}

void BoardPanel::paintEvent(QPaintEvent*)
{
    QPainter qp(this);
    java::awt::Graphics2D g2;
    g2.p = &qp;
    if (!board_handling)
        return;
    note_view_size();
    if (board_handling->routing_active.load(std::memory_order_acquire)) {
        QImage img;
        {
            std::lock_guard<std::mutex> lock(board_handling->snapshot_mutex);
            img = board_handling->routing_snapshot;
        }
        if (!img.isNull()) {
            // the snapshot is the panel at the last router paint; wheel zoom already resized the panel
            qp.setRenderHint(QPainter::SmoothPixmapTransform, img.size() != size());
            qp.drawImage(QRect(0, 0, width(), height()), img);
        }
        if (custom_cursor)
            custom_cursor->draw(&g2);
        return;
    }
    if (!board_handling->try_begin_paint())
        return;
    board_handling->draw(&g2);
    board_handling->end_paint();
    if (custom_cursor)
        custom_cursor->draw(&g2);
}

void BoardPanel::mouse_pressed_action(java::awt::event::MouseEvent evt)
{
    if (evt.getButton() == 1) {
        board_handling->mouse_pressed(evt.getPoint());
    } else if (evt.getButton() == 2 && middle_drag_position == nullptr) {
        middle_drag_position = new java::awt::Point(evt.getPoint());
    } else if (evt.getButton() == 3 && middle_drag_position == nullptr) {
        middle_drag_position = new java::awt::Point(evt.getPoint());
    }
}

void BoardPanel::mouse_dragged_action(java::awt::event::MouseEvent evt)
{
    if (middle_drag_position != nullptr) {
        scroll_middle_mouse(evt);
    } else {
        board_handling->mouse_dragged(evt.getPoint());
        scroll_near_border(evt);
    }
}

void BoardPanel::mouse_moved_action(java::awt::event::MouseEvent p_evt)
{
    QWidget::setFocus();
    if (board_handling)
        board_handling->mouse_moved(p_evt.getPoint());
    if (custom_cursor) {
        custom_cursor->set_location(p_evt.getPoint());
        repaint();
    }
}

void BoardPanel::mouse_clicked_action(java::awt::event::MouseEvent evt)
{
    if (evt.getButton() == 1) {
        board_handling->left_button_clicked(evt.getPoint());
    } else if (evt.getButton() == 3) {
        right_button_click_location = evt.getPoint();
        // Dynamic route only advances prev_corner on mouse_moved. Bring the
        // tip to the click so Change Layer inserts the via here, not at the pin.
        if (board_handling)
            board_handling->mouse_moved(evt.getPoint());
        java::swing::JPopupMenu* curr_menu = board_handling->get_current_popup_menu();
        if (curr_menu)
            curr_menu->popup(mapToGlobal(QPoint(evt.getX(), evt.getY())));
    }
}

java::awt::Point BoardPanel::get_viewport_position()
{
    if (!scroll_pane)
        return java::awt::Point();
    return java::awt::Point(scroll_pane->horizontalScrollBar()->value(), scroll_pane->verticalScrollBar()->value());
}

void BoardPanel::set_viewport_position(java::awt::Point p_position)
{
    if (!scroll_pane)
        return;
    scroll_pane->horizontalScrollBar()->setValue(p_position.x);
    scroll_pane->verticalScrollBar()->setValue(p_position.y);
}

void BoardPanel::zoom_in(java::awt::geom::Point2D* p_position)
{
    zoom(c_zoom_factor, p_position);
}

void BoardPanel::zoom_out(java::awt::geom::Point2D* p_position)
{
    zoom(1 / c_zoom_factor, p_position);
}

void BoardPanel::zoom_frame(java::awt::geom::Point2D* p_position1, java::awt::geom::Point2D* p_position2)
{
    double width_of_zoom_frame = java::lang::Math::abs((p_position1->getX() - p_position2->getX()));
    double height_of_zoom_frame = java::lang::Math::abs((p_position1->getY() - p_position2->getY()));
    double center_x = java::lang::Math::min(p_position1->getX(), p_position2->getX()) + (width_of_zoom_frame / 2);
    double center_y = java::lang::Math::min(p_position1->getY(), p_position2->getY()) + (height_of_zoom_frame / 2);
    java::awt::geom::Point2D* center_point = new java::awt::geom::Point2D::Double(center_x, center_y);
    java::awt::Rectangle display_rect = get_viewport_bounds();
    double width_factor = display_rect.getWidth() / width_of_zoom_frame;
    double height_factor = display_rect.getHeight() / height_of_zoom_frame;
    java::awt::geom::Point2D* changed_location = zoom(java::lang::Math::min(width_factor, height_factor), center_point);
    set_viewport_center(changed_location);
}

void BoardPanel::center_display(java::awt::geom::Point2D* p_new_center)
{
    if (!p_new_center)
        return;
    java::awt::Point delta = set_viewport_center(p_new_center);
    java::awt::geom::Point2D* new_center = get_viewport_center();
    java::awt::Point new_mouse_location = java::awt::Point(static_cast<int32_t>((new_center->getX() - delta.getX())), static_cast<int32_t>((new_center->getY() - delta.getY())));
    move_mouse(new java::awt::geom::Point2D(new_mouse_location.getX(), new_mouse_location.getY()));
    repaint();
    board_handling->logfile->start_scope(interactive::LogfileScope::CENTER_DISPLAY);
    geometry::planar::FloatPoint* curr_corner = new geometry::planar::FloatPoint(p_new_center->getX(), p_new_center->getY());
    board_handling->logfile->add_corner(curr_corner);
}

java::awt::geom::Point2D* BoardPanel::get_viewport_center()
{
    java::awt::Point pos = get_viewport_position();
    java::awt::Rectangle display_rect = get_viewport_bounds();
    return new java::awt::geom::Point2D((pos.getX() + display_rect.getCenterX()), (pos.getY() + display_rect.getCenterY()));
}

java::awt::geom::Point2D* BoardPanel::zoom(double p_factor, java::awt::geom::Point2D* p_location)
{
    int32_t max_panel_size = 10000000;
    java::awt::Dimension old_size = getSize();
    java::awt::geom::Point2D* old_center = get_viewport_center();
    if ((p_factor > 1) && (java::lang::Math::max(old_size.getWidth(), old_size.getHeight()) >= max_panel_size))
        return p_location;
    int32_t new_width = static_cast<int32_t>(java::lang::Math::round((p_factor * old_size.getWidth())));
    int32_t new_height = static_cast<int32_t>(java::lang::Math::round((p_factor * old_size.getHeight())));
    java::awt::Dimension new_size(new_width, new_height);
    if (board_handling != nullptr && board_handling->graphics_context != nullptr) {
        std::lock_guard<std::recursive_mutex> view(board_handling->view_mutex);
        board_handling->graphics_context->change_panel_size(new_size);
    }
    setPreferredSize(new_size);
    setSize(new_size);
    if (scroll_pane)
        scroll_pane->updateGeometry();
    java::awt::geom::Point2D* new_cursor = new java::awt::geom::Point2D((p_location->getX() * p_factor), (p_location->getY() * p_factor));
    double dx = new_cursor->getX() - p_location->getX();
    double dy = new_cursor->getY() - p_location->getY();
    java::awt::geom::Point2D* new_center = new java::awt::geom::Point2D((old_center->getX() + dx), (old_center->getY() + dy));
    java::awt::Point adjustment_vector = set_viewport_center(new_center);
    repaint();
    return new java::awt::geom::Point2D(((new_cursor->getX() + adjustment_vector.getX()) + 0.5), ((new_cursor->getY() + adjustment_vector.getY()) + 0.5));
}

java::awt::Rectangle BoardPanel::get_viewport_bounds()
{
    if (!scroll_pane || !scroll_pane->viewport())
        return java::awt::Rectangle(0, 0, width(), height());
    QWidget* vp = scroll_pane->viewport();
    return java::awt::Rectangle(0, 0, vp->width(), vp->height());
}

java::awt::Point BoardPanel::set_viewport_center(java::awt::geom::Point2D* p_point)
{
    if (!p_point)
        return java::awt::Point();
    java::awt::Rectangle display_rect = get_viewport_bounds();
    double x_corner = p_point->getX() - (display_rect.getWidth() / 2);
    double y_corner = p_point->getY() - (display_rect.getHeight() / 2);
    java::awt::Dimension panel_size = getSize();
    double adjusted_x_corner = java::lang::Math::min(x_corner, panel_size.getWidth());
    adjusted_x_corner = java::lang::Math::max(x_corner, 0.0);
    double adjusted_y_corner = java::lang::Math::min(y_corner, panel_size.getHeight());
    adjusted_y_corner = java::lang::Math::max(y_corner, 0.0);
    java::awt::Point new_position(static_cast<int32_t>(adjusted_x_corner), static_cast<int32_t>(adjusted_y_corner));
    set_viewport_position(new_position);
    return java::awt::Point(static_cast<int32_t>((adjusted_x_corner - x_corner)), static_cast<int32_t>((adjusted_y_corner - y_corner)));
}

void BoardPanel::set_selected_signal_layer(int32_t p_signal_layer_no)
{
    if (board_frame->select_parameter_window) {
        board_frame->select_parameter_window->select(p_signal_layer_no);
        popup_menu_dynamic_route->disable_layer_item(p_signal_layer_no);
        popup_menu_stitch_route->disable_layer_item(p_signal_layer_no);
        popup_menu_copy->disable_layer_item(p_signal_layer_no);
    }
}

void BoardPanel::init_colors()
{
    board_handling->graphics_context->item_color_table->addTableModelListener(new BoardPanel_ColorTableListener(this));
    board_handling->graphics_context->other_color_table->addTableModelListener(new BoardPanel_ColorTableListener(this));
    setBackground(board_handling->graphics_context->get_background_color());
}

void BoardPanel::scroll_near_border(java::awt::event::MouseEvent p_evt)
{
    int32_t border_dist = 50;
    java::awt::Rectangle r((p_evt.getX() - border_dist), (p_evt.getY() - border_dist), (2 * border_dist), (2 * border_dist));
    if (scroll_pane)
        scroll_pane->ensureVisible(r.center().x(), r.center().y(), r.width() / 2, r.height() / 2);
}

void BoardPanel::scroll_middle_mouse(java::awt::event::MouseEvent p_evt)
{
    double delta_x = middle_drag_position->x - p_evt.getX();
    double delta_y = middle_drag_position->y - p_evt.getY();
    java::awt::Point view_position = get_viewport_position();
    double x = view_position.x + delta_x;
    double y = view_position.y + delta_y;
    java::awt::Dimension panel_size = getSize();
    x = java::lang::Math::min(x, (panel_size.getWidth() - get_viewport_bounds().getWidth()));
    y = java::lang::Math::min(y, (panel_size.getHeight() - get_viewport_bounds().getHeight()));
    x = java::lang::Math::max(x, 0.0);
    y = java::lang::Math::max(y, 0.0);
    set_viewport_position(java::awt::Point(static_cast<int32_t>(x), static_cast<int32_t>(y)));
}

void BoardPanel::move_mouse(java::awt::geom::Point2D* p_location)
{
    if (!robot || !p_location)
        return;
    java::awt::Point absolute_panel_location = board_frame->absolute_panel_location();
    java::awt::Point view_position = get_viewport_position();
    int32_t x = static_cast<int32_t>(java::lang::Math::round(((absolute_panel_location.getX() - view_position.getX()) + p_location->getX()))) + 1;
    int32_t y = static_cast<int32_t>(java::lang::Math::round((((absolute_panel_location.getY() - view_position.getY()) + p_location->getY()) + 1)));
    robot->mouseMove(x, y);
}

void BoardPanel::set_custom_crosshair_cursor(bool p_value)
{
    if (p_value)
        custom_cursor = Cursor::get_45_degree_cross_hair_cursor();
    else
        custom_cursor = nullptr;
    board_frame->refresh_windows();
    repaint();
}

bool BoardPanel::is_custom_cross_hair_cursor()
{
    return custom_cursor != nullptr;
}

BoardPanel_ColorTableListener::BoardPanel_ColorTableListener(gui::BoardPanel* p_this$0) : this$0(p_this$0) {}

void BoardPanel_ColorTableListener::tableChanged(int*)
{
    this$0->setBackground(this$0->board_handling->graphics_context->get_background_color());
    this$0->repaint();
}

}
