#include "gui/BoardToolbar.h"
#include "gui/fr_package.h"
#include "board/Unit.h"
#include "interactive/RouteMenuState.h"
#include "interactive/SelectMenuState.h"
#include "interactive/DragMenuState.h"

namespace gui {

BoardToolbar::BoardToolbar(gui::BoardFrame* p_board_frame) : QToolBar(p_board_frame)
{
    board_frame = p_board_frame;
    setFloatable(false);
    setMovable(false);
    setIconSize(QSize(24, 24));
    setToolButtonStyle(Qt::ToolButtonIconOnly);

    autoroutingButton = make_tool_button(gui_icon("netautorouteicon.png"),
                                            QStringLiteral("starts autorouting of the complete PCB"), true);
    routingButton = make_tool_button(gui_icon("netrouteicon.png"),
                                      QStringLiteral("activates the manual routing mode"), true);
    selectButton = make_tool_button(gui_icon("selectediticon.png"),
                                     QStringLiteral("activates the select/edit mode"), true);
    dragButton = make_tool_button(gui_icon("dragicon.png"),
                                   QStringLiteral("activates the drag mode to move components and routes"), true);

    auto* mode_group = new QActionGroup(this);
    this->mode_group = mode_group;
    mode_group->setExclusive(true);
    auto add_mode = [&](QToolButton* b) {
        QAction* a = b->defaultAction();
        if (!a) {
            a = new QAction(b->icon(), QString(), this);
            a->setCheckable(true);
            b->setDefaultAction(a);
        }
        mode_group->addAction(a);
        addWidget(b);
    };
    addWidget(autoroutingButton);
    add_mode(routingButton);
    add_mode(selectButton);
    add_mode(dragButton);

    connect(autoroutingButton, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->start_batch_autorouter();
    });
    connect(routingButton, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->set_route_menu_state();
    });
    connect(selectButton, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->set_select_menu_state();
    });
    connect(dragButton, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->set_drag_menu_state();
    });

    addSeparator();
    auto* zoom_all = make_tool_button(gui_icon("zoomfullicon.png"), QStringLiteral("zoom fit all"));
    connect(zoom_all, &QToolButton::clicked, this, [this](bool) { board_frame->zoom_all(); });
    addWidget(zoom_all);
    auto* zoom_mouse = make_tool_button(gui_icon("zoomicon.png"), QStringLiteral("zoom region by mouse"));
    connect(zoom_mouse, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->zoom_region();
    });
    addWidget(zoom_mouse);

    addSeparator();
    auto* undo = make_tool_button(gui_icon("undoicon.png"), QStringLiteral("undo last step"));
    connect(undo, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->cancel_state();
        board_frame->board_panel->board_handling->undo();
        board_frame->refresh_windows();
    });
    addWidget(undo);
    auto* redo = make_tool_button(gui_icon("redoicon.png"), QStringLiteral("redo last undo step"));
    connect(redo, &QToolButton::clicked, this, [this](bool) {
        board_frame->board_panel->board_handling->redo();
    });
    addWidget(redo);

    addSeparator();
    unit_factor_field = new QLineEdit();
    unit_factor_field->setAlignment(Qt::AlignCenter);
    unit_factor_field->setFixedWidth(56);
    unit_factor_field->setText(QStringLiteral("1"));
    connect(unit_factor_field, &QLineEdit::returnPressed, this, [this]() {
        bool ok = false;
        double input_value = unit_factor_field->text().toDouble(&ok);
        if (ok && input_value > 0)
            board_frame->board_panel->board_handling->change_user_unit_factor(input_value);
        unit_factor_field->setText(QString::number(board_frame->board_panel->board_handling->coordinate_transform->user_unit_factor, 'g', 8));
        board_frame->refresh_windows();
    });
    addWidget(unit_factor_field);

    unit_combo_box = new QComboBox();
    unit_combo_box->setFixedWidth(64);
    java::Array<board::Unit*> units = board::Unit::values();
    unit_combo_box->blockSignals(true);
    for (int32_t i = 0; i < units.length; ++i)
        unit_combo_box->addItem(units[i]->toString());
    unit_combo_box->blockSignals(false);
    connect(unit_combo_box, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this](int idx) {
        java::Array<board::Unit*> units = board::Unit::values();
        if (idx < 0 || idx >= units.length)
            return;
        board_frame->board_panel->board_handling->change_user_unit(units[idx]);
        board_frame->refresh_windows();
    });
    addWidget(unit_combo_box);
}

void BoardToolbar::highlight_selected_button()
{
    if (mode_group)
        mode_group->setExclusive(false);
    interactive::InteractiveState* interactive_state = board_frame->board_panel->board_handling->get_interactive_state();
    if (java::narrow<interactive::RouteMenuState*>(interactive_state)) {
        routingButton->setChecked(true);
        dragButton->setChecked(false);
        selectButton->setChecked(false);
        autoroutingButton->setChecked(false);
    } else if (java::narrow<interactive::DragMenuState*>(interactive_state)) {
        dragButton->setChecked(true);
        selectButton->setChecked(false);
        routingButton->setChecked(false);
        autoroutingButton->setChecked(false);
    } else if (java::narrow<interactive::SelectMenuState*>(interactive_state)) {
        selectButton->setChecked(true);
        dragButton->setChecked(false);
        routingButton->setChecked(false);
        autoroutingButton->setChecked(false);
    }
    if (mode_group)
        mode_group->setExclusive(true);
}

void BoardToolbar::highLightAutoroute()
{
    if (mode_group)
        mode_group->setExclusive(false);
    selectButton->setChecked(false);
    dragButton->setChecked(false);
    routingButton->setChecked(false);
    autoroutingButton->setChecked(true);
    if (mode_group)
        mode_group->setExclusive(true);
}

}
