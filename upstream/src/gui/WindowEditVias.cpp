#include "gui/WindowEditVias.h"
#include "gui/fr_package.h"
#include "rules/ViaInfo.h"
#include "rules/ViaInfos.h"
#include "rules/BoardRules.h"
#include "board/RoutingBoard.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfos.h"
#include "rules/ViaInfo.h"
#include "rules/BoardRules.h"
#include "library/Padstack.h"

namespace gui {
WindowEditVias::WindowEditVias(gui::BoardFrame* p_board_frame) {
    resources = bundle("gui.resources.WindowEditVias", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("title")));
    board_frame = p_board_frame;
    main_panel = new java::swing::JPanel();
    auto* lay = new QVBoxLayout();
    main_panel->setLayout(lay);
    cl_class_combo_box = new java::swing::JComboBox();
    padstack_combo_box = new java::swing::JComboBox();
    add_combobox_items();
    add_table();
    auto* via_info_button_panel = new QWidget();
    auto* fl = new QHBoxLayout(via_info_button_panel);
    auto* add_via_button = new java::swing::JButton(resources.getString(QStringLiteral("add")));
    add_via_button->setToolTip(resources.getString(QStringLiteral("add_tooltip")));
    add_via_button->addActionListener(new gui::WindowEditVias_AddViaListener(this));
    fl->addWidget(add_via_button);
    auto* remove_via_button = new java::swing::JButton(resources.getString(QStringLiteral("remove")));
    remove_via_button->setToolTip(resources.getString(QStringLiteral("remove_tooltip")));
    remove_via_button->addActionListener(new gui::WindowEditVias_RemoveViaListener(this));
    fl->addWidget(remove_via_button);
    lay->addWidget(via_info_button_panel);
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowVia_EditVia"));
    add(main_panel);
    pack();
}

void WindowEditVias::refresh() {
    this->padstack_combo_box->removeAllItems();
    this->cl_class_combo_box->removeAllItems();
    this->add_combobox_items();
    this->table_model->set_values();
}

void WindowEditVias::add_table() {
    (java::fr_assign(this->table_model, new gui::WindowEditVias_ViaTableModel(this)));
    (java::fr_assign(this->table, new java::swing::JTable(this->table_model)));
    (java::fr_assign(this->scroll_pane, new java::swing::JScrollPane(this->table)));
    int32_t table_height = java::fr_num((this->TEXTFIELD_HEIGHT * this->table_model->getRowCount()));
    int32_t table_width = java::fr_num((this->TEXTFIELD_WIDTH * this->table_model->getColumnCount()));
    this->table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, table_height));
    this->table->setSelectionMode(javax::swing::ListSelectionModel::SINGLE_SELECTION);
    auto* lay = qobject_cast<QVBoxLayout*>(this->main_panel->layout());
    if (lay)
        lay->insertWidget(0, this->scroll_pane);
    this->table->getColumnModel()->getColumn(gui::WindowEditVias_ColumnName::CLEARANCE_CLASS->ordinal())->setCellEditor(new javax::swing::DefaultCellEditor(this->cl_class_combo_box));
    this->table->getColumnModel()->getColumn(gui::WindowEditVias_ColumnName::PADSTACK->ordinal())->setCellEditor(new javax::swing::DefaultCellEditor(this->padstack_combo_box));
}

void WindowEditVias::add_combobox_items() {
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    for (int32_t i = 0; (java::fr_cmp(i, routing_board->rules->clearance_matrix->get_class_count()) < 0); ++i) {
        cl_class_combo_box->addItem(routing_board->rules->clearance_matrix->get_name(java::fr_num(i)));
    }
    for (int32_t i = 0; (java::fr_cmp(i, routing_board->library->via_padstack_count()) < 0); ++i) {
        padstack_combo_box->addItem(routing_board->library->get_via_padstack(i)->name);
    }
}

void WindowEditVias::adjust_table() {
    if (this->scroll_pane) {
        auto* lay = qobject_cast<QVBoxLayout*>(this->main_panel->layout());
        if (lay)
            lay->removeWidget(this->scroll_pane);
        this->scroll_pane->hide();
        this->scroll_pane->deleteLater();
        this->scroll_pane = nullptr;
    }
    this->add_table();
    this->pack();
    this->board_frame->refresh_windows();
}

WindowEditVias_AddViaListener::WindowEditVias_AddViaListener(gui::WindowEditVias* p_this$0) : this$0(p_this$0) {
}

