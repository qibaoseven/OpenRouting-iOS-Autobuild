#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowAssignNetClass : public gui::BoardSavableSubWindow {
public:
    WindowAssignNetClass(gui::BoardFrame* p_board_frame);
    virtual void add_net_class_combo_box();
    virtual void refresh();
    gui::BoardFrame* board_frame = nullptr;
    java::swing::JPanel* main_panel = nullptr;
    java::swing::JScrollPane* scroll_pane = nullptr;
    gui::WindowAssignNetClass_AssignRuleTable* table = nullptr;
    gui::WindowAssignNetClass_AssignRuleTableModel* table_model = nullptr;
    java::swing::JComboBox* net_rule_combo_box = nullptr;
    java::util::ResourceBundle resources{};
    static constexpr int32_t TEXTFIELD_HEIGHT = 16;
    static constexpr int32_t TEXTFIELD_WIDTH = 100;
    using gui::BoardSavableSubWindow::refresh;
    WindowAssignNetClass() = default;
    virtual ~WindowAssignNetClass() = default;
};
class WindowAssignNetClass_AssignRuleTable : public java::swing::JTable {
public:
    gui::WindowAssignNetClass* this$0 = nullptr;
    WindowAssignNetClass_AssignRuleTable(gui::WindowAssignNetClass* p_this$0, gui::WindowAssignNetClass_AssignRuleTableModel* p_table_model);
    virtual javax::swing::table::JTableHeader* createDefaultTableHeader();
    java::Array<QString> column_tool_tips{};
    WindowAssignNetClass_AssignRuleTable();
    virtual ~WindowAssignNetClass_AssignRuleTable() = default;
};
class WindowAssignNetClass_AssignRuleTableModel : public javax::swing::table::AbstractTableModel {
public:
    gui::WindowAssignNetClass* this$0 = nullptr;
    WindowAssignNetClass_AssignRuleTableModel(gui::WindowAssignNetClass* p_this$0);
    virtual void set_values();
    virtual QString getColumnName(int32_t p_col);
    virtual int32_t getRowCount();
    virtual int32_t getColumnCount();
    virtual java::lang::Object* getValueAt(int32_t p_row, int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    java::Array<java::Array<java::lang::Object*>> data{};
    java::Array<QString> column_names{};
    virtual ~WindowAssignNetClass_AssignRuleTableModel() = default;
};
}
