#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowClearanceMatrix : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777210LL;
    WindowClearanceMatrix(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual java::swing::JPanel* add_clearance_table(gui::BoardFrame* p_board_frame);
    virtual void add_class();
    virtual void prune_clearance_matrix();
    virtual void adjust_clearance_table();
    virtual bool is_legal_class_name(QString p_string);
    virtual int32_t max_name_length();
    gui::BoardFrame* board_frame = nullptr;
    java::swing::JPanel* main_panel = nullptr;
    java::swing::JPanel* center_panel = nullptr;
    gui::ComboBoxLayer* layer_combo_box = nullptr;
    java::swing::JTable* clearance_table = nullptr;
    gui::WindowClearanceMatrix_ClearanceTableModel* clearance_table_model = nullptr;
    java::util::ResourceBundle resources{};
    static java::Array<QString> reserved_name_chars;
    using gui::BoardSavableSubWindow::refresh;
    WindowClearanceMatrix() = default;
    virtual ~WindowClearanceMatrix() = default;
};
class WindowClearanceMatrix_ComboBoxListener : public virtual java::lang::Object {
public:
    gui::WindowClearanceMatrix* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent evt);
    WindowClearanceMatrix_ComboBoxListener(gui::WindowClearanceMatrix* p_this$0);
    WindowClearanceMatrix_ComboBoxListener() = default;
    virtual ~WindowClearanceMatrix_ComboBoxListener() = default;
};
class WindowClearanceMatrix_AddClassListener : public virtual java::lang::Object {
public:
    gui::WindowClearanceMatrix* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowClearanceMatrix_AddClassListener(gui::WindowClearanceMatrix* p_this$0);
    WindowClearanceMatrix_AddClassListener() = default;
    virtual ~WindowClearanceMatrix_AddClassListener() = default;
};
class WindowClearanceMatrix_PruneListener : public virtual java::lang::Object {
public:
    gui::WindowClearanceMatrix* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowClearanceMatrix_PruneListener(gui::WindowClearanceMatrix* p_this$0);
    WindowClearanceMatrix_PruneListener() = default;
    virtual ~WindowClearanceMatrix_PruneListener() = default;
};
class WindowClearanceMatrix_ClearanceTableModel : public javax::swing::table::AbstractTableModel {
public:
    gui::WindowClearanceMatrix* this$0 = nullptr;
    static constexpr int64_t serialVersionUID = 7524472765628777211LL;
    WindowClearanceMatrix_ClearanceTableModel(gui::WindowClearanceMatrix* p_this$0, interactive::BoardHandling* p_board_handling);
    virtual QString getColumnName(int32_t p_col);
    virtual int32_t getRowCount();
    virtual int32_t getColumnCount();
    virtual java::lang::Object* getValueAt(int32_t p_row, int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual java::lang::Class* getColumnClass(int32_t p_col);
    virtual void set_values(int32_t p_layer);
    java::Array<java::Array<java::lang::Object*>> data{};
    java::Array<QString> column_names{};
    WindowClearanceMatrix_ClearanceTableModel();
    virtual ~WindowClearanceMatrix_ClearanceTableModel() = default;
};
}
