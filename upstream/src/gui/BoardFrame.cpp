#include "gui/BoardFrame.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"
#include "interactive/ScreenMessages.h"
#include "datastructures/FileFilter.h"
#include "datastructures/IdNoGenerator.h"
#include "board/TestLevel.h"
#include "board/BoardObservers.h"
#include "designformats/specctra/DsnFile.h"
#include "board/ItemIdNoGenerator.h"
#include "board/BoardObserverAdaptor.h"
#include "board/Item.h"
#include <QtGui/QCloseEvent>
#include <QtGui/QWindowStateChangeEvent>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>

namespace gui {
java::Array<QString> BoardFrame::log_file_extensions({QStringLiteral("log")});

QString BoardFrame::GUI_DEFAULTS_FILE_NAME = QStringLiteral("gui_defaults.par");

QString BoardFrame::GUI_DEFAULTS_FILE_BACKUP_NAME = QStringLiteral("gui_defaults.par.bak");

datastructures::FileFilter* BoardFrame::logfile_filter = new datastructures::FileFilter(BoardFrame::log_file_extensions);

BoardFrame::BoardFrame(gui::DesignFile* p_design, bool autoSaveSpectraSessionFileOnExit_, board::TestLevel* p_test_level, java::util::Locale p_locale, bool whiteBackground)
    : BoardFrame(p_design, autoSaveSpectraSessionFileOnExit_, p_test_level, new board::BoardObserverAdaptor(), new board::ItemIdNoGenerator(), p_locale, whiteBackground)
{
}

BoardFrame::BoardFrame(gui::DesignFile* p_design, bool autoSaveSpectraSessionFileOnExit_, board::TestLevel* p_test_level, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, java::util::Locale p_locale, bool whiteBackground)
{
    is_main_board_window_ = true;
    setAttribute(Qt::WA_DeleteOnClose, false);
    permanent_subwindows = java::Array<gui::BoardSavableSubWindow*>(SUBWINDOW_COUNT);
    temporary_subwindows = new java::util::LinkedList<gui::BoardTemporarySubWindow*>();
    design_file = p_design;
    test_level = p_test_level;
    board_observers = p_observers;
    item_id_no_generator = p_item_id_no_generator;
    locale = p_locale;
    resources = bundle("gui.resources.BoardFrame", p_locale);
    autoSaveSpectraSessionFileOnExit = autoSaveSpectraSessionFileOnExit_;

    menubar = BoardMenuBar::get_instance(this, autoSaveSpectraSessionFileOnExit);
    setMenuBar(menubar);

    toolbar_panel = new BoardToolbar(this);
    select_toolbar = new BoardToolbarSelectedItem(this);
    addToolBar(Qt::TopToolBarArea, toolbar_panel);
    addToolBar(Qt::TopToolBarArea, select_toolbar);
    select_toolbar->hide();
    toolbar_panel->raise();

    message_panel = new BoardPanelStatus(locale);
    screen_messages = new interactive::ScreenMessages(message_panel->status_message, message_panel->add_message, message_panel->current_layer, message_panel->mouse_position, locale);

    scroll_pane = new QScrollArea();
    scroll_pane->setWidgetResizable(false);
    scroll_pane->setFocusPolicy(Qt::NoFocus);
    scroll_pane->setMinimumSize(90, 60);
    scroll_pane->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    board_panel = new BoardPanel(screen_messages, this, p_locale, whiteBackground);
    scroll_pane->setWidget(board_panel);

    auto* center = new QWidget();
    auto* v = new QVBoxLayout(center);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);
    v->addWidget(scroll_pane, 1);
    v->addWidget(message_panel);
    setCentralWidget(center);

    setWindowTitle(resources.getString(QStringLiteral("title")));
    resize(1150, 900);
}

BoardFrame::BoardFrame()
{
    permanent_subwindows = java::Array<gui::BoardSavableSubWindow*>(SUBWINDOW_COUNT);
    temporary_subwindows = new java::util::LinkedList<gui::BoardTemporarySubWindow*>();
}

void BoardFrame::read_logfile(java::io::InputStream* p_input_stream)
{
    board_panel->board_handling->read_logfile(p_input_stream);
}

