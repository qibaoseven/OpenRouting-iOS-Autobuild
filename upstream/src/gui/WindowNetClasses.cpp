#include "gui/WindowNetClasses.h"
#include "gui/fr_package.h"
#include "rules/NetClass.h"
#include "rules/ViaRule.h"
#include "rules/BoardRules.h"
#include "board/ObjectInfoPanel.h"
#include "board/BasicBoard.h"
#include "board/CoordinateTransform.h"
#include "board/Layer.h"
#include "board/RoutingBoard.h"
#include "board/LayerStructure.h"
#include "board/Item.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/Nets.h"
#include "rules/BoardRules.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowNetClasses::WindowNetClasses(gui::BoardFrame* p_board_frame) {
    this->subwindows = new java::util::LinkedList<gui::BoardSubWindow*>();
    resources = bundle("gui.resources.WindowNetClasses", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("title")));
    board_frame = p_board_frame;
    main_panel = new java::swing::JPanel();
    auto* lay = new QVBoxLayout();
    main_panel->setLayout(lay);
    board::BasicBoard* routing_board = p_board_frame->board_panel->board_handling->get_routing_board();
    cl_class_combo_box = new java::swing::JComboBox();
    via_rule_combo_box = new java::swing::JComboBox();
    layer_combo_box = new gui::ComboBoxLayer(routing_board->layer_structure, p_board_frame->get_locale());
    add_combobox_items();
    add_table();
    auto* net_class_button_panel = new QWidget();
    auto* fl = new QHBoxLayout(net_class_button_panel);
    auto* add_class_button = new java::swing::JButton(resources.getString(QStringLiteral("add")));
    add_class_button->setToolTip(resources.getString(QStringLiteral("add_tooltip")));
    add_class_button->addActionListener(new gui::WindowNetClasses_AddNetClassListener(this));
    fl->addWidget(add_class_button);
    auto* remove_class_button = new java::swing::JButton(resources.getString(QStringLiteral("remove")));
    remove_class_button->setToolTip(resources.getString(QStringLiteral("remove_tooltip")));
    remove_class_button->addActionListener(new gui::WindowNetClasses_RemoveNetClassListener(this));
    fl->addWidget(remove_class_button);
    auto* assign_button = new java::swing::JButton(resources.getString(QStringLiteral("assign")));
    assign_button->setToolTip(resources.getString(QStringLiteral("assign_tooltip")));
    assign_button->addActionListener(new gui::WindowNetClasses_AssignClassesListener(this));
    fl->addWidget(assign_button);
    auto* select_button = new java::swing::JButton(resources.getString(QStringLiteral("select")));
    select_button->setToolTip(resources.getString(QStringLiteral("select_tooltip")));
    select_button->addActionListener(new gui::WindowNetClasses_SelectClassesListener(this));
    fl->addWidget(select_button);
    auto* contained_nets_button = new java::swing::JButton(resources.getString(QStringLiteral("show_nets")));
    contained_nets_button->setToolTip(resources.getString(QStringLiteral("show_nets_tooltip")));
    contained_nets_button->addActionListener(new gui::WindowNetClasses_ContainedNetsListener(this));
    fl->addWidget(contained_nets_button);
    auto* filter_incompletes_button = new java::swing::JButton(resources.getString(QStringLiteral("filter_incompletes")));
    filter_incompletes_button->setToolTip(resources.getString(QStringLiteral("filter_incompletes_tooltip")));
    filter_incompletes_button->addActionListener(new gui::WindowNetClasses_FilterIncompletesListener(this));
    fl->addWidget(filter_incompletes_button);
    lay->addWidget(net_class_button_panel);
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowNetClasses"));
    add(main_panel);
    pack();
}

WindowNetClasses::WindowNetClasses() {
    this->subwindows = new java::util::LinkedList<gui::BoardSubWindow*>();
}

