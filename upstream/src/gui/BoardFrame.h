#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class BoardFrame : public QMainWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777220LL;
    BoardFrame(gui::DesignFile* p_design, bool autoSaveSpectraSessionFileOnExit_, board::TestLevel* p_test_level, java::util::Locale p_locale, bool whiteBackground);
    BoardFrame(gui::DesignFile* p_design, bool autoSaveSpectraSessionFileOnExit_, board::TestLevel* p_test_level, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, java::util::Locale p_locale, bool whiteBackground);
    virtual void read_logfile(java::io::InputStream* p_input_stream);
    virtual bool read(java::io::InputStream* p_input_stream, bool p_is_import, QLabel* p_message_field);
    virtual bool save();
    virtual void set_context_sensitive_help(QWidget* p_component, QString p_help_id);
    virtual void set_select_toolbar();
    virtual void set_menu_toolbar();
    virtual java::awt::Point absolute_panel_location();
    virtual void zoom_all();
    virtual void dispose();
    virtual void allocate_permanent_subwindows();
    virtual void initialize_windows();
    virtual java::util::Locale get_locale();
    virtual void set_board_background(java::awt::Color p_color);
    virtual void refresh_windows();
    bool routing_blocks_gui() const;
    virtual void highlight_selected_button();
    virtual void highLightAutoroute();
    virtual void goto_selected_snapshot();
    virtual void select_previous_snapshot();
    virtual void select_next_snapshot();
    virtual gui::BoardFrame_SubwindowSelections* get_snapshot_subwindow_selections();
    virtual void set_snapshot_subwindow_selections(gui::BoardFrame_SubwindowSelections* p_filters);
    virtual void repaint_all();
    void addWindowListener(std::function<void()> fn) { on_closed_ = std::move(fn); }
    void setTitle(const QString& t) { setWindowTitle(t); }
    void setLocation(int x, int y) { move(x, y); }
    void setLocation(const QPoint& p) { move(p); }
    void setLocation(const java::awt::Point& p) { move(p.x, p.y); }
    QPoint getLocation() const { return pos(); }
    java::awt::Rectangle getBounds() const { return java::awt::Rectangle(geometry()); }
    void setBounds(const QRect& r) { setGeometry(r); }
    QScrollArea* scroll_pane = nullptr;
    gui::BoardMenuBar* menubar = nullptr;
    gui::BoardPanel* board_panel = nullptr;
    gui::BoardToolbar* toolbar_panel = nullptr;
    gui::BoardToolbarSelectedItem* select_toolbar = nullptr;
    gui::BoardPanelStatus* message_panel = nullptr;
    interactive::ScreenMessages* screen_messages = nullptr;
    board::TestLevel* test_level = nullptr;
    java::util::ResourceBundle resources{};
    java::util::Locale locale{};
    bool autoSaveSpectraSessionFileOnExit = false;
    board::BoardObservers* board_observers = nullptr;
    datastructures::IdNoGenerator* item_id_no_generator = nullptr;
    gui::WindowAbout* about_window = nullptr;
    gui::WindowRouteParameter* route_parameter_window = nullptr;
    gui::WindowAutorouteParameter* autoroute_parameter_window = nullptr;
    gui::WindowSelectParameter* select_parameter_window = nullptr;
    gui::WindowMoveParameter* move_parameter_window = nullptr;
    gui::WindowClearanceMatrix* clearance_matrix_window = nullptr;
    gui::WindowVia* via_window = nullptr;
    gui::WindowEditVias* edit_vias_window = nullptr;
    gui::WindowNetClasses* edit_net_rules_window = nullptr;
    gui::WindowAssignNetClass* assign_net_classes_window = nullptr;
    gui::WindowPadstacks* padstacks_window = nullptr;
    gui::WindowPackages* packages_window = nullptr;
    gui::WindowIncompletes* incompletes_window = nullptr;
    gui::WindowNets* net_info_window = nullptr;
    gui::WindowClearanceViolations* clearance_violations_window = nullptr;
    gui::WindowLengthViolations* length_violations_window = nullptr;
    gui::WindowUnconnectedRoute* unconnected_route_window = nullptr;
    gui::WindowRouteStubs* route_stubs_window = nullptr;
    gui::WindowComponents* components_window = nullptr;
    gui::WindowLayerVisibility* layer_visibility_window = nullptr;
    gui::WindowObjectVisibility* object_visibility_window = nullptr;
    gui::WindowDisplayMisc* display_misc_window = nullptr;
    gui::WindowSnapshot* snapshot_window = nullptr;
    gui::ColorManager* color_manager = nullptr;
    static constexpr int32_t SUBWINDOW_COUNT = 24;
    java::Array<gui::BoardSavableSubWindow*> permanent_subwindows{};
    java::util::Collection<gui::BoardTemporarySubWindow*>* temporary_subwindows = nullptr;
    gui::DesignFile* design_file = nullptr;
    static java::Array<QString> log_file_extensions;
    static QString GUI_DEFAULTS_FILE_NAME;
    static QString GUI_DEFAULTS_FILE_BACKUP_NAME;
    static datastructures::FileFilter* logfile_filter;
    bool is_main_board_window_ = false;
    std::function<void()> on_closed_;
    BoardFrame();
    virtual ~BoardFrame() = default;
protected:
    void closeEvent(QCloseEvent* e) override;
    void changeEvent(QEvent* e) override;
private:
    void iconify_subwindows(bool iconified);
};
class BoardFrame_SubwindowSelections : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777221LL;
    gui::WindowObjectListWithFilter_SnapshotInfo* incompletes_selection = nullptr;
    gui::WindowObjectListWithFilter_SnapshotInfo* packages_selection = nullptr;
    gui::WindowObjectListWithFilter_SnapshotInfo* nets_selection = nullptr;
    gui::WindowObjectListWithFilter_SnapshotInfo* components_selection = nullptr;
    gui::WindowObjectListWithFilter_SnapshotInfo* padstacks_selection = nullptr;
    BoardFrame_SubwindowSelections() = default;
    virtual ~BoardFrame_SubwindowSelections() = default;
};
}
