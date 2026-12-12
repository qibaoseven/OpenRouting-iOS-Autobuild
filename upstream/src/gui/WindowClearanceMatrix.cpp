#include "gui/WindowClearanceMatrix.h"
#include "gui/fr_package.h"
#include "rules/ClearanceMatrix.h"
#include "datastructures/UndoableObjects.h"
#include "board/BasicBoard.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "rules/ClearanceMatrix.h"
#include "datastructures/UndoableObjects.h"
#include "interactive/BoardHandling.h"

namespace gui {
java::Array<QString> WindowClearanceMatrix::reserved_name_chars({QString::fromUtf8("\x28", 1), QString::fromUtf8("\x29", 1), QString::fromUtf8("\x20", 1), QString::fromUtf8("\x5f", 1)});

WindowClearanceMatrix::WindowClearanceMatrix(gui::BoardFrame* p_board_frame) {
    board_frame = p_board_frame;
    resources = bundle("gui.resources.WindowClearanceMatrix", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("title")));
    main_panel = new java::swing::JPanel();
    auto* lay = new QVBoxLayout();
    main_panel->setLayout(lay);
    lay->setContentsMargins(20, 20, 20, 20);
    auto* north_panel = new QWidget();
    auto* nl = new QHBoxLayout(north_panel);
    auto* layer_label = new QLabel(resources.getString(QStringLiteral("layer")) + QLatin1Char(' '));
    layer_label->setToolTip(resources.getString(QStringLiteral("layer_tooltip")));
    nl->addWidget(layer_label);
    interactive::BoardHandling* board_handling = board_frame->board_panel->board_handling;
    layer_combo_box = new gui::ComboBoxLayer(board_handling->get_routing_board()->layer_structure, p_board_frame->get_locale());
    nl->addWidget(layer_combo_box);
    layer_combo_box->addActionListener(new gui::WindowClearanceMatrix_ComboBoxListener(this));
    lay->addWidget(north_panel);
    center_panel = add_clearance_table(p_board_frame);
    lay->addWidget(center_panel);
    auto* south_panel = new QWidget();
    auto* sl = new QHBoxLayout(south_panel);
    auto* add_class_button = new java::swing::JButton(resources.getString(QStringLiteral("add_class")));
    add_class_button->setToolTip(resources.getString(QStringLiteral("add_class_tooltip")));
    add_class_button->addActionListener(new gui::WindowClearanceMatrix_AddClassListener(this));
    sl->addWidget(add_class_button);
    sl->addStretch();
    auto* prune_button = new java::swing::JButton(resources.getString(QStringLiteral("prune")));
    prune_button->setToolTip(resources.getString(QStringLiteral("prune_tooltip")));
    prune_button->addActionListener(new gui::WindowClearanceMatrix_PruneListener(this));
    sl->addWidget(prune_button);
    lay->addWidget(south_panel);
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowClearanceMatrix"));
    add(main_panel);
    pack();
}

void WindowClearanceMatrix::refresh() {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    if ((!java::fr_eq(this->clearance_table_model->getRowCount(), routing_board->rules->clearance_matrix->get_class_count()))) {
        this->adjust_clearance_table();
    }
    this->clearance_table_model->set_values(java::fr_num(this->layer_combo_box->get_selected_layer()->index));
    this->repaint();
}

