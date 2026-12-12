#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include <atomic>

namespace gui {
class BoardPanel : public QWidget {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777155LL;
    BoardPanel(interactive::ScreenMessages* p_screen_messages, gui::BoardFrame* p_board_frame, java::util::Locale p_locale, bool whiteBackground);
    virtual void default_init(java::util::Locale p_locale, bool whiteBackground);
    virtual void create_popup_menus();
    virtual void zoom_with_mouse_wheel(java::awt::geom::Point2D* p_point, int32_t p_wheel_rotation);
    virtual void mouse_pressed_action(java::awt::event::MouseEvent evt);
    virtual void mouse_dragged_action(java::awt::event::MouseEvent evt);
    virtual void mouse_moved_action(java::awt::event::MouseEvent p_evt);
    virtual void mouse_clicked_action(java::awt::event::MouseEvent evt);
    virtual java::awt::Point get_viewport_position();
    virtual void set_viewport_position(java::awt::Point p_position);
    virtual void zoom_in(java::awt::geom::Point2D* p_position);
    virtual void zoom_out(java::awt::geom::Point2D* p_position);
    virtual void zoom_frame(java::awt::geom::Point2D* p_position1, java::awt::geom::Point2D* p_position2);
    virtual void center_display(java::awt::geom::Point2D* p_new_center);
    virtual java::awt::geom::Point2D* get_viewport_center();
    virtual java::awt::geom::Point2D* zoom(double p_factor, java::awt::geom::Point2D* p_location);
    virtual java::awt::Rectangle get_viewport_bounds();
    virtual java::awt::Point set_viewport_center(java::awt::geom::Point2D* p_point);
    virtual void set_selected_signal_layer(int32_t p_signal_layer_no);
    virtual void init_colors();
    virtual void scroll_near_border(java::awt::event::MouseEvent p_evt);
    virtual void scroll_middle_mouse(java::awt::event::MouseEvent p_evt);
    virtual void move_mouse(java::awt::geom::Point2D* p_location);
    virtual void set_custom_crosshair_cursor(bool p_value);
    virtual bool is_custom_cross_hair_cursor();
    void setBackground(const QColor& c);
    void setPreferredSize(const QSize& s);
    void setSize(const QSize& s);
    java::awt::Dimension getSize() const;
    java::awt::Dimension getPreferredSize() const;
    void note_view_size();
    std::atomic<int> shown_w{0};
    std::atomic<int> shown_h{0};
    std::atomic<unsigned> shown_bg{0xff000000u};
    void paintImmediately(java::awt::Rectangle* r);
    void repaint();
    void repaint(java::awt::Rectangle* r);
    java::swing::JPopupMenu* popup_menu_insert_cancel = nullptr;
    gui::PopupMenuCopy* popup_menu_copy = nullptr;
    gui::PopupMenuMove* popup_menu_move = nullptr;
    java::swing::JPopupMenu* popup_menu_corneritem_construction = nullptr;
    java::swing::JPopupMenu* popup_menu_main = nullptr;
    gui::PopupMenuDynamicRoute* popup_menu_dynamic_route = nullptr;
    gui::PopupMenuStitchRoute* popup_menu_stitch_route = nullptr;
    java::swing::JPopupMenu* popup_menu_select = nullptr;
    interactive::ScreenMessages* screen_messages = nullptr;
    gui::BoardFrame* board_frame = nullptr;
    interactive::BoardHandling* board_handling = nullptr;
    QScrollArea* scroll_pane = nullptr;
    java::awt::geom::Point2D* right_button_click_location = nullptr;
    static constexpr double c_zoom_factor = 2.0;
    java::awt::Robot* robot = nullptr;
    java::awt::Point* middle_drag_position = nullptr;
    gui::Cursor* custom_cursor = nullptr;
    BoardPanel();
    virtual ~BoardPanel() = default;
protected:
    bool event(QEvent* e) override;
    void paintEvent(QPaintEvent* e) override;
    void resizeEvent(QResizeEvent* e) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseDoubleClickEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void wheelEvent(QWheelEvent* e) override;
    void keyPressEvent(QKeyEvent* e) override;
    QSize sizeHint() const override;
private:
    java::awt::event::MouseEvent make_mouse_ev(QMouseEvent* e, int id);
    int click_count_ = 1;
    qint64 last_press_ms_ = 0;
    QPoint last_press_pt_;
    bool mouse_dragged_since_press_ = false;
    bool press_open_ = false;
    qint64 last_clicked_ms_ = 0;
    QPoint last_click_pt_;
    QSize preferred_{1200, 900};
};
class BoardPanel_ColorTableListener : public virtual java::lang::Object {
public:
    gui::BoardPanel* this$0 = nullptr;
    virtual void tableChanged(int* p_event);
    BoardPanel_ColorTableListener(gui::BoardPanel* p_this$0);
    BoardPanel_ColorTableListener() = default;
    virtual ~BoardPanel_ColorTableListener() = default;
};
}
