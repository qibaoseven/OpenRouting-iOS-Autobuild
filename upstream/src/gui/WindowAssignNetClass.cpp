#include "gui/WindowAssignNetClass.h"
#include "gui/fr_package.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/RoutingBoard.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/BoardRules.h"

namespace gui {
WindowAssignNetClass::WindowAssignNetClass(gui::BoardFrame* p_board_frame) {
    resources = bundle("gui.resources.WindowAssignNetClass", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("title")));
    board_frame = p_board_frame;
    main_panel = new java::swing::JPanel();
    auto* lay = new QVBoxLayout();
    main_panel->setLayout(lay);
    table_model = new gui::WindowAssignNetClass_AssignRuleTableModel(this);
    table = new gui::WindowAssignNetClass_AssignRuleTable(this, this->table_model);
    table->setSelectionMode(javax::swing::ListSelectionModel::SINGLE_SELECTION);
    scroll_pane = new java::swing::JScrollPane(this->table);
    int32_t table_height = TEXTFIELD_HEIGHT * java::lang::Math::min(this->table_model->getRowCount(), 20);
    int32_t table_width = TEXTFIELD_WIDTH * this->table_model->getColumnCount();
    table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, table_height));
    lay->addWidget(scroll_pane);
    add_net_class_combo_box();
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowNetClasses_AssignNetClass"));
    add(main_panel);
    pack();
}

void WindowAssignNetClass::add_net_class_combo_box() {
    (java::fr_assign(this->net_rule_combo_box, new java::swing::JComboBox()));
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    for (int32_t i = 0; (java::fr_cmp(i, routing_board->rules->net_classes->count()) < 0); ++i) {
        net_rule_combo_box->addItem(routing_board->rules->net_classes->get(i));
    }
    this->table->getColumnModel()->getColumn(1)->setCellEditor(new javax::swing::DefaultCellEditor(this->net_rule_combo_box));
}

void WindowAssignNetClass::refresh() {
    for (int32_t i = 0; (java::fr_cmp(i, table_model->getRowCount()) < 0); ++i) {
        table_model->setValueAt(java::narrow<rules::Net*>(table_model->getValueAt(java::fr_num(i), java::fr_num(0)))->get_class(), java::fr_num(i), java::fr_num(1));
    }
    this->add_net_class_combo_box();
}

WindowAssignNetClass_AssignRuleTable::WindowAssignNetClass_AssignRuleTable(gui::WindowAssignNetClass* p_this$0, gui::WindowAssignNetClass_AssignRuleTableModel* p_table_model) : java::swing::JTable(p_table_model), this$0(p_this$0) {
    this->column_tool_tips = {this$0->resources.getString(QStringLiteral("net_name_tooltip")), this$0->resources.getString(QStringLiteral("class_name_tooltip"))};
    this->setTableHeader(this->createDefaultTableHeader());
}

WindowAssignNetClass_AssignRuleTable::WindowAssignNetClass_AssignRuleTable() {
    this->column_tool_tips = {};
}

javax::swing::table::JTableHeader* WindowAssignNetClass_AssignRuleTable::createDefaultTableHeader() {
    auto* h = new javax::swing::table::JTableHeader();
    h->set_column_tool_tips(this->column_tool_tips);
    return h;
}

WindowAssignNetClass_AssignRuleTableModel::WindowAssignNetClass_AssignRuleTableModel(gui::WindowAssignNetClass* p_this$0) : this$0(p_this$0) {
    this->data = nullptr;
    this->column_names = nullptr;
    (java::fr_assign(this->column_names, java::Array<QString>(2)));
    (java::fr_assign(this->column_names[0], this$0->resources.getString(QString::fromUtf8("\x6e\x65\x74\x5f\x6e\x61\x6d\x65", 8))));
    (java::fr_assign(this->column_names[1], this$0->resources.getString(QString::fromUtf8("\x63\x6c\x61\x73\x73\x5f\x6e\x61\x6d\x65", 10))));
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    (java::fr_assign(this->data, java::Array<java::Array<java::lang::Object*>>(board_rules->nets->max_net_no())));
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>(column_names.length)));
    }
    this->set_values();
}

void WindowAssignNetClass_AssignRuleTableModel::set_values() {
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    java::Array<rules::Net*> sorted_arr = java::Array<rules::Net*>(this->getRowCount());
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        (java::fr_assign(sorted_arr[i], board_rules->nets->get((i + 1))));
    }
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        (java::fr_assign(this->data[i][0], sorted_arr[i]));
        (java::fr_assign(this->data[i][1], sorted_arr[i]->get_class()));
    }
}

QString WindowAssignNetClass_AssignRuleTableModel::getColumnName(int32_t p_col) {
    return this->column_names[p_col];
}

int32_t WindowAssignNetClass_AssignRuleTableModel::getRowCount() {
    return java::fr_num(data.length);
}

int32_t WindowAssignNetClass_AssignRuleTableModel::getColumnCount() {
    return java::fr_num(column_names.length);
}

java::lang::Object* WindowAssignNetClass_AssignRuleTableModel::getValueAt(int32_t p_row, int32_t p_col) {
    return java::narrow<java::lang::Object*>(this->data[p_row][p_col]);
}

bool WindowAssignNetClass_AssignRuleTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num((java::fr_cmp(p_col, 0) > 0));
}

void WindowAssignNetClass_AssignRuleTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    if (((!java::fr_eq(p_col, 1)) || !(java::narrow<rules::NetClass*>(p_value) != nullptr))) {
        return;
    }
    java::lang::Object* first_row_object = java::narrow<java::lang::Object*>(this->getValueAt(java::fr_num(p_row), java::fr_num(0)));
    if (!(java::narrow<rules::Net*>(first_row_object) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x41\x73\x73\x69\x67\x6e\x4e\x65\x74\x52\x75\x4c\x65\x73\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x4e\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 45));
        return;
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(java::narrow<rules::Net*>(first_row_object));
    rules::NetClass* curr_net_rule = java::narrow<rules::NetClass*>(java::narrow<rules::NetClass*>(p_value));
    curr_net->set_class(java::narrow<rules::NetClass*>(curr_net_rule));
    (java::fr_assign(this->data[p_row][p_col], p_value));
    this->fireTableCellUpdated(p_row, p_col);
}
}
