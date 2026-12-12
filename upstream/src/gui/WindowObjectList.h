#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include "gui/BoardSavableSubWindow.h"

namespace gui {
class WindowObjectList : public gui::BoardSavableSubWindow {
public:
    WindowObjectList(gui::BoardFrame* p_board_frame);
    virtual void setVisible(bool p_value);
    virtual void recalculate();
    virtual void dispose();
    virtual void add_to_list(java::lang::Object* p_object);
    virtual void fill_list() = 0;
    virtual void select_instances() = 0;
    gui::BoardFrame* board_frame = nullptr;
    QWidget* main_panel = nullptr;
    QScrollArea* list_scroll_pane = nullptr;
    QLabel* list_empty_message = nullptr;
    gui::FrList* list = nullptr;
    QWidget* south_panel = nullptr;
    QWidget* extra_button_row = nullptr;
    java::util::Collection<gui::WindowObjectInfo*>* subwindows = nullptr;
    java::util::ResourceBundle resources{};
    static constexpr int32_t DEFAULT_TABLE_SIZE = 20;
    virtual void save(java::io::ObjectOutputStream* p_object_stream);
    virtual bool read(java::io::ObjectInputStream* p_object_stream);
    using gui::BoardSavableSubWindow::read;
    using gui::BoardSavableSubWindow::save;
    WindowObjectList();
    virtual ~WindowObjectList() = default;
};
class WindowObjectList_ShowListener : public virtual java::lang::Object {
public:
    gui::WindowObjectList* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    static constexpr int32_t WINDOW_OFFSET = 30;
    WindowObjectList_ShowListener(gui::WindowObjectList* p_this$0);
    WindowObjectList_ShowListener() = default;
    virtual ~WindowObjectList_ShowListener() = default;
};
class WindowObjectList_SelectListener : public virtual java::lang::Object {
public:
    gui::WindowObjectList* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowObjectList_SelectListener(gui::WindowObjectList* p_this$0);
    WindowObjectList_SelectListener() = default;
    virtual ~WindowObjectList_SelectListener() = default;
};
class WindowObjectList_InvertListener : public virtual java::lang::Object {
public:
    gui::WindowObjectList* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowObjectList_InvertListener(gui::WindowObjectList* p_this$0);
    WindowObjectList_InvertListener() = default;
    virtual ~WindowObjectList_InvertListener() = default;
};
class WindowObjectList_RecalculateListener : public virtual java::lang::Object {
public:
    gui::WindowObjectList* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowObjectList_RecalculateListener(gui::WindowObjectList* p_this$0);
    WindowObjectList_RecalculateListener() = default;
    virtual ~WindowObjectList_RecalculateListener() = default;
};
}