bool BoardFrame::read(java::io::InputStream* p_input_stream, bool p_is_import, QLabel* p_message_field)
{
    java::awt::Point viewport_position = nullptr;
    if (p_is_import) {
        designformats::specctra::DsnFile_ReadResult* read_result = board_panel->board_handling->import_design(p_input_stream, board_observers, item_id_no_generator, test_level);
        if (read_result != designformats::specctra::DsnFile_ReadResult::OK) {
            if (p_message_field) {
                if (read_result == designformats::specctra::DsnFile_ReadResult::OUTLINE_MISSING)
                    p_message_field->setText(resources.getString(QStringLiteral("error_7")));
                else
                    p_message_field->setText(resources.getString(QStringLiteral("error_6")));
            }
            return false;
        }
        viewport_position = java::awt::Point(0, 0);
        initialize_windows();
    } else {
        java::io::ObjectInputStream* object_stream = nullptr;
        try {
            object_stream = new java::io::ObjectInputStream(p_input_stream);
        } catch (java::io::IOException*) {
            return false;
        }
        if (!board_panel->board_handling->read_design(object_stream, test_level))
            return false;
        java::awt::Point frame_location;
        java::awt::Rectangle frame_bounds;
        try {
            viewport_position = static_cast<java::awt::Point>(object_stream->readObject());
            frame_location = static_cast<java::awt::Point>(object_stream->readObject());
            frame_bounds = static_cast<java::awt::Rectangle>(object_stream->readObject());
        } catch (java::lang::Exception*) {
            return false;
        }
        setLocation(frame_location);
        setBounds(frame_bounds);
        allocate_permanent_subwindows();
        for (int32_t i = 0; i < permanent_subwindows.length; ++i)
            permanent_subwindows[i]->read(object_stream);
    }
    try {
        p_input_stream->close();
    } catch (java::io::IOException*) {
        return false;
    }
    java::awt::Dimension panel_size = board_panel->board_handling->graphics_context->get_panel_size();
    board_panel->setSize(panel_size);
    board_panel->setPreferredSize(panel_size);
    if (!java::fr_eq(viewport_position, nullptr))
        board_panel->set_viewport_position(viewport_position);
    board_panel->create_popup_menus();
    board_panel->init_colors();
    board_panel->board_handling->create_ratsnest();
    highlight_selected_button();
    if (toolbar_panel && toolbar_panel->unit_factor_field)
        toolbar_panel->unit_factor_field->setText(QString::number(board_panel->board_handling->coordinate_transform->user_unit_factor, 'g', 8));
    if (toolbar_panel && toolbar_panel->unit_combo_box) {
        board::Unit* u = board_panel->board_handling->coordinate_transform->user_unit;
        java::Array<board::Unit*> units = board::Unit::values();
        for (int32_t i = 0; i < units.length; ++i) {
            if (units[i] == u) {
                toolbar_panel->unit_combo_box->setCurrentIndex(i);
                break;
            }
        }
    }
    setVisible(true);
    if (toolbar_panel)
        toolbar_panel->raise();
    for (QMenu* m : findChildren<QMenu*>()) {
        if (!m)
            continue;
        m->setWindowFlags(m->windowFlags() | Qt::Popup);
        if (m->parentWidget() == this || qobject_cast<QMenuBar*>(m->parentWidget()))
            m->hide();
    }
    if (p_is_import) {
        java::io::InputStream* input_stream = nullptr;
        bool defaults_file_found = true;
        java::io::File* defaults_file = new java::io::File(design_file->get_parent(), GUI_DEFAULTS_FILE_NAME);
        try {
            input_stream = new java::io::FileInputStream(defaults_file);
        } catch (java::io::FileNotFoundException*) {
            defaults_file_found = false;
        }
        if (defaults_file_found) {
            if (!GUIDefaultsFile::read(this, board_panel->board_handling, input_stream))
                screen_messages->set_status_message(resources.getString(QStringLiteral("error_1")));
            try {
                input_stream->close();
            } catch (java::io::IOException*) {
                return false;
            }
        }
        zoom_all();
    }
    return true;
}