void WindowNetClasses::refresh() {
    this->cl_class_combo_box->removeAllItems();
    this->via_rule_combo_box->removeAllItems();
    this->add_combobox_items();
    this->table_model->set_values();
    int32_t table_height = java::fr_num((this->TEXTFIELD_HEIGHT * this->table_model->getRowCount()));
    int32_t table_width = java::fr_num((this->TEXTFIELD_WIDTH * this->table_model->getColumnCount()));
    this->table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, table_height));
    this->pack();
    java::util::Iterator<gui::BoardSubWindow*>* it = java::narrow<java::util::Iterator<gui::BoardSubWindow*>*>(this->subwindows->iterator());
    while (it->hasNext()) {
            gui::BoardSubWindow* curr_subwindow = java::narrow<gui::BoardSubWindow*>(java::narrow<gui::BoardSubWindow*>(it->next()));
            if ((!java::fr_eq(curr_subwindow, nullptr))) {
                curr_subwindow->dispose();
            }
            it->remove();
        }
}

void WindowNetClasses::dispose() {
    for (auto* fr_fe_curr_subwindow : java::iterate(this->subwindows)) {
        gui::BoardSubWindow* curr_subwindow = java::narrow<gui::BoardSubWindow*>(fr_fe_curr_subwindow);
{
        if ((!java::fr_eq(curr_subwindow, nullptr))) {
            curr_subwindow->dispose();
        }
    }
    }
    gui::BoardSavableSubWindow::dispose();
}

void WindowNetClasses::add_table() {
    (java::fr_assign(this->table_model, new gui::WindowNetClasses_NetClassTableModel(this)));
    (java::fr_assign(this->table, new gui::WindowNetClasses_NetClassTable(this, this->table_model)));
    java::swing::JScrollPane* scroll_pane = java::narrow<java::swing::JScrollPane*>(new java::swing::JScrollPane(this->table));
    int32_t table_height = java::fr_num((this->TEXTFIELD_HEIGHT * this->table_model->getRowCount()));
    int32_t table_width = java::fr_num((this->TEXTFIELD_WIDTH * this->table_model->getColumnCount()));
    this->table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, table_height));
    this->center_panel = new java::swing::JPanel();
    auto* cl = new QVBoxLayout();
    this->center_panel->setLayout(cl);
    cl->setContentsMargins(0, 0, 0, 0);
    cl->addWidget(scroll_pane);
    if (board_frame->get_locale().getLanguage().compare(QStringLiteral("de"), Qt::CaseInsensitive) == 0) {
        auto* bug_label = new QLabel(QString::fromUtf8("Wegen eines Java-System-Bugs muss das Dezimalkomma in dieser Tabelle zur Zeit als Punkt eingegeben werden!"));
        cl->addWidget(bug_label);
    }
    auto* lay = qobject_cast<QVBoxLayout*>(this->main_panel->layout());
    if (lay)
        lay->insertWidget(0, this->center_panel);
    this->table->getColumnModel()->getColumn(gui::WindowNetClasses_ColumnName::CLEARANCE_CLASS->ordinal())->setCellEditor(new javax::swing::DefaultCellEditor(this->cl_class_combo_box));
    this->table->getColumnModel()->getColumn(gui::WindowNetClasses_ColumnName::VIA_RULE->ordinal())->setCellEditor(new javax::swing::DefaultCellEditor(this->via_rule_combo_box));
    this->table->getColumnModel()->getColumn(gui::WindowNetClasses_ColumnName::ON_LAYER->ordinal())->setCellEditor(new javax::swing::DefaultCellEditor(this->layer_combo_box));
}

void WindowNetClasses::add_combobox_items() {
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    for (int32_t i = 0; (java::fr_cmp(i, routing_board->rules->clearance_matrix->get_class_count()) < 0); ++i) {
        cl_class_combo_box->addItem(routing_board->rules->clearance_matrix->get_name(java::fr_num(i)));
    }
    for (auto* fr_fe_curr_rule : java::iterate(routing_board->rules->via_rules)) {
        rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(fr_fe_curr_rule);
{
        via_rule_combo_box->addItem(curr_rule->name);
    }
    }
}

void WindowNetClasses::adjust_table() {
    if (this->center_panel) {
        auto* lay = qobject_cast<QVBoxLayout*>(this->main_panel->layout());
        if (lay)
            lay->removeWidget(this->center_panel);
        this->center_panel->hide();
        this->center_panel->deleteLater();
        this->center_panel = nullptr;
    }
    this->add_table();
    this->pack();
    this->board_frame->refresh_windows();
}