java::swing::JPanel* WindowClearanceMatrix::add_clearance_table(gui::BoardFrame* p_board_frame) {
    (java::fr_assign(this->clearance_table_model, new gui::WindowClearanceMatrix_ClearanceTableModel(this, p_board_frame->board_panel->board_handling)));
    (java::fr_assign(this->clearance_table, new java::swing::JTable(this->clearance_table_model)));
    int32_t textfield_height = java::fr_num(16);
    int32_t textfield_width = java::fr_num(java::lang::Math::max((6 * this->max_name_length()), 100));
    int32_t table_height = java::fr_num((textfield_height * this->clearance_table_model->getRowCount()));
    int32_t table_width = java::fr_num((textfield_width * this->clearance_table_model->getColumnCount()));
    this->clearance_table->setPreferredSize(java::awt::Dimension(table_width, table_height));
    this->clearance_table->setAutoResizeMode(javax::swing::JTable::AUTO_RESIZE_OFF);
    java::swing::JScrollPane* scroll_pane = new java::swing::JScrollPane(this->clearance_table);
    int32_t scroll_bar_width = 20;
    int32_t scroll_pane_height = (textfield_height * this->clearance_table_model->getRowCount()) + scroll_bar_width;
    int32_t scroll_pane_width = java::lang::Math::min((table_width + scroll_bar_width), 1200);
    scroll_pane->setPreferredSize(java::awt::Dimension(scroll_pane_width, scroll_pane_height));
    java::awt::Color header_background_color = java::awt::Color(220, 220, 255);
    javax::swing::table::JTableHeader* table_header = this->clearance_table->getTableHeader();
    table_header->setBackground(header_background_color);
    javax::swing::table::TableColumn* first_column = this->clearance_table->getColumnModel()->getColumn(0);
    javax::swing::table::DefaultTableCellRenderer* first_colunn_renderer = new javax::swing::table::DefaultTableCellRenderer();
    first_colunn_renderer->setBackground(header_background_color);
    first_column->setCellRenderer(first_colunn_renderer);
    java::swing::JPanel* result = new java::swing::JPanel();
    auto* rl = new QVBoxLayout();
    result->setLayout(rl);
    rl->setContentsMargins(0, 0, 0, 0);
    rl->addWidget(scroll_pane);
    if (p_board_frame->get_locale().getLanguage().compare(QStringLiteral("de"), Qt::CaseInsensitive) == 0) {
        auto* bug_label = new QLabel(QString::fromUtf8("Wegen eines Java-System-Bugs muss das Dezimalkomma in dieser Tabelle als Punkt eingegeben werden!"));
        rl->addWidget(bug_label);
    }
    return result;
}

void WindowClearanceMatrix::add_class() {
    if (board_frame != nullptr && board_frame->routing_blocks_gui())
        return;
    QString new_name = nullptr;
    for (; ; ) {
        new_name = input_text_dialog(this, resources.getString(QStringLiteral("new_name")));
        if (new_name.isEmpty()) {
            return;
        }
        (java::fr_assign(new_name, new_name.trimmed()));
        if (this->is_legal_class_name(new_name)) {
            break;
        }
    }
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(routing_board->rules->clearance_matrix);
    bool name_exists = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, clearance_matrix->get_class_count()) < 0); ++i) {
        if (((new_name) == (clearance_matrix->get_name(java::fr_num(i))))) {
            (java::fr_assign(name_exists, true));
            break;
        }
    }
    if (name_exists) {
        return;
    }
    clearance_matrix->append_class(new_name);
    if (java::fr_eq(routing_board->get_test_level(), board::TestLevel::RELEASE_VERSION)) {
        routing_board->search_tree_manager->set_clearance_compensation_used(java::fr_num(false));
    }
    this->adjust_clearance_table();
}

