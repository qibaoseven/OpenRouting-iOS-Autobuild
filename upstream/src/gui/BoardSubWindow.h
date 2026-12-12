#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include <vector>

namespace gui {
class BoardSubWindow : public QDialog {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777215LL;
    static constexpr int DISPOSE_ON_CLOSE = 2;
    explicit BoardSubWindow(QWidget* parent = nullptr);
    virtual void parent_iconified();
    virtual void parent_deiconified();
    void setTitle(const QString& t) { setWindowTitle(t); }
    void pack();
    virtual void dispose();
    void setResizable(bool v);
    void setDefaultCloseOperation(int) {}
    void setLocation(int x, int y) { move(x, y); }
    void setLocation(const QPoint& p) { move(p); }
    void setLocation(const java::awt::Point& p) { move(p.x, p.y); }
    QPoint getLocation() const { return pos(); }
    java::awt::Rectangle getBounds() const { return java::awt::Rectangle(geometry()); }
    void setBounds(const QRect& r) { setGeometry(r); }
    void setPreferredSize(const QSize& s) { resize(s); }
    java::awt::Dimension getSize() const { return java::awt::Dimension(width(), height()); }
    void add(QWidget* w, const char* constraint = nullptr);
    BoardSubWindow* getContentPane() { return this; }
    template <class F>
    void addWindowListener(F f)
    {
        close_fns_.push_back([f]() {
            java::awt::event::WindowEvent ev;
            f(ev);
        });
    }
    bool visible_before_iconifying = false;
    virtual ~BoardSubWindow() = default;
protected:
    void closeEvent(QCloseEvent* e) override;
    std::vector<std::function<void()>> close_fns_{};
};
}