WindowNetClasses_AddNetClassListener::WindowNetClasses_AddNetClassListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_AddNetClassListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    this$0->board_frame->board_panel->board_handling->get_routing_board()->rules->append_net_class(this$0->board_frame->get_locale());
    this$0->adjust_table();
}

WindowNetClasses_RemoveNetClassListener::WindowNetClasses_RemoveNetClassListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_RemoveNetClassListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    if ((java::fr_cmp(this$0->table_model->getRowCount(), 1) <= 0)) {
        this$0->board_frame->screen_messages->set_status_message(this$0->resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x31", 9)));
        return;
    }
    int32_t selected_row = java::fr_num(this$0->table->getSelectedRow());
    if ((java::fr_cmp(selected_row, 0) < 0)) {
        return;
    }
    java::lang::Object* net_class_name = java::narrow<java::lang::Object*>(this$0->table_model->getValueAt(java::fr_num(selected_row), java::fr_num(gui::WindowNetClasses_ColumnName::NAME->ordinal())));
    if (!java::is_string(net_class_name)) {
        return;
    }
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    rules::NetClass* net_rule = java::narrow<rules::NetClass*>(board_rules->net_classes->get(java::as_string(net_class_name)));
    for (int32_t i = 1; (java::fr_cmp(i, board_rules->nets->max_net_no()) < 0); ++i) {
        rules::Net* curr_net = java::narrow<rules::Net*>(board_rules->nets->get(i));
        if (java::fr_eq(curr_net->get_class(), net_rule)) {
            QString message = ((this$0->resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x32", 9)) + QString::fromUtf8("\x20", 1)) + curr_net->name);
            this$0->board_frame->screen_messages->set_status_message(message);
            return;
        }
    }
    if (board_rules->net_classes->remove(java::narrow<rules::NetClass*>(net_rule))) {
        this$0->adjust_table();
        QString message = ((((this$0->resources.getString(QString::fromUtf8("\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73", 9)) + QString::fromUtf8("\x20", 1)) + net_rule->get_name()) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x72\x65\x6d\x6f\x76\x65\x64", 7)));
        this$0->board_frame->screen_messages->set_status_message(message);
    }
}

WindowNetClasses_AssignClassesListener::WindowNetClasses_AssignClassesListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_AssignClassesListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_frame->assign_net_classes_window->setVisible(true);
}

WindowNetClasses_SelectClassesListener::WindowNetClasses_SelectClassesListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_SelectClassesListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    java::Array<int32_t> selected_rows = this$0->table->getSelectedRows();
    if ((java::fr_cmp(selected_rows.length, 0) <= 0)) {
        return;
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    java::Array<rules::NetClass*> selected_class_arr = java::Array<rules::NetClass*>(selected_rows.length);
    for (int32_t i = 0; (java::fr_cmp(i, selected_class_arr.length) < 0); ++i) {
        (java::fr_assign(selected_class_arr[i], routing_board->rules->net_classes->get(java::as_string(this$0->table->getValueAt(selected_rows[i], gui::WindowNetClasses_ColumnName::NAME->ordinal())))));
    }
    rules::Nets* nets = java::narrow<rules::Nets*>(routing_board->rules->nets);
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        bool item_matches = java::fr_num(false);
        for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
            rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(nets->get(curr_item->get_net_no(java::fr_num(i)))->get_class());
            if (java::fr_eq(curr_net_class, nullptr)) {
                continue;
            }
            for (int32_t j = 0; (java::fr_cmp(j, selected_class_arr.length) < 0); ++j) {
                if (java::fr_eq(curr_net_class, selected_class_arr[i])) {
                    (java::fr_assign(item_matches, true));
                    break;
                }
            }
            if (item_matches) {
                break;
            }
        }
        if (item_matches) {
            selected_items->add(curr_item);
        }
    }
    }
    this$0->board_frame->board_panel->board_handling->select_items(selected_items);
    this$0->board_frame->board_panel->board_handling->zoom_selection();
}

