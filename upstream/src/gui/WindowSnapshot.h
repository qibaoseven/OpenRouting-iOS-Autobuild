#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowSnapshot : public gui::BoardSavableSubWindow {
public:
    WindowSnapshot(gui::BoardFrame* p_board_frame);
    virtual void dispose();
    virtual void parent_iconified();
    virtual void parent_deiconified();
    virtual bool read(java::io::ObjectInputStream* p_object_stream);
    virtual void save(java::io::ObjectOutputStream* p_object_stream);
    virtual void goto_selected();
    virtual void refresh();
    gui::BoardFrame* board_frame = nullptr;
    javax::swing::DefaultListModel* list_model = nullptr;
    gui::FrList* list = nullptr;
    QLineEdit* name_field = nullptr;
    gui::WindowSnapshotSettings* settings_window = nullptr;
    int32_t snapshot_count = 0;
    java::util::ResourceBundle resources{};
    virtual void select_previous_item();
    virtual void select_next_item();
    using gui::BoardSavableSubWindow::read;
    using gui::BoardSubWindow::parent_deiconified;
    using gui::BoardSubWindow::parent_iconified;
    using gui::BoardSavableSubWindow::refresh;
    using gui::BoardSavableSubWindow::save;
    WindowSnapshot();
    virtual ~WindowSnapshot() = default;
};
class WindowSnapshot_AddListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshot* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshot_AddListener(gui::WindowSnapshot* p_this$0);
    WindowSnapshot_AddListener() = default;
    virtual ~WindowSnapshot_AddListener() = default;
};
class WindowSnapshot_DeleteListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshot* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshot_DeleteListener(gui::WindowSnapshot* p_this$0);
    WindowSnapshot_DeleteListener() = default;
    virtual ~WindowSnapshot_DeleteListener() = default;
};
class WindowSnapshot_DeleteAllListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshot* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshot_DeleteAllListener(gui::WindowSnapshot* p_this$0);
    WindowSnapshot_DeleteAllListener() = default;
    virtual ~WindowSnapshot_DeleteAllListener() = default;
};
class WindowSnapshot_GotoListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshot* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowSnapshot_GotoListener(gui::WindowSnapshot* p_this$0);
    WindowSnapshot_GotoListener() = default;
    virtual ~WindowSnapshot_GotoListener() = default;
};
class WindowSnapshot_SettingsListener : public virtual java::lang::Object {
public:
    gui::WindowSnapshot* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    bool first_time = false;
    WindowSnapshot_SettingsListener(gui::WindowSnapshot* p_this$0);
    WindowSnapshot_SettingsListener() = default;
    virtual ~WindowSnapshot_SettingsListener() = default;
};
class WindowSnapshot_SavedAttributes : public virtual java::lang::Object {
public:
    WindowSnapshot_SavedAttributes(javax::swing::DefaultListModel* p_list_model, int32_t p_snapshot_count, java::awt::Point p_location, bool p_is_visible);
    javax::swing::DefaultListModel* list_model = nullptr;
    int32_t snapshot_count = 0;
    java::awt::Point location{};
    bool is_visible = false;
    WindowSnapshot_SavedAttributes() = default;
    virtual ~WindowSnapshot_SavedAttributes() = default;
};
}