bool BoardFrame::save()
{
    if (routing_blocks_gui())
        return false;
    if (!design_file)
        return false;
    java::io::OutputStream* output_stream = nullptr;
    java::io::ObjectOutputStream* object_stream = nullptr;
    try {
        output_stream = new java::io::FileOutputStream(design_file->get_output_file());
        object_stream = new java::io::ObjectOutputStream(output_stream);
    } catch (java::io::IOException*) {
        screen_messages->set_status_message(resources.getString(QStringLiteral("error_2")));
        return false;
    } catch (java::lang::SecurityException*) {
        screen_messages->set_status_message(resources.getString(QStringLiteral("error_3")));
        return false;
    }
    if (!board_panel->board_handling->save_design_file(object_stream))
        return false;
    try {
        object_stream->writeObject(board_panel->get_viewport_position());
        object_stream->writeObject(getLocation());
        object_stream->writeObject(getBounds());
    } catch (java::io::IOException*) {
        screen_messages->set_status_message(resources.getString(QStringLiteral("error_4")));
        return false;
    }
    for (int32_t i = 0; i < permanent_subwindows.length; ++i)
        permanent_subwindows[i]->save(object_stream);
    try {
        object_stream->flush();
        output_stream->close();
    } catch (java::io::IOException*) {
        screen_messages->set_status_message(resources.getString(QStringLiteral("error_5")));
        return false;
    }
    return true;
}

void BoardFrame::set_context_sensitive_help(QWidget*, QString) {}

void BoardFrame::set_select_toolbar()
{
    if (toolbar_panel)
        toolbar_panel->hide();
    if (select_toolbar)
        select_toolbar->show();
}

void BoardFrame::set_menu_toolbar()
{
    if (select_toolbar)
        select_toolbar->hide();
    if (toolbar_panel)
        toolbar_panel->show();
}

java::awt::Point BoardFrame::absolute_panel_location()
{
    if (!board_panel)
        return java::awt::Point();
    const QPoint g = board_panel->mapToGlobal(QPoint(0, 0));
    return java::awt::Point(g.x(), g.y());
}

void BoardFrame::zoom_all()
{
    if (board_panel == nullptr || board_panel->board_handling == nullptr
        || board_panel->board_handling->graphics_context == nullptr)
        return;
    std::lock_guard<std::recursive_mutex> view(board_panel->board_handling->view_mutex);
    board_panel->board_handling->adjust_design_bounds();
    java::awt::Rectangle display_rect = board_panel->get_viewport_bounds();
    java::awt::Rectangle* design_bounds_ptr = board_panel->board_handling->graphics_context->get_design_bounds();
    java::awt::Rectangle design_bounds = design_bounds_ptr ? *design_bounds_ptr : java::awt::Rectangle();
    double width_factor = display_rect.getWidth() / design_bounds.getWidth();
    double height_factor = display_rect.getHeight() / design_bounds.getHeight();
    double zoom_factor = java::lang::Math::min(width_factor, height_factor);
    java::awt::geom::Point2D* zoom_center = board_panel->board_handling->graphics_context->get_design_center();
    board_panel->zoom(zoom_factor, zoom_center);
    java::awt::geom::Point2D* new_vieport_center = board_panel->board_handling->graphics_context->get_design_center();
    board_panel->set_viewport_center(new_vieport_center);
}

void BoardFrame::dispose()
{
    for (int32_t i = 0; i < permanent_subwindows.length; ++i) {
        if (permanent_subwindows[i]) {
            permanent_subwindows[i]->dispose();
            permanent_subwindows[i] = nullptr;
        }
    }
    if (temporary_subwindows) {
        for (auto* fr_fe_curr_subwindow : java::iterate(temporary_subwindows)) {
            auto* curr_subwindow = java::narrow<BoardTemporarySubWindow*>(fr_fe_curr_subwindow);
            if (curr_subwindow)
                curr_subwindow->board_frame_disposed();
        }
    }
    if (board_panel && board_panel->board_handling) {
        board_panel->board_handling->dispose();
        board_panel->board_handling = nullptr;
    }
    hide();
    if (on_closed_)
        on_closed_();
}