WindowNetClasses_FilterIncompletesListener::WindowNetClasses_FilterIncompletesListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_FilterIncompletesListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::Array<int32_t> selected_rows = this$0->table->getSelectedRows();
    if ((java::fr_cmp(selected_rows.length, 0) <= 0)) {
        return;
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(board_handling->get_routing_board()->rules);
    java::Array<rules::NetClass*> selected_class_arr = java::Array<rules::NetClass*>(selected_rows.length);
    for (int32_t i = 0; (java::fr_cmp(i, selected_class_arr.length) < 0); ++i) {
        (java::fr_assign(selected_class_arr[i], board_rules->net_classes->get(java::as_string(this$0->table->getValueAt(selected_rows[i], gui::WindowNetClasses_ColumnName::NAME->ordinal())))));
    }
    int32_t max_net_no = java::fr_num(board_rules->nets->max_net_no());
    for (int32_t i = 1; (java::fr_cmp(i, max_net_no) <= 0); ++i) {
        board_handling->set_incompletes_filter(java::fr_num(i), java::fr_num(true));
        rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(board_rules->nets->get(i)->get_class());
        for (int32_t j = 0; (java::fr_cmp(j, selected_class_arr.length) < 0); ++j) {
            if (java::fr_eq(curr_net_class, selected_class_arr[j])) {
                board_handling->set_incompletes_filter(java::fr_num(i), java::fr_num(false));
                break;
            }
        }
    }
    this$0->board_frame->board_panel->repaint();
}

WindowNetClasses_ContainedNetsListener::WindowNetClasses_ContainedNetsListener(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
}