void WindowClearanceMatrix::prune_clearance_matrix() {
    if (board_frame != nullptr && board_frame->routing_blocks_gui())
        return;
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(routing_board->rules->clearance_matrix);
    for (int32_t i = (clearance_matrix->get_class_count() - 1); (java::fr_cmp(i, 2) >= 0); --i) {
        for (int32_t j = (clearance_matrix->get_class_count() - 1); (java::fr_cmp(j, 0) >= 0); --j) {
            if (java::fr_eq(i, j)) {
                continue;
            }
            if (clearance_matrix->is_equal(java::fr_num(i), java::fr_num(j))) {
                QString message = ((resources.getString(QString::fromUtf8("\x63\x6f\x6e\x66\x69\x72\x6d\x5f\x72\x65\x6d\x6f\x76\x65", 14)) + QString::fromUtf8("\x20", 1)) + clearance_matrix->get_name(java::fr_num(i)));
                if (confirm_yes_no_headless(this, message) == QMessageBox::Yes) {
                    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
                    routing_board->rules->change_clearance_class_no(java::fr_num(i), java::fr_num(j), board_items);
                    if (!routing_board->rules->remove_clearance_class(java::fr_num(i), board_items)) {
                        java::lang::System::out.println(QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x43\x6c\x65\x61\x72\x61\x6e\x63\x65\x4d\x61\x74\x72\x69\x78\x2e\x70\x72\x75\x6e\x65\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x6d\x61\x74\x72\x69\x78\x20\x65\x72\x72\x6f\x72\x20\x72\x65\x6d\x6f\x76\x69\x6e\x67\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73", 75));
                        return;
                    }
                    routing_board->search_tree_manager->clearance_class_removed(java::fr_num(i));
                    this->adjust_clearance_table();
                }
                break;
            }
        }
    }
}

void WindowClearanceMatrix::adjust_clearance_table() {
    auto* lay = qobject_cast<QVBoxLayout*>(this->main_panel->layout());
    if (lay && this->center_panel) {
        lay->removeWidget(this->center_panel);
        this->center_panel->hide();
        this->center_panel->deleteLater();
    }
    this->center_panel = this->add_clearance_table(this->board_frame);
    if (lay)
        lay->insertWidget(1, this->center_panel);
    this->pack();
    this->board_frame->refresh_windows();
}

bool WindowClearanceMatrix::is_legal_class_name(QString p_string) {
    if (((p_string) == (QString()))) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, reserved_name_chars.length) < 0); ++i) {
        if (p_string.contains(this->reserved_name_chars[i])) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

int32_t WindowClearanceMatrix::max_name_length() {
    int32_t result = java::fr_num(1);
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(this->board_frame->board_panel->board_handling->get_routing_board()->rules->clearance_matrix);
    for (int32_t i = 0; (java::fr_cmp(i, clearance_matrix->get_class_count()) < 0); ++i) {
        (java::fr_assign(result, java::lang::Math::max(result, static_cast<int32_t>(clearance_matrix->get_name(java::fr_num(i)).length()))));
    }
    return java::fr_num(result);
}

WindowClearanceMatrix_ComboBoxListener::WindowClearanceMatrix_ComboBoxListener(gui::WindowClearanceMatrix* p_this$0) : this$0(p_this$0) {
}

void WindowClearanceMatrix_ComboBoxListener::actionPerformed(java::awt::event::ActionEvent evt) {
    this$0->refresh();
}

WindowClearanceMatrix_AddClassListener::WindowClearanceMatrix_AddClassListener(gui::WindowClearanceMatrix* p_this$0) : this$0(p_this$0) {
}

void WindowClearanceMatrix_AddClassListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->add_class();
}

WindowClearanceMatrix_PruneListener::WindowClearanceMatrix_PruneListener(gui::WindowClearanceMatrix* p_this$0) : this$0(p_this$0) {
}

void WindowClearanceMatrix_PruneListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->prune_clearance_matrix();
}

WindowClearanceMatrix_ClearanceTableModel::WindowClearanceMatrix_ClearanceTableModel(gui::WindowClearanceMatrix* p_this$0, interactive::BoardHandling* p_board_handling) : this$0(p_this$0) {
    this->data = nullptr;
    this->column_names = nullptr;
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(p_board_handling->get_routing_board()->rules->clearance_matrix);
    (java::fr_assign(this->column_names, java::Array<QString>((clearance_matrix->get_class_count() + 1))));
    (java::fr_assign(this->column_names[0], this$0->resources.getString(QString::fromUtf8("\x63\x6c\x61\x73\x73", 5))));
    (java::fr_assign(this->data, java::Array<java::Array<java::lang::Object*>>(clearance_matrix->get_class_count())));
    for (int32_t i = 0; (java::fr_cmp(i, clearance_matrix->get_class_count()) < 0); ++i) {
        (java::fr_assign(this->column_names[(i + 1)], clearance_matrix->get_name(java::fr_num(i))));
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>((clearance_matrix->get_class_count() + 1))));
        (java::fr_assign(this->data[i][0], clearance_matrix->get_name(java::fr_num(i))));
    }
    this->set_values(java::fr_num(0));
}