void BoardFrame::allocate_permanent_subwindows()
{
    color_manager = new ColorManager(this);
    permanent_subwindows[0] = color_manager;
    object_visibility_window = WindowObjectVisibility::get_instance(this);
    permanent_subwindows[1] = object_visibility_window;
    layer_visibility_window = WindowLayerVisibility::get_instance(this);
    permanent_subwindows[2] = layer_visibility_window;
    display_misc_window = new WindowDisplayMisc(this);
    permanent_subwindows[3] = display_misc_window;
    snapshot_window = new WindowSnapshot(this);
    permanent_subwindows[4] = snapshot_window;
    route_parameter_window = new WindowRouteParameter(this);
    permanent_subwindows[5] = route_parameter_window;
    select_parameter_window = new WindowSelectParameter(this);
    permanent_subwindows[6] = select_parameter_window;
    clearance_matrix_window = new WindowClearanceMatrix(this);
    permanent_subwindows[7] = clearance_matrix_window;
    padstacks_window = new WindowPadstacks(this);
    permanent_subwindows[8] = padstacks_window;
    packages_window = new WindowPackages(this);
    permanent_subwindows[9] = packages_window;
    components_window = new WindowComponents(this);
    permanent_subwindows[10] = components_window;
    incompletes_window = new WindowIncompletes(this);
    permanent_subwindows[11] = incompletes_window;
    clearance_violations_window = new WindowClearanceViolations(this);
    permanent_subwindows[12] = clearance_violations_window;
    net_info_window = new WindowNets(this);
    permanent_subwindows[13] = net_info_window;
    via_window = new WindowVia(this);
    permanent_subwindows[14] = via_window;
    edit_vias_window = new WindowEditVias(this);
    permanent_subwindows[15] = edit_vias_window;
    edit_net_rules_window = new WindowNetClasses(this);
    permanent_subwindows[16] = edit_net_rules_window;
    assign_net_classes_window = new WindowAssignNetClass(this);
    permanent_subwindows[17] = assign_net_classes_window;
    length_violations_window = new WindowLengthViolations(this);
    permanent_subwindows[18] = length_violations_window;
    about_window = new WindowAbout(locale);
    permanent_subwindows[19] = about_window;
    move_parameter_window = new WindowMoveParameter(this);
    permanent_subwindows[20] = move_parameter_window;
    unconnected_route_window = new WindowUnconnectedRoute(this);
    permanent_subwindows[21] = unconnected_route_window;
    route_stubs_window = new WindowRouteStubs(this);
    permanent_subwindows[22] = route_stubs_window;
    autoroute_parameter_window = new WindowAutorouteParameter(this);
    permanent_subwindows[23] = autoroute_parameter_window;
}

void BoardFrame::initialize_windows()
{
    allocate_permanent_subwindows();
    setLocation(120, 0);
    select_parameter_window->setLocation(0, 0);
    route_parameter_window->setLocation(0, 100);
    autoroute_parameter_window->setLocation(0, 200);
    move_parameter_window->setLocation(0, 50);
    clearance_matrix_window->setLocation(0, 150);
    via_window->setLocation(50, 150);
    edit_vias_window->setLocation(100, 150);
    edit_net_rules_window->setLocation(100, 200);
    assign_net_classes_window->setLocation(100, 250);
    padstacks_window->setLocation(100, 30);
    packages_window->setLocation(200, 30);
    components_window->setLocation(300, 30);
    incompletes_window->setLocation(400, 30);
    clearance_violations_window->setLocation(500, 30);
    length_violations_window->setLocation(550, 30);
    net_info_window->setLocation(350, 30);
    unconnected_route_window->setLocation(650, 30);
    route_stubs_window->setLocation(600, 30);
    snapshot_window->setLocation(0, 250);
    layer_visibility_window->setLocation(0, 450);
    object_visibility_window->setLocation(0, 550);
    display_misc_window->setLocation(0, 350);
    color_manager->setLocation(0, 600);
    about_window->setLocation(200, 200);
}

java::util::Locale BoardFrame::get_locale()
{
    return locale;
}

void BoardFrame::set_board_background(java::awt::Color p_color)
{
    board_panel->setBackground(p_color);
}