void WindowEditVias_AddViaListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    rules::ViaInfos* via_infos = java::narrow<rules::ViaInfos*>(routing_board->rules->via_infos);
    java::lang::Integer* no = java::lang::Integer::valueOf(java::fr_num(1));
    QString new_name = nullptr;
    QString name_start = this$0->resources.getString(QString::fromUtf8("\x6e\x65\x77\x5f\x76\x69\x61", 7));
    for (; ; ) {
        (java::fr_assign(new_name, (name_start + no->toString())));
        if (!via_infos->name_exists(new_name)) {
            break;
        }
        ++no;
    }
    rules::NetClass* default_net_class = java::narrow<rules::NetClass*>(routing_board->rules->get_default_net_class());
    rules::ViaInfo* new_via = java::narrow<rules::ViaInfo*>(new rules::ViaInfo(new_name, routing_board->library->get_via_padstack(0), default_net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA)), false, routing_board->rules));
    via_infos->add(java::narrow<rules::ViaInfo*>(new_via));
    this$0->adjust_table();
}

WindowEditVias_RemoveViaListener::WindowEditVias_RemoveViaListener(gui::WindowEditVias* p_this$0) : this$0(p_this$0) {
}

void WindowEditVias_RemoveViaListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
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
    java::lang::Object* via_name = java::narrow<java::lang::Object*>(this$0->table_model->getValueAt(java::fr_num(selected_row), java::fr_num(gui::WindowEditVias_ColumnName::NAME->ordinal())));
    if (!java::is_string(via_name)) {
        return;
    }
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    rules::ViaInfo* via_info = java::narrow<rules::ViaInfo*>(board_rules->via_infos->get(java::as_string(via_name)));
    for (auto* fr_fe_curr_rule : java::iterate(board_rules->via_rules)) {
        rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(fr_fe_curr_rule);
{
        if (curr_rule->contains(java::narrow<rules::ViaInfo*>(via_info))) {
            QString message = ((this$0->resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x32", 9)) + QString::fromUtf8("\x20", 1)) + curr_rule->name);
            this$0->board_frame->screen_messages->set_status_message(message);
            return;
        }
    }
    }
    if (board_rules->via_infos->remove(java::narrow<rules::ViaInfo*>(via_info))) {
        this$0->adjust_table();
        QString message = ((((this$0->resources.getString(QString::fromUtf8("\x76\x69\x61", 3)) + QString::fromUtf8("\x76\x69\x61\x20", 4)) + via_info->get_name()) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x72\x65\x6d\x6f\x76\x65\x64", 7)));
        this$0->board_frame->screen_messages->set_status_message(message);
    }
}

WindowEditVias_ViaTableModel::WindowEditVias_ViaTableModel(gui::WindowEditVias* p_this$0) : this$0(p_this$0) {
    this->data = nullptr;
    this->column_names = nullptr;
    (java::fr_assign(this->column_names, java::Array<QString>(gui::WindowEditVias_ColumnName::values()->length)));
    for (int32_t i = 0; (java::fr_cmp(i, column_names.length) < 0); ++i) {
        (java::fr_assign(this->column_names[i], this$0->resources.getString(gui::WindowEditVias_ColumnName::values()[i]->toString())));
    }
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    (java::fr_assign(this->data, java::Array<java::Array<java::lang::Object*>>(board_rules->via_infos->count())));
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>(gui::WindowEditVias_ColumnName::values()->length)));
    }
    this->set_values();
}

void WindowEditVias_ViaTableModel::set_values() {
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    for (int32_t i = 0; (java::fr_cmp(i, data.length) < 0); ++i) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(board_rules->via_infos->get(i));
        (java::fr_assign(this->data[i][gui::WindowEditVias_ColumnName::NAME->ordinal()], curr_via->get_name()));
        (java::fr_assign(this->data[i][gui::WindowEditVias_ColumnName::PADSTACK->ordinal()], curr_via->get_padstack()->name));
        (java::fr_assign(this->data[i][gui::WindowEditVias_ColumnName::CLEARANCE_CLASS->ordinal()], board_rules->clearance_matrix->get_name(java::fr_num(curr_via->get_clearance_class()))));
        (java::fr_assign(this->data[i][gui::WindowEditVias_ColumnName::ATTACH_SMD->ordinal()], curr_via->attach_smd_allowed()));
    }
}

QString WindowEditVias_ViaTableModel::getColumnName(int32_t p_col) {
    return this->column_names[p_col];
}

int32_t WindowEditVias_ViaTableModel::getRowCount() {
    return java::fr_num(data.length);
}

