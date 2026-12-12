/*
 * Temporary stubs for GUI symbols referenced from interactive (P5)
 * while src/gui/*.cpp is still commented out (P6).
 * Remove this file from freeRouting.pro when $$files(src/gui/*.cpp) is enabled.
 */
#include "gui/WindowObjectInfo.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"

void gui::WindowObjectInfo::display(java::util::Collection<board::Item*>*,
                                    gui::BoardFrame*,
                                    board::CoordinateTransform*,
                                    QPoint)
{
}

gui::WindowObjectInfo* gui::WindowObjectInfo::display(
    QString, java::util::Collection<board::ObjectInfoPanel_Printable*>*, gui::BoardFrame*,
    board::CoordinateTransform*)
{
    return nullptr;
}

java::Array<QString> gui::BoardFrame::log_file_extensions;
QString gui::BoardFrame::GUI_DEFAULTS_FILE_NAME;
QString gui::BoardFrame::GUI_DEFAULTS_FILE_BACKUP_NAME;
datastructures::FileFilter* gui::BoardFrame::logfile_filter = nullptr;

gui::BoardPanel::BoardPanel() = default;

void gui::BoardPanel::default_init(java::util::Locale, bool) {}
void gui::BoardPanel::create_popup_menus() {}
void gui::BoardPanel::zoom_with_mouse_wheel(java::awt::geom::Point2D*, int32_t) {}
void gui::BoardPanel::mouse_pressed_action(java::awt::event::MouseEvent) {}
void gui::BoardPanel::mouse_dragged_action(java::awt::event::MouseEvent) {}
void gui::BoardPanel::mouse_moved_action(java::awt::event::MouseEvent) {}
void gui::BoardPanel::mouse_clicked_action(java::awt::event::MouseEvent) {}
void gui::BoardPanel::paintComponent(java::awt::Graphics*) {}
QPoint gui::BoardPanel::get_viewport_position() { return QPoint(); }
void gui::BoardPanel::set_viewport_position(QPoint) {}
void gui::BoardPanel::zoom_in(java::awt::geom::Point2D*) {}
void gui::BoardPanel::zoom_out(java::awt::geom::Point2D*) {}
void gui::BoardPanel::zoom_frame(java::awt::geom::Point2D*, java::awt::geom::Point2D*) {}
void gui::BoardPanel::center_display(java::awt::geom::Point2D*) {}
java::awt::geom::Point2D* gui::BoardPanel::get_viewport_center() { return nullptr; }
java::awt::geom::Point2D* gui::BoardPanel::zoom(double, java::awt::geom::Point2D*) { return nullptr; }
java::awt::Rectangle gui::BoardPanel::get_viewport_bounds() { return java::awt::Rectangle(); }
QPoint gui::BoardPanel::set_viewport_center(java::awt::geom::Point2D*) { return QPoint(); }
void gui::BoardPanel::set_selected_signal_layer(int32_t) {}
void gui::BoardPanel::init_colors() {}
void gui::BoardPanel::scroll_near_border(java::awt::event::MouseEvent) {}
void gui::BoardPanel::scroll_middle_mouse(java::awt::event::MouseEvent) {}
void gui::BoardPanel::move_mouse(java::awt::geom::Point2D*) {}
void gui::BoardPanel::set_custom_crosshair_cursor(bool) {}
bool gui::BoardPanel::is_custom_cross_hair_cursor() { return false; }

gui::BoardFrame::BoardFrame() = default;

void gui::BoardFrame::read_logfile(java::io::InputStream*) {}
bool gui::BoardFrame::read(java::io::InputStream*, bool, java::swing::JTextField*) { return false; }
bool gui::BoardFrame::save() { return false; }
void gui::BoardFrame::set_context_sensitive_help(designformats::specctra::Component*, QString) {}
void gui::BoardFrame::set_select_toolbar() {}
void gui::BoardFrame::set_menu_toolbar() {}
QPoint gui::BoardFrame::absolute_panel_location() { return QPoint(); }
void gui::BoardFrame::zoom_all() {}
void gui::BoardFrame::dispose() {}
void gui::BoardFrame::allocate_permanent_subwindows() {}
void gui::BoardFrame::initialize_windows() {}
java::util::Locale gui::BoardFrame::get_locale() { return locale; }
void gui::BoardFrame::set_board_background(java::awt::Color) {}
void gui::BoardFrame::refresh_windows() {}
void gui::BoardFrame::highlight_selected_button() {}
void gui::BoardFrame::highLightAutoroute() {}
void gui::BoardFrame::goto_selected_snapshot() {}
void gui::BoardFrame::select_previous_snapshot() {}
void gui::BoardFrame::select_next_snapshot() {}
gui::BoardFrame_SubwindowSelections* gui::BoardFrame::get_snapshot_subwindow_selections()
{
    return nullptr;
}
void gui::BoardFrame::set_snapshot_subwindow_selections(gui::BoardFrame_SubwindowSelections*) {}
void gui::BoardFrame::repaint_all() {}