void WindowNetClasses_ContainedNetsListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::Array<int32_t> selected_rows = this$0->table->getSelectedRows();
    if ((java::fr_cmp(selected_rows.length, 0) <= 0)) {
        return;
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(board_handling->get_routing_board()->rules);
    java::Array<rules::NetClass*> selected_class_arr = java::Array<rules::NetClass*>(selected_rows.length);
    for (int32_t i = 0; (java::fr_cmp(i, selected_class_arr.length) < 0); ++i) {
        (java::fr_assign(selected_class_arr[i], board_rules->net_classes->get(java::as_string(this$0->table->getValueAt(selected_rows[i], gui::WindowNetClasses_ColumnName::NAME->ordinal())))));
    }
    java::util::Collection<board::ObjectInfoPanel_Printable*>* contained_nets = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    int32_t max_net_no = java::fr_num(board_rules->nets->max_net_no());
    for (int32_t i = 1; (java::fr_cmp(i, max_net_no) <= 0); ++i) {
        rules::Net* curr_net = java::narrow<rules::Net*>(board_rules->nets->get(i));
        rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(curr_net->get_class());
        for (int32_t j = 0; (java::fr_cmp(j, selected_class_arr.length) < 0); ++j) {
            if (java::fr_eq(curr_net_class, selected_class_arr[j])) {
                contained_nets->add(curr_net);
                break;
            }
        }
    }
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(gui::WindowObjectInfo::display(this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6e\x74\x61\x69\x6e\x65\x64\x5f\x6e\x65\x74\x73", 14)), contained_nets, this$0->board_frame, coordinate_transform));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this$0->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this$0->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}

WindowNetClasses_NetClassTable::WindowNetClasses_NetClassTable(gui::WindowNetClasses* p_this$0, gui::WindowNetClasses_NetClassTableModel* p_table_model) : java::swing::JTable(p_table_model), this$0(p_this$0) {
    (java::fr_assign(this->column_tool_tips, java::Array<QString>(9)));
    (java::fr_assign(this->column_tool_tips[0], nullptr));
    (java::fr_assign(this->column_tool_tips[1], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x31", 17))));
    (java::fr_assign(this->column_tool_tips[2], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x32", 17))));
    (java::fr_assign(this->column_tool_tips[3], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x33", 17))));
    (java::fr_assign(this->column_tool_tips[4], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x34", 17))));
    (java::fr_assign(this->column_tool_tips[5], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x35", 17))));
    (java::fr_assign(this->column_tool_tips[6], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x36", 17))));
    (java::fr_assign(this->column_tool_tips[7], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x37", 17))));
    (java::fr_assign(this->column_tool_tips[8], this$0->resources.getString(QString::fromUtf8("\x63\x6f\x6c\x75\x6d\x6e\x5f\x74\x6f\x6f\x6c\x5f\x74\x69\x70\x5f\x38", 17))));
    this->setTableHeader(this->createDefaultTableHeader());
}

javax::swing::table::JTableHeader* WindowNetClasses_NetClassTable::createDefaultTableHeader() {
    auto* h = new javax::swing::table::JTableHeader();
    h->set_column_tool_tips(this->column_tool_tips);
    return h;
}

WindowNetClasses_NetClassTableModel::WindowNetClasses_NetClassTableModel(gui::WindowNetClasses* p_this$0) : this$0(p_this$0) {
    this->data = nullptr;
    this->column_names = nullptr;
    (java::fr_assign(this->column_names, java::Array<QString>(gui::WindowNetClasses_ColumnName::values()->length)));
    for (int32_t i = 0; (java::fr_cmp(i, column_names.length) < 0); ++i) {
        (java::fr_assign(this->column_names[i], this$0->resources.getString(gui::WindowNetClasses_ColumnName::values()[i]->toString())));
    }
    this->set_values();
}

void WindowNetClasses_NetClassTableModel::set_values() {
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    (java::fr_assign(this->data, java::Array<java::Array<java::lang::Object*>>(board_rules->net_classes->count())));
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>(gui::WindowNetClasses_ColumnName::values()->length)));
    }
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(board_rules->net_classes->get(i));
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::NAME->ordinal()], curr_net_class->get_name()));
        if ((!java::fr_eq(curr_net_class->get_via_rule(), nullptr))) {
            (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::VIA_RULE->ordinal()], curr_net_class->get_via_rule()->name));
        }
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::SHOVE_FIXED->ordinal()], (curr_net_class->is_shove_fixed() || !curr_net_class->get_pull_tight())));
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::CYCLES_WITH_AREAS->ordinal()], curr_net_class->get_ignore_cycles_with_areas()));
        double min_trace_length = java::fr_num(this$0->board_frame->board_panel->board_handling->coordinate_transform->board_to_user(curr_net_class->get_minimum_trace_length()));
        if ((java::fr_cmp(min_trace_length, 0) <= 0)) {
            (java::fr_assign(min_trace_length, 0));
        }
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::MIN_TRACE_LENGTH->ordinal()], static_cast<float>(min_trace_length)));
        double max_trace_length = java::fr_num(this$0->board_frame->board_panel->board_handling->coordinate_transform->board_to_user(curr_net_class->get_maximum_trace_length()));
        if ((java::fr_cmp(max_trace_length, 0) <= 0)) {
            (java::fr_assign(max_trace_length, -1));
        }
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::MAX_TRACE_LENGTH->ordinal()], static_cast<float>(max_trace_length)));
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::CLEARANCE_CLASS->ordinal()], board_rules->clearance_matrix->get_name(java::fr_num(curr_net_class->get_trace_clearance_class()))));
        gui::ComboBoxLayer_Layer* combo_layer = java::narrow<gui::ComboBoxLayer_Layer*>(this$0->layer_combo_box->get_selected_layer());
        this->set_trace_width_field(java::fr_num(i), java::narrow<gui::ComboBoxLayer_Layer*>(combo_layer));
        (java::fr_assign(this->data[i][gui::WindowNetClasses_ColumnName::ON_LAYER->ordinal()], combo_layer->name));
    }
}