WindowClearanceMatrix_ClearanceTableModel::WindowClearanceMatrix_ClearanceTableModel() {
    this->data = nullptr;
    this->column_names = nullptr;
}

QString WindowClearanceMatrix_ClearanceTableModel::getColumnName(int32_t p_col) {
    return this->column_names[p_col];
}

int32_t WindowClearanceMatrix_ClearanceTableModel::getRowCount() {
    return java::fr_num(data.length);
}

int32_t WindowClearanceMatrix_ClearanceTableModel::getColumnCount() {
    return java::fr_num(column_names.length);
}

java::lang::Object* WindowClearanceMatrix_ClearanceTableModel::getValueAt(int32_t p_row, int32_t p_col) {
    return java::narrow<java::lang::Object*>(this->data[p_row][p_col]);
}

void WindowClearanceMatrix_ClearanceTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    Number* number_value = nullptr;
    if ((java::narrow<Number*>(p_value) != nullptr)) {
        (java::fr_assign(number_value, java::narrow<Number*>(p_value)));
    } else {
        if (!java::is_string(p_value)) {
            return;
        }
        try {
        (java::fr_assign(number_value, java::lang::Float::parseFloat(java::as_string(p_value))));
        } catch (java::lang::Exception* e) {
        return;
        }
    }
    int32_t curr_row = java::fr_num(p_row);
    int32_t curr_column = java::fr_num((p_col - 1));
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    datastructures::UndoableObjects* item_list = java::narrow<datastructures::UndoableObjects*>(board_handling->get_routing_board()->item_list);
    bool items_already_assigned_row = java::fr_num(false);
    bool items_already_assigned_column = java::fr_num(false);
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(item_list->start_read_object());
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        int32_t curr_item_class_no = java::fr_num(curr_item->clearance_class_no());
        if (java::fr_eq(curr_item_class_no, curr_row)) {
            (java::fr_assign(items_already_assigned_row, true));
        }
        if (java::fr_eq(curr_item_class_no, curr_column)) {
            (java::fr_assign(items_already_assigned_column, true));
        }
    }
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(board_handling->get_routing_board()->rules->clearance_matrix);
    bool items_already_assigned = java::fr_num((items_already_assigned_row && items_already_assigned_column));
    if (items_already_assigned) {
        QString message = (this$0->resources.getString(QString::fromUtf8("\x61\x6c\x72\x65\x61\x64\x79\x5f\x61\x73\x73\x69\x67\x6e\x65\x64", 16)) + QString::fromUtf8("\x20", 1));
        if (java::fr_eq(curr_row, curr_column)) {
            (message += ((this$0->resources.getString(QString::fromUtf8("\x74\x68\x65\x5f\x63\x6c\x61\x73\x73", 9)) + QString::fromUtf8("\x20", 1)) + clearance_matrix->get_name(java::fr_num(curr_row))));
        } else {
            (message += ((((((this$0->resources.getString(QString::fromUtf8("\x74\x68\x65\x5f\x63\x6c\x61\x73\x73\x65\x73", 11)) + QString::fromUtf8("\x20", 1)) + clearance_matrix->get_name(java::fr_num(curr_row))) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x61\x6e\x64", 3))) + QString::fromUtf8("\x20", 1)) + clearance_matrix->get_name(java::fr_num(curr_column))));
        }
        (message += this$0->resources.getString(QString::fromUtf8("\x63\x68\x61\x6e\x67\x65\x5f\x61\x6e\x79\x77\x61\x79", 13)));
        if (confirm_yes_no_headless(this$0->board_frame->clearance_matrix_window, message) != QMessageBox::Yes) {
            return;
        }
    }
    (java::fr_assign(this->data[p_row][p_col], number_value));
    (java::fr_assign(this->data[(p_col - 1)][(p_row + 1)], number_value));
    this->fireTableCellUpdated(p_row, p_col);
    this->fireTableCellUpdated((p_col - 1), (p_row + 1));
    int32_t board_value = java::fr_num(static_cast<int32_t>(java::lang::Math::round(board_handling->coordinate_transform->user_to_board(number_value->doubleValue()))));
    int32_t layer_no = java::fr_num(this$0->layer_combo_box->get_selected_layer()->index);
    if (java::fr_eq(layer_no, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
        clearance_matrix->set_value(java::fr_num(curr_row), java::fr_num(curr_column), java::fr_num(board_value));
        clearance_matrix->set_value(java::fr_num(curr_column), java::fr_num(curr_row), java::fr_num(board_value));
    } else     if (java::fr_eq(layer_no, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
        clearance_matrix->set_inner_value(java::fr_num(curr_row), java::fr_num(curr_column), java::fr_num(board_value));
        clearance_matrix->set_inner_value(java::fr_num(curr_column), java::fr_num(curr_row), java::fr_num(board_value));
    } else {
        clearance_matrix->set_value(java::fr_num(curr_row), java::fr_num(curr_column), java::fr_num(layer_no), java::fr_num(board_value));
        clearance_matrix->set_value(java::fr_num(curr_column), java::fr_num(curr_row), java::fr_num(layer_no), java::fr_num(board_value));
    }
    if (items_already_assigned) {
        board_handling->get_routing_board()->search_tree_manager->clearance_value_changed();
    }
}

bool WindowClearanceMatrix_ClearanceTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num(((java::fr_cmp(p_row, 0) > 0) && (java::fr_cmp(p_col, 1) > 0)));
}

java::lang::Class* WindowClearanceMatrix_ClearanceTableModel::getColumnClass(int32_t p_col) {
    if (java::fr_eq(p_col, 0)) {
        return nullptr;
    }
    return nullptr;
}

void WindowClearanceMatrix_ClearanceTableModel::set_values(int32_t p_layer) {
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    rules::ClearanceMatrix* clearance_matrix = java::narrow<rules::ClearanceMatrix*>(board_handling->get_routing_board()->rules->clearance_matrix);
    for (int32_t i = 0; (java::fr_cmp(i, clearance_matrix->get_class_count()) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, clearance_matrix->get_class_count()) < 0); ++j) {
            if (java::fr_eq(p_layer, gui::ComboBoxLayer::ALL_LAYER_INDEX)) {
                if (clearance_matrix->is_layer_dependent(java::fr_num(i), java::fr_num(j))) {
                    (java::fr_assign(this->data[i][(j + 1)], -1));
                } else {
                    java::lang::Float* curr_table_value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(board_handling->coordinate_transform->board_to_user(clearance_matrix->value(java::fr_num(i), java::fr_num(j), java::fr_num(0))))));
                    (java::fr_assign(this->data[i][(j + 1)], curr_table_value));
                }
            } else             if (java::fr_eq(p_layer, gui::ComboBoxLayer::INNER_LAYER_INDEX)) {
                if (clearance_matrix->is_inner_layer_dependent(java::fr_num(i), java::fr_num(j))) {
                    (java::fr_assign(this->data[i][(j + 1)], -1));
                } else {
                    java::lang::Float* curr_table_value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(board_handling->coordinate_transform->board_to_user(clearance_matrix->value(java::fr_num(i), java::fr_num(j), java::fr_num(1))))));
                    (java::fr_assign(this->data[i][(j + 1)], curr_table_value));
                }
            } else {
                java::lang::Float* curr_table_value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(board_handling->coordinate_transform->board_to_user(clearance_matrix->value(java::fr_num(i), java::fr_num(j), java::fr_num(p_layer))))));
                (java::fr_assign(this->data[i][(j + 1)], curr_table_value));
            }
        }
    }
}
}
