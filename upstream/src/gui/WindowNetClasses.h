#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowNetClasses : public gui::BoardSavableSubWindow {
public:
    WindowNetClasses(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void dispose();
    virtual void add_table();
    virtual void add_combobox_items();
    virtual void adjust_table();
    gui::BoardFrame* board_frame = nullptr;
    java::swing::JPanel* main_panel = nullptr;
    java::swing::JPanel* center_panel = nullptr;
    gui::WindowNetClasses_NetClassTable* table = nullptr;
    gui::WindowNetClasses_NetClassTableModel* table_model = nullptr;
    java::swing::JComboBox* cl_class_combo_box = nullptr;
    java::swing::JComboBox* via_rule_combo_box = nullptr;
    gui::ComboBoxLayer* layer_combo_box = nullptr;
    java::util::ResourceBundle resources{};
    java::util::Collection<gui::BoardSubWindow*>* subwindows = nullptr;
    static constexpr int32_t TEXTFIELD_HEIGHT = 16;
    static constexpr int32_t TEXTFIELD_WIDTH = 100;
    static constexpr int32_t WINDOW_OFFSET = 30;
    using gui::BoardSavableSubWindow::refresh;
    WindowNetClasses();
    virtual ~WindowNetClasses() = default;
};
class WindowNetClasses_AddNetClassListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_AddNetClassListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_AddNetClassListener() = default;
    virtual ~WindowNetClasses_AddNetClassListener() = default;
};
class WindowNetClasses_RemoveNetClassListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_RemoveNetClassListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_RemoveNetClassListener() = default;
    virtual ~WindowNetClasses_RemoveNetClassListener() = default;
};
class WindowNetClasses_AssignClassesListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_AssignClassesListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_AssignClassesListener() = default;
    virtual ~WindowNetClasses_AssignClassesListener() = default;
};
class WindowNetClasses_SelectClassesListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_SelectClassesListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_SelectClassesListener() = default;
    virtual ~WindowNetClasses_SelectClassesListener() = default;
};
class WindowNetClasses_FilterIncompletesListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_FilterIncompletesListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_FilterIncompletesListener() = default;
    virtual ~WindowNetClasses_FilterIncompletesListener() = default;
};
class WindowNetClasses_ContainedNetsListener : public virtual java::lang::Object {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowNetClasses_ContainedNetsListener(gui::WindowNetClasses* p_this$0);
    WindowNetClasses_ContainedNetsListener() = default;
    virtual ~WindowNetClasses_ContainedNetsListener() = default;
};
class WindowNetClasses_NetClassTable : public java::swing::JTable {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    WindowNetClasses_NetClassTable(gui::WindowNetClasses* p_this$0, gui::WindowNetClasses_NetClassTableModel* p_table_model);
    virtual javax::swing::table::JTableHeader* createDefaultTableHeader();
    java::Array<QString> column_tool_tips{};
    WindowNetClasses_NetClassTable() = default;
    virtual ~WindowNetClasses_NetClassTable() = default;
};
class WindowNetClasses_NetClassTableModel : public javax::swing::table::AbstractTableModel {
public:
    gui::WindowNetClasses* this$0 = nullptr;
    WindowNetClasses_NetClassTableModel(gui::WindowNetClasses* p_this$0);
    virtual void set_values();
    virtual void set_trace_width_field(int32_t p_rule_no, gui::ComboBoxLayer_Layer* p_layer);
    virtual QString getColumnName(int32_t p_col);
    virtual int32_t getRowCount();
    virtual int32_t getColumnCount();
    virtual java::lang::Object* getValueAt(int32_t p_row, int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual java::lang::Class* getColumnClass(int32_t p_col);
    java::Array<java::Array<java::lang::Object*>> data{};
    java::Array<QString> column_names{};
    virtual ~WindowNetClasses_NetClassTableModel() = default;
};
class WindowNetClasses_ColumnName : public java::lang::Enum {
public:
    static gui::WindowNetClasses_ColumnName* NAME;
    static gui::WindowNetClasses_ColumnName* VIA_RULE;
    static gui::WindowNetClasses_ColumnName* CLEARANCE_CLASS;
    static gui::WindowNetClasses_ColumnName* TRACE_WIDTH;
    static gui::WindowNetClasses_ColumnName* ON_LAYER;
    static gui::WindowNetClasses_ColumnName* SHOVE_FIXED;
    static gui::WindowNetClasses_ColumnName* CYCLES_WITH_AREAS;
    static gui::WindowNetClasses_ColumnName* MIN_TRACE_LENGTH;
    static gui::WindowNetClasses_ColumnName* MAX_TRACE_LENGTH;
    static java::Array<gui::WindowNetClasses_ColumnName*> values();
    WindowNetClasses_ColumnName(QString p_name, int32_t p_ord = 0);
    virtual ~WindowNetClasses_ColumnName() = default;
};
}
