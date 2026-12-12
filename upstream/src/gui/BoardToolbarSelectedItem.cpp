#include "gui/BoardToolbarSelectedItem.h"
#include "gui/fr_package.h"
#include "rules/ClearanceMatrix.h"

namespace gui {

static QToolButton* text_tool_button(const QString& text, const QString& tip)
{
    auto* b = new QToolButton();
    b->setText(text);
    b->setToolTip(tip);
    b->setAutoRaise(true);
    b->setFocusPolicy(Qt::NoFocus);
    b->setToolButtonStyle(Qt::ToolButtonTextOnly);
    return b;
}

BoardToolbarSelectedItem::BoardToolbarSelectedItem(gui::BoardFrame* p_board_frame) : QToolBar(p_board_frame)
{
    board_frame = p_board_frame;
    resources = bundle("gui.resources.BoardToolbarSelectedItem", p_board_frame->get_locale());
    setFloatable(false);
    setMovable(false);
    setIconSize(QSize(24, 24));

    auto add_click = [this](QToolButton* b, std::function<void()> fn) {
        addWidget(b);
        connect(b, &QToolButton::clicked, this, [fn](bool) {
            if (fn)
                fn();
        });
    };

    add_click(text_tool_button(resources.getString(QStringLiteral("cancel")),
                                resources.getString(QStringLiteral("cancel_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->cancel_state(); });
    add_click(make_tool_button(gui_icon("componentinfoicon.png"), resources.getString(QStringLiteral("info_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->display_selected_item_info(); });
    add_click(make_tool_button(gui_icon("deleteicon.png"), resources.getString(QStringLiteral("delete_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->delete_selected_items(); });
    add_click(make_tool_button(gui_icon("netautorouteicon.png"), resources.getString(QStringLiteral("autoroute_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->autoroute_selected_items(); });
    add_click(make_tool_button(gui_icon("lock.png"), resources.getString(QStringLiteral("fix_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->fix_selected_items(); });
    add_click(make_tool_button(gui_icon("unlock.png"), resources.getString(QStringLiteral("unfix_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->unfix_selected_items(); });
    add_click(text_tool_button(resources.getString(QStringLiteral("cutout")),
                                resources.getString(QStringLiteral("cutout_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->cutout_selected_items(); });
    add_click(text_tool_button(resources.getString(QStringLiteral("pull_tight")),
                                resources.getString(QStringLiteral("pull_tight_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->optimize_selected_items(); });
    add_click(text_tool_button(resources.getString(QStringLiteral("fanout")),
                                resources.getString(QStringLiteral("fanout_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->fanout_selected_items(); });
    add_click(text_tool_button(resources.getString(QStringLiteral("spacing")),
                                resources.getString(QStringLiteral("spacing_tooltip"))),
              [this]() { assign_clearance_class(); });
    add_click(make_tool_button(gui_icon("nodeicon.png"), resources.getString(QStringLiteral("nets_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->extend_selection_to_whole_nets(); });
    add_click(make_tool_button(gui_icon("netlisticon.png"), resources.getString(QStringLiteral("conn_sets_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->extend_selection_to_whole_connected_sets(); });
    add_click(make_tool_button(gui_icon("snodeicon.png"), resources.getString(QStringLiteral("connections_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->extend_selection_to_whole_connections(); });
    add_click(make_tool_button(gui_icon("componenticon.png"), resources.getString(QStringLiteral("components_tooltip"))),
              [this]() { board_frame->board_panel->board_handling->extend_selection_to_whole_components(); });
}

void BoardToolbarSelectedItem::assign_clearance_class()
{
    if (board_frame->board_panel->board_handling->is_board_read_only())
        return;
    rules::ClearanceMatrix* clearance_matrix = board_frame->board_panel->board_handling->get_routing_board()->rules->clearance_matrix;
    QStringList names;
    for (int32_t i = 0; i < clearance_matrix->get_class_count(); ++i)
        names << clearance_matrix->get_name(i);
    const QString selected = input_item(this, resources.getString(QStringLiteral("select_clearance_class")),
                                         resources.getString(QStringLiteral("assign_clearance_class")), names);
    if (selected.isEmpty())
        return;
    int32_t class_index = clearance_matrix->get_no(selected);
    if (class_index < 0)
        return;
    board_frame->board_panel->board_handling->assign_clearance_classs_to_selected_items(class_index);
}

}
