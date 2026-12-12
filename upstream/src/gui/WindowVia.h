#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowVia : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777203LL;
    WindowVia(gui::BoardFrame* p_board_frame);
    virtual void refresh();
    virtual void dispose();
    gui::BoardFrame* board_frame = nullptr;
    java::util::ResourceBundle resources{};
    gui::FrList* rule_list = nullptr;
    javax::swing::DefaultListModel* rule_list_model = nullptr;
    QWidget* main_panel = nullptr;
    java::util::Collection<gui::BoardSubWindow*>* subwindows = nullptr;
    static constexpr int32_t WINDOW_OFFSET = 30;
    using gui::BoardSavableSubWindow::refresh;
    WindowVia();
    virtual ~WindowVia() = default;
};
class WindowVia_ShowPadstacksListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_ShowPadstacksListener(gui::WindowVia* p_this$0);
    WindowVia_ShowPadstacksListener() = default;
    virtual ~WindowVia_ShowPadstacksListener() = default;
};
class WindowVia_AddPadstackListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_AddPadstackListener(gui::WindowVia* p_this$0);
    WindowVia_AddPadstackListener() = default;
    virtual ~WindowVia_AddPadstackListener() = default;
};
class WindowVia_PadstackInputPanel : public java::swing::JPanel {
public:
    gui::WindowVia* this$0 = nullptr;
    static constexpr int64_t serialVersionUID = 7524472765628777204LL;
    WindowVia_PadstackInputPanel(gui::WindowVia* p_this$0, board::Layer* p_from_layer, board::Layer* p_to_layer, java::lang::Double* p_default_radius);
    java::Array<java::swing::JLabel*> layer_names{};
    java::Array<java::swing::JFormattedTextField*> circle_radius{};
    WindowVia_PadstackInputPanel() = default;
    virtual ~WindowVia_PadstackInputPanel() = default;
};
class WindowVia_RemovePadstackListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_RemovePadstackListener(gui::WindowVia* p_this$0);
    WindowVia_RemovePadstackListener() = default;
    virtual ~WindowVia_RemovePadstackListener() = default;
};
class WindowVia_ShowViasListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_ShowViasListener(gui::WindowVia* p_this$0);
    WindowVia_ShowViasListener() = default;
    virtual ~WindowVia_ShowViasListener() = default;
};
class WindowVia_EditViasListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_EditViasListener(gui::WindowVia* p_this$0);
    WindowVia_EditViasListener() = default;
    virtual ~WindowVia_EditViasListener() = default;
};
class WindowVia_ShowViaRuleListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_ShowViaRuleListener(gui::WindowVia* p_this$0);
    WindowVia_ShowViaRuleListener() = default;
    virtual ~WindowVia_ShowViaRuleListener() = default;
};
class WindowVia_EditViaRuleListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_EditViaRuleListener(gui::WindowVia* p_this$0);
    WindowVia_EditViaRuleListener() = default;
    virtual ~WindowVia_EditViaRuleListener() = default;
};
class WindowVia_AddViaRuleListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_AddViaRuleListener(gui::WindowVia* p_this$0);
    WindowVia_AddViaRuleListener() = default;
    virtual ~WindowVia_AddViaRuleListener() = default;
};
class WindowVia_RemoveViaRuleListener : public virtual java::lang::Object {
public:
    gui::WindowVia* this$0 = nullptr;
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    WindowVia_RemoveViaRuleListener(gui::WindowVia* p_this$0);
    WindowVia_RemoveViaRuleListener() = default;
    virtual ~WindowVia_RemoveViaRuleListener() = default;
};
}