bool BoardFrame::routing_blocks_gui() const
{
    return board_panel != nullptr && board_panel->board_handling != nullptr
        && board_panel->board_handling->gui_blocked_by_routing();
}

void BoardFrame::refresh_windows()
{
    if (board_panel != nullptr && board_panel->board_handling != nullptr
        && board_panel->board_handling->gui_blocked_by_routing())
        return;
    if (!java::awt::fr_gui_thread()) {
        java::awt::fr_gui_sync(this, [this]() { refresh_windows(); });
        return;
    }
    for (int32_t i = 0; i < permanent_subwindows.length; ++i) {
        if (permanent_subwindows[i])
            permanent_subwindows[i]->refresh();
    }
}

void BoardFrame::highlight_selected_button()
{
    if (toolbar_panel)
        toolbar_panel->highlight_selected_button();
}

void BoardFrame::highLightAutoroute()
{
    if (toolbar_panel)
        toolbar_panel->highLightAutoroute();
}

void BoardFrame::goto_selected_snapshot()
{
    if (snapshot_window)
        snapshot_window->goto_selected();
}

void BoardFrame::select_previous_snapshot()
{
    if (snapshot_window)
        snapshot_window->select_previous_item();
}

void BoardFrame::select_next_snapshot()
{
    if (snapshot_window)
        snapshot_window->select_next_item();
}

gui::BoardFrame_SubwindowSelections* BoardFrame::get_snapshot_subwindow_selections()
{
    auto* result = new BoardFrame_SubwindowSelections();
    result->incompletes_selection = incompletes_window->get_snapshot_info();
    result->packages_selection = packages_window->get_snapshot_info();
    result->nets_selection = net_info_window->get_snapshot_info();
    result->components_selection = components_window->get_snapshot_info();
    result->padstacks_selection = padstacks_window->get_snapshot_info();
    return result;
}

void BoardFrame::set_snapshot_subwindow_selections(gui::BoardFrame_SubwindowSelections* p_filters)
{
    incompletes_window->set_snapshot_info(p_filters->incompletes_selection);
    packages_window->set_snapshot_info(p_filters->packages_selection);
    net_info_window->set_snapshot_info(p_filters->nets_selection);
    components_window->set_snapshot_info(p_filters->components_selection);
    padstacks_window->set_snapshot_info(p_filters->padstacks_selection);
}

void BoardFrame::repaint_all()
{
    repaint();
    for (int32_t i = 0; i < permanent_subwindows.length; ++i) {
        if (permanent_subwindows[i])
            permanent_subwindows[i]->repaint();
    }
}

void BoardFrame::iconify_subwindows(bool iconified)
{
    for (int32_t i = 0; i < permanent_subwindows.length; ++i) {
        if (!permanent_subwindows[i])
            continue;
        if (iconified)
            permanent_subwindows[i]->parent_iconified();
        else
            permanent_subwindows[i]->parent_deiconified();
    }
    if (!temporary_subwindows)
        return;
    for (auto* fr_fe_curr_subwindow : java::iterate(temporary_subwindows)) {
        auto* curr_subwindow = java::narrow<BoardSubWindow*>(fr_fe_curr_subwindow);
        if (!curr_subwindow)
            continue;
        if (iconified)
            curr_subwindow->parent_iconified();
        else
            curr_subwindow->parent_deiconified();
    }
}

void BoardFrame::closeEvent(QCloseEvent* e)
{
    if (routing_blocks_gui()) {
        e->ignore();
        return;
    }
    if (!autoSaveSpectraSessionFileOnExit) {
        if (QMessageBox::question(this, QString(), resources.getString(QStringLiteral("confirm_cancel")),
                                  QMessageBox::Yes | QMessageBox::No)
            != QMessageBox::Yes) {
            e->ignore();
            return;
        }
    } else if (design_file) {
        design_file->write_specctra_session_file(this);
    }
    dispose();
    e->accept();
}

void BoardFrame::changeEvent(QEvent* e)
{
    QMainWindow::changeEvent(e);
    if (e->type() == QEvent::WindowStateChange) {
        if (windowState() & Qt::WindowMinimized)
            iconify_subwindows(true);
        else
            iconify_subwindows(false);
    }
}

}
