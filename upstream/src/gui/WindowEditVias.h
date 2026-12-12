#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowEditVias : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777208LL;
    WindowEditVias(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void add_table();
    virtual void add_combobox_items();
    virtual void adjust_table();
    gui::BoardFrame* board_frame = nullptr;
    java::swing::JPanel* main_panel = nullptr;
    java::swing::JScrollPane* scroll_pane = nullptr;
    java::swing::JTable* table = nullptr;
    gui::WindowEditVias_ViaTableModel* table_model = nullptr;
    java::swing::JComboBox* cl_class_combo_box = nullptr;
    java::swing::JComboBox* padstack_combo_box = nullptr;
    java::util::ResourceBundle resources{};
    static constexpr int32_t TEXTFIELD_HEIGHT = 16;
    static constexpr int32_t TEXTFIELD_WIDTH = 100;
    using gui::BoardSavableSubWindow::refresh;
    WindowEditVias() = default;
    virtual ~WindowEditVias() = default;
};
class WindowEditVias_AddViaListener : public virtual java::lang::Object {
public:
    gui::WindowEditVias* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowEditVias_AddViaListener(gui::WindowEditVias* p_this$0);
    WindowEditVias_AddViaListener() = default;
    virtual ~WindowEditVias_AddViaListener() = default;
};
class WindowEditVias_RemoveViaListener : public virtual java::lang::Object {
public:
    gui::WindowEditVias* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowEditVias_RemoveViaListener(gui::WindowEditVias* p_this$0);
    WindowEditVias_RemoveViaListener() = default;
    virtual ~WindowEditVias_RemoveViaListener() = default;
};
class WindowEditVias_ViaTableModel : public javax::swing::table::AbstractTableModel {
public:
    gui::WindowEditVias* this$0 = nullptr;
    static constexpr int64_t serialVersionUID = 7524472765628777209LL;
    WindowEditVias_ViaTableModel(gui::WindowEditVias* p_this$0);
    virtual void set_values();
    virtual QString getColumnName(int32_t p_col);
    virtual int32_t getRowCount();
    virtual int32_t getColumnCount();
    virtual java::lang::Object* getValueAt(int32_t p_row, int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual java::lang::Class* getColumnClass(int32_t p_col);
    java::Array<java::Array<java::lang::Object*>> data{};
    java::Array<QString> column_names{};
    virtual ~WindowEditVias_ViaTableModel() = default;
};
class WindowEditVias_ColumnName : public java::lang::Enum {
public:
    static gui::WindowEditVias_ColumnName* NAME;
    static gui::WindowEditVias_ColumnName* PADSTACK;
    static gui::WindowEditVias_ColumnName* CLEARANCE_CLASS;
    static gui::WindowEditVias_ColumnName* ATTACH_SMD;
    static java::Array<gui::WindowEditVias_ColumnName*> values();
    WindowEditVias_ColumnName(QString p_name, int32_t p_ord = 0);
    virtual ~WindowEditVias_ColumnName() = default;
};
}
