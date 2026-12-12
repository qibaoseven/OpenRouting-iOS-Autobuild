#pragma once
#include "gui/qt_helpers.h"
#include "gui/BoardTemporarySubWindow.h"
#include "fr_fwd.h"

namespace gui {
class WindowViaRule : public gui::BoardTemporarySubWindow {
public:
    WindowViaRule(rules::ViaRule* p_via_rule, rules::ViaInfos* p_via_list, gui::BoardFrame* p_board_frame);
    virtual void swap_position(int32_t p_1, int32_t p_2);
    rules::ViaRule* via_rule = nullptr;
    rules::ViaInfos* via_list = nullptr;
    QWidget* main_panel = nullptr;
    gui::FrList* rule_list = nullptr;
    javax::swing::DefaultListModel* rule_list_model = nullptr;
    java::util::ResourceBundle resources{};
    WindowViaRule() = default;
    virtual ~WindowViaRule() = default;
};
class WindowViaRule_AppendListener : public virtual java::lang::Object {
public:
    gui::WindowViaRule* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowViaRule_AppendListener(gui::WindowViaRule* p_this$0);
    WindowViaRule_AppendListener() = default;
    virtual ~WindowViaRule_AppendListener() = default;
};
class WindowViaRule_DeleteListener : public virtual java::lang::Object {
public:
    gui::WindowViaRule* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowViaRule_DeleteListener(gui::WindowViaRule* p_this$0);
    WindowViaRule_DeleteListener() = default;
    virtual ~WindowViaRule_DeleteListener() = default;
};
class WindowViaRule_MoveUpListener : public virtual java::lang::Object {
public:
    gui::WindowViaRule* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowViaRule_MoveUpListener(gui::WindowViaRule* p_this$0);
    WindowViaRule_MoveUpListener() = default;
    virtual ~WindowViaRule_MoveUpListener() = default;
};
class WindowViaRule_MoveDownListener : public virtual java::lang::Object {
public:
    gui::WindowViaRule* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowViaRule_MoveDownListener(gui::WindowViaRule* p_this$0);
    WindowViaRule_MoveDownListener() = default;
    virtual ~WindowViaRule_MoveDownListener() = default;
};
}