void WindowNetClasses_NetClassTableModel::set_trace_width_field(int32_t p_rule_no, gui::ComboBoxLayer_Layer* p_layer) {
    java::lang::Float* trace_width = nullptr;
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(board_handling->get_routing_board()->rules);
    rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(board_rules->net_classes->get(p_rule_no));
    if (java::fr_eq(p_layer->index, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
        if (curr_net_class->trace_width_is_layer_dependent()) {
            (java::fr_assign(trace_width, static_cast<float>(-1)));
        } else {
            (java::fr_assign(trace_width, static_cast<float>(board_handling->coordinate_transform->board_to_user((2 * curr_net_class->get_trace_half_width(java::fr_num(0)))))));
        }
    } else     if (java::fr_eq(p_layer->index, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
        if (curr_net_class->trace_width_is_inner_layer_dependent()) {
            (java::fr_assign(trace_width, static_cast<float>(-1)));
        } else {
            int32_t first_inner_signal_layer_no = java::fr_num(1);
            board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(board_handling->get_routing_board()->layer_structure);
            while (!layer_structure->arr[first_inner_signal_layer_no]->is_signal) {
                    ++first_inner_signal_layer_no;
                }
            if ((java::fr_cmp(first_inner_signal_layer_no, (layer_structure->arr.length - 1)) < 0)) {
                (java::fr_assign(trace_width, static_cast<float>(board_handling->coordinate_transform->board_to_user((2 * curr_net_class->get_trace_half_width(java::fr_num(first_inner_signal_layer_no)))))));
            } else {
                (java::fr_assign(trace_width, static_cast<float>(0)));
            }
        }
    } else {
        (java::fr_assign(trace_width, static_cast<float>(board_handling->coordinate_transform->board_to_user((2 * curr_net_class->get_trace_half_width(java::fr_num(p_layer->index)))))));
    }
    (java::fr_assign(this->data[p_rule_no][gui::WindowNetClasses_ColumnName::TRACE_WIDTH->ordinal()], trace_width));
    this->fireTableCellUpdated(p_rule_no, gui::WindowNetClasses_ColumnName::TRACE_WIDTH->ordinal());
}

QString WindowNetClasses_NetClassTableModel::getColumnName(int32_t p_col) {
    return this->column_names[p_col];
}

int32_t WindowNetClasses_NetClassTableModel::getRowCount() {
    return java::fr_num(data.length);
}

int32_t WindowNetClasses_NetClassTableModel::getColumnCount() {
    return java::fr_num(column_names.length);
}

java::lang::Object* WindowNetClasses_NetClassTableModel::getValueAt(int32_t p_row, int32_t p_col) {
    return java::narrow<java::lang::Object*>(this->data[p_row][p_col]);
}

void WindowNetClasses_NetClassTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(routing_board->rules);
    java::lang::Object* net_class_name = java::narrow<java::lang::Object*>(this->getValueAt(java::fr_num(p_row), java::fr_num(gui::WindowNetClasses_ColumnName::NAME->ordinal())));
    if (!java::is_string(net_class_name)) {
        java::lang::System::out.println(QString::fromUtf8("\x45\x64\x69\x74\x4e\x65\x74\x52\x75\x4c\x65\x73\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return;
    }
    rules::NetClass* net_rule = java::narrow<rules::NetClass*>(board_rules->net_classes->get(java::as_string(net_class_name)));
    if (java::fr_eq(net_rule, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x45\x64\x69\x74\x4e\x65\x74\x52\x75\x4c\x65\x73\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x6e\x65\x74\x5f\x72\x75\x6c\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 49));
        return;
    }
    if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::NAME->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        if ((!java::fr_eq(board_rules->net_classes->get(new_name), nullptr))) {
            return;
        }
        net_rule->set_name(new_name);
        this$0->board_frame->via_window->refresh();
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::VIA_RULE->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        rules::ViaRule* new_via_rule = java::narrow<rules::ViaRule*>(board_rules->get_via_rule(new_name));
        if (java::fr_eq(new_via_rule, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x45\x64\x69\x74\x4e\x65\x74\x52\x75\x4c\x65\x73\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x76\x69\x61\x5f\x72\x75\x6c\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 49));
            return;
        }
        net_rule->set_via_rule(java::narrow<rules::ViaRule*>(new_via_rule));
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::SHOVE_FIXED->ordinal())) {
        if (!(java::narrow<java::lang::Boolean*>(p_value) != nullptr)) {
            return;
        }
        bool value = java::fr_num(java::narrow<java::lang::Boolean*>(p_value));
        net_rule->set_shove_fixed(java::fr_num(value));
        net_rule->set_pull_tight(java::fr_num(!value));
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::CYCLES_WITH_AREAS->ordinal())) {
        if (!(java::narrow<java::lang::Boolean*>(p_value) != nullptr)) {
            return;
        }
        bool value = java::fr_num(java::narrow<java::lang::Boolean*>(p_value));
        net_rule->set_ignore_cycles_with_areas(java::fr_num(value));
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::MIN_TRACE_LENGTH->ordinal())) {
        java::lang::Float* curr_value = java::lang::Float::valueOf(java::fr_num(0.f));
        if ((java::narrow<java::lang::Float*>(p_value) != nullptr)) {
            (java::fr_assign(curr_value, java::narrow<java::lang::Float*>(p_value)));
        } else         if (java::is_string(p_value)) {
            try {
            (java::fr_assign(curr_value, java::lang::Float::parseFloat(java::as_string(p_value))));
            } catch (java::lang::Exception* e) {
            (java::fr_assign(curr_value, 0.f));
            }
            (java::fr_assign(p_value, curr_value->toString()));
        }
        if ((java::fr_cmp(curr_value, 0) <= 0)) {
            (java::fr_assign(curr_value, static_cast<float>(0)));
            (java::fr_assign(p_value, curr_value));
        }
        double min_trace_length = java::fr_num(java::lang::Math::round(this$0->board_frame->board_panel->board_handling->coordinate_transform->user_to_board(curr_value)));
        net_rule->set_minimum_trace_length(java::fr_num(min_trace_length));
        this$0->board_frame->board_panel->board_handling->recalculate_length_violations();
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::MAX_TRACE_LENGTH->ordinal())) {
        java::lang::Float* curr_value = java::lang::Float::valueOf(java::fr_num(0.f));
        if ((java::narrow<java::lang::Float*>(p_value) != nullptr)) {
            (java::fr_assign(curr_value, java::narrow<java::lang::Float*>(p_value)));
        } else         if (java::is_string(p_value)) {
            try {
            (java::fr_assign(curr_value, java::lang::Float::parseFloat(java::as_string(p_value))));
            } catch (java::lang::Exception* e) {
            (java::fr_assign(curr_value, 0.f));
            }
            (java::fr_assign(p_value, curr_value->toString()));
        }
        if ((java::fr_cmp(curr_value, 0) <= 0)) {
            (java::fr_assign(curr_value, static_cast<float>(0)));
            (java::fr_assign(p_value, (java::fr_num(curr_value) - 1)));
        }
        double max_trace_length = java::fr_num(java::lang::Math::round(this$0->board_frame->board_panel->board_handling->coordinate_transform->user_to_board(curr_value)));
        net_rule->set_maximum_trace_length(java::fr_num(max_trace_length));
        this$0->board_frame->board_panel->board_handling->recalculate_length_violations();
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::CLEARANCE_CLASS->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        int32_t new_cl_class_index = java::fr_num(board_rules->clearance_matrix->get_no(new_name));
{
            if ((java::fr_cmp(new_cl_class_index, 0) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x45\x64\x69\x74\x4e\x65\x74\x52\x75\x4c\x65\x73\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 56));
                return;
            }
        }
        net_rule->set_trace_clearance_class(java::fr_num(new_cl_class_index));
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::TRACE_WIDTH->ordinal())) {
        java::lang::Float* curr_value = java::lang::Float::valueOf(java::fr_num(0.f));
        if ((java::narrow<java::lang::Float*>(p_value) != nullptr)) {
            (java::fr_assign(curr_value, java::narrow<java::lang::Float*>(p_value)));
        } else         if (java::is_string(p_value)) {
            try {
            (java::fr_assign(curr_value, java::lang::Float::parseFloat(java::as_string(p_value))));
            } catch (java::lang::Exception* e) {
            (java::fr_assign(curr_value, 0.f));
            }
        }
        if ((java::fr_cmp(curr_value, 0) < 0)) {
            return;
        }
        int32_t curr_half_width;
        bool is_active;
        if (java::fr_eq(curr_value, 0)) {
            (java::fr_assign(curr_half_width, 0));
            (java::fr_assign(is_active, false));
        } else {
            (java::fr_assign(curr_half_width, static_cast<int32_t>(java::lang::Math::round(this$0->board_frame->board_panel->board_handling->coordinate_transform->user_to_board((0.5 * java::fr_num(curr_value)))))));
            if ((java::fr_cmp(curr_half_width, 0) <= 0)) {
                return;
            }
            (java::fr_assign(is_active, true));
        }
        if (java::is_string(p_value)) {
            (java::fr_assign(p_value, curr_value->toString()));
        }
        int32_t layer_index = java::fr_num(this$0->layer_combo_box->get_selected_layer()->index);
        rules::NetClass* curr_net_class = java::narrow<rules::NetClass*>(board_rules->net_classes->get(p_row));
        if (java::fr_eq(layer_index, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
            curr_net_class->set_trace_half_width(java::fr_num(curr_half_width));
            curr_net_class->set_all_layers_active(java::fr_num(is_active));
        } else         if (java::fr_eq(layer_index, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
            curr_net_class->set_trace_half_width_on_inner(java::fr_num(curr_half_width));
            curr_net_class->set_all_inner_layers_active(java::fr_num(is_active));
        } else {
            curr_net_class->set_trace_half_width(java::fr_num(layer_index), java::fr_num(curr_half_width));
            curr_net_class->set_active_routing_layer(java::fr_num(layer_index), java::fr_num(is_active));
        }
    } else     if (java::fr_eq(p_col, gui::WindowNetClasses_ColumnName::ON_LAYER->ordinal())) {
        if (!(java::narrow<gui::ComboBoxLayer_Layer*>(p_value) != nullptr)) {
            return;
        }
        this->set_trace_width_field(java::fr_num(p_row), java::narrow<gui::ComboBoxLayer_Layer*>(java::narrow<gui::ComboBoxLayer_Layer*>(p_value)));
    }
    (java::fr_assign(this->data[p_row][p_col], p_value));
    this->fireTableCellUpdated(p_row, p_col);
}

bool WindowNetClasses_NetClassTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num(((java::fr_cmp(p_row, 0) > 0) || (java::fr_cmp(p_col, 0) > 0)));
}