int32_t WindowEditVias_ViaTableModel::getColumnCount() {
    return java::fr_num(column_names.length);
}

java::lang::Object* WindowEditVias_ViaTableModel::getValueAt(int32_t p_row, int32_t p_col) {
    return java::narrow<java::lang::Object*>(this->data[p_row][p_col]);
}

void WindowEditVias_ViaTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(routing_board->rules);
    java::lang::Object* via_name = java::narrow<java::lang::Object*>(this->getValueAt(java::fr_num(p_row), java::fr_num(gui::WindowEditVias_ColumnName::NAME->ordinal())));
    if (!java::is_string(via_name)) {
        java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return;
    }
    rules::ViaInfo* via_info = java::narrow<rules::ViaInfo*>(board_rules->via_infos->get(java::as_string(via_name)));
    if (java::fr_eq(via_info, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x76\x69\x61\x5f\x69\x6e\x66\x6f\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 40));
        return;
    }
    if (java::fr_eq(p_col, gui::WindowEditVias_ColumnName::NAME->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        if (board_rules->via_infos->name_exists(new_name)) {
            return;
        }
        via_info->set_name(new_name);
        this$0->board_frame->via_window->refresh();
    } else     if (java::fr_eq(p_col, gui::WindowEditVias_ColumnName::PADSTACK->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        library::Padstack* new_padstack = java::narrow<library::Padstack*>(routing_board->library->get_via_padstack(new_name));
        if (java::fr_eq(new_padstack, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x76\x69\x61\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 44));
            return;
        }
        via_info->set_padstack(java::narrow<library::Padstack*>(new_padstack));
    } else     if (java::fr_eq(p_col, gui::WindowEditVias_ColumnName::CLEARANCE_CLASS->ordinal())) {
        if (!java::is_string(p_value)) {
            return;
        }
        QString new_name = java::as_string(p_value);
        int32_t new_cl_class_index = java::fr_num(board_rules->clearance_matrix->get_no(new_name));
{
            if ((java::fr_cmp(new_cl_class_index, 0) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
                return;
            }
        }
        via_info->set_clearance_class(java::fr_num(new_cl_class_index));
    } else     if (java::fr_eq(p_col, gui::WindowEditVias_ColumnName::ATTACH_SMD->ordinal())) {
        if (!(java::narrow<java::lang::Boolean*>(p_value) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x56\x69\x6e\x64\x6f\x77\x2e\x73\x65\x74\x56\x61\x6c\x75\x65\x41\x74\x3a\x20\x42\x6f\x6f\x6c\x65\x61\x6e\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return;
        }
        java::lang::Boolean* attach_smd = java::lang::Boolean::valueOf(java::fr_num(java::narrow<java::lang::Boolean*>(p_value)));
        via_info->set_attach_smd_allowed(java::fr_num(attach_smd));
    }
    (java::fr_assign(this->data[p_row][p_col], p_value));
    this->fireTableCellUpdated(p_row, p_col);
}

bool WindowEditVias_ViaTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num(true);
}

java::lang::Class* WindowEditVias_ViaTableModel::getColumnClass(int32_t p_col) {
    return java::narrow<java::lang::Class*>(this->getValueAt(java::fr_num(0), java::fr_num(p_col))->getClass());
}

WindowEditVias_ColumnName::WindowEditVias_ColumnName(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

gui::WindowEditVias_ColumnName* WindowEditVias_ColumnName::NAME = new WindowEditVias_ColumnName(QString::fromUtf8("NAME"), 0);

gui::WindowEditVias_ColumnName* WindowEditVias_ColumnName::PADSTACK = new WindowEditVias_ColumnName(QString::fromUtf8("PADSTACK"), 1);

gui::WindowEditVias_ColumnName* WindowEditVias_ColumnName::CLEARANCE_CLASS = new WindowEditVias_ColumnName(QString::fromUtf8("CLEARANCE_CLASS"), 2);

gui::WindowEditVias_ColumnName* WindowEditVias_ColumnName::ATTACH_SMD = new WindowEditVias_ColumnName(QString::fromUtf8("ATTACH_SMD"), 3);

java::Array<gui::WindowEditVias_ColumnName*> WindowEditVias_ColumnName::values() {
    java::Array<gui::WindowEditVias_ColumnName*> a(4);
    a[0] = NAME;
    a[1] = PADSTACK;
    a[2] = CLEARANCE_CLASS;
    a[3] = ATTACH_SMD;
    return a;
}
}
