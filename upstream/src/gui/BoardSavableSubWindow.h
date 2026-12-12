#pragma once
#include "gui/BoardSubWindow.h"

namespace gui {
class BoardSavableSubWindow : public gui::BoardSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777218LL;
    explicit BoardSavableSubWindow(QWidget* parent = nullptr) : BoardSubWindow(parent) {}
    virtual bool read(java::io::ObjectInputStream* p_object_stream);
    virtual void save(java::io::ObjectOutputStream* p_object_stream);
    virtual void refresh();
    virtual ~BoardSavableSubWindow() = default;
};
class BoardSavableSubWindow_SavedAttributes : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777219LL;
    BoardSavableSubWindow_SavedAttributes(const QRect& p_bounds, bool p_is_visible);
    QRect bounds{};
    bool is_visible = false;
    BoardSavableSubWindow_SavedAttributes() = default;
    virtual ~BoardSavableSubWindow_SavedAttributes() = default;
};
}
