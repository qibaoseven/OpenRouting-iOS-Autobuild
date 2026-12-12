#include "gui/BoardSubWindow.h"
#include <QtGui/QCloseEvent>

namespace gui {

BoardSubWindow::BoardSubWindow(QWidget* parent) : QDialog(parent)
{
    visible_before_iconifying = false;
    setWindowFlags(Qt::Tool | Qt::WindowTitleHint | Qt::WindowCloseButtonHint | Qt::WindowSystemMenuHint);
    setModal(false);
    setAttribute(Qt::WA_DeleteOnClose, false);
}

void BoardSubWindow::pack()
{
    adjustSize();
    QSize sz = sizeHint();
    if (sz.width() < 160)
        sz.setWidth(160);
    if (sz.height() < 80)
        sz.setHeight(80);
    if (sz.width() > 1400)
        sz.setWidth(1400);
    if (sz.height() > 1000)
        sz.setHeight(1000);
    resize(sz);
}

void BoardSubWindow::dispose()
{
    hide();
}

void BoardSubWindow::add(QWidget* w, const char*)
{
    if (!w)
        return;
    if (!layout()) {
        auto* l = new QVBoxLayout(this);
        l->setContentsMargins(6, 4, 6, 4);
        l->setSpacing(4);
    }
    layout()->addWidget(w);
}

void BoardSubWindow::setResizable(bool v)
{
    setSizeGripEnabled(v);
    Qt::WindowFlags f = windowFlags();
    if (v)
        f |= Qt::WindowMaximizeButtonHint;
    else
        f &= ~Qt::WindowMaximizeButtonHint;
    setWindowFlags(f);
}

void BoardSubWindow::parent_iconified()
{
    visible_before_iconifying = isVisible();
    setVisible(false);
}

void BoardSubWindow::parent_deiconified()
{
    setVisible(visible_before_iconifying);
}

void BoardSubWindow::closeEvent(QCloseEvent* e)
{
    hide();
    e->ignore();
    for (auto& fn : close_fns_)
        fn();
}

}