java::lang::Class* WindowNetClasses_NetClassTableModel::getColumnClass(int32_t p_col) {
    java::lang::Object* curr_entry = java::narrow<java::lang::Object*>(this->getValueAt(java::fr_num(0), java::fr_num(p_col)));
    java::lang::Class* curr_class = java::narrow<java::lang::Class*>(curr_entry->getClass());
    if ((java::narrow<java::lang::Float*>(curr_entry) != nullptr)) {
        (java::fr_assign(curr_class, nullptr));
    }
    return java::narrow<java::lang::Class*>(curr_class);
}

WindowNetClasses_ColumnName::WindowNetClasses_ColumnName(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::NAME = new WindowNetClasses_ColumnName(QString::fromUtf8("NAME"), 0);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::VIA_RULE = new WindowNetClasses_ColumnName(QString::fromUtf8("VIA_RULE"), 1);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::CLEARANCE_CLASS = new WindowNetClasses_ColumnName(QString::fromUtf8("CLEARANCE_CLASS"), 2);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::TRACE_WIDTH = new WindowNetClasses_ColumnName(QString::fromUtf8("TRACE_WIDTH"), 3);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::ON_LAYER = new WindowNetClasses_ColumnName(QString::fromUtf8("ON_LAYER"), 4);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::SHOVE_FIXED = new WindowNetClasses_ColumnName(QString::fromUtf8("SHOVE_FIXED"), 5);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::CYCLES_WITH_AREAS = new WindowNetClasses_ColumnName(QString::fromUtf8("CYCLES_WITH_AREAS"), 6);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::MIN_TRACE_LENGTH = new WindowNetClasses_ColumnName(QString::fromUtf8("MIN_TRACE_LENGTH"), 7);

gui::WindowNetClasses_ColumnName* WindowNetClasses_ColumnName::MAX_TRACE_LENGTH = new WindowNetClasses_ColumnName(QString::fromUtf8("MAX_TRACE_LENGTH"), 8);

java::Array<gui::WindowNetClasses_ColumnName*> WindowNetClasses_ColumnName::values() {
    java::Array<gui::WindowNetClasses_ColumnName*> a(9);
    a[0] = NAME;
    a[1] = VIA_RULE;
    a[2] = CLEARANCE_CLASS;
    a[3] = TRACE_WIDTH;
    a[4] = ON_LAYER;
    a[5] = SHOVE_FIXED;
    a[6] = CYCLES_WITH_AREAS;
    a[7] = MIN_TRACE_LENGTH;
    a[8] = MAX_TRACE_LENGTH;
    return a;
}
}
