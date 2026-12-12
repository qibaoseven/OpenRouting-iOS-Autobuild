#pragma once

#include <QtGui/QCloseEvent>
#include <QtGui/QDesktopServices>
#include <QtGui/QIcon>
#include <QtGui/QKeyEvent>
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>
#include <QtCore/QDateTime>
#include <QtGui/QGuiApplication>
#include <QtWidgets/QAbstractItemView>
#include <QAction>
#include <QActionGroup>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QColorDialog>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QSlider>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <functional>
#include "jcompat/jcompat.h"

namespace gui {

inline java::util::ResourceBundle bundle(const char* base, const java::util::Locale& loc)
{
    return java::util::ResourceBundle::getBundle(QString::fromUtf8(base), loc);
}

inline QIcon gui_icon(const char* file)
{
    return QIcon(QLatin1String(":/gui/resources/") + QString::fromUtf8(file));
}

inline QFrame* gui_hline()
{
    auto* f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setFrameShadow(QFrame::Sunken);
    return f;
}

inline QVBoxLayout* vbox(QWidget* w, int margin = 10)
{
    auto* lay = new QVBoxLayout(w);
    lay->setContentsMargins(margin, 8, margin, 8);
    lay->setSpacing(4);
    return lay;
}

inline QAction* add_action(QMenu* menu, const QString& text, const QString& tip,
                            std::function<void()> fn, const QIcon& icon = QIcon())
{
    QAction* a = menu->addAction(icon, text);
    if (!tip.isEmpty())
        a->setToolTip(tip);
    QObject::connect(a, &QAction::triggered, menu, [fn](bool) {
        if (fn)
            fn();
    });
    return a;
}

inline QToolButton* make_tool_button(const QIcon& icon, const QString& tip, bool checkable = false)
{
    auto* b = new QToolButton();
    b->setIcon(icon);
    b->setIconSize(QSize(24, 24));
    b->setAutoRaise(true);
    b->setToolTip(tip);
    b->setCheckable(checkable);
    b->setFocusPolicy(Qt::NoFocus);
    b->setToolButtonStyle(Qt::ToolButtonIconOnly);
    return b;
}

inline QString open_file_dialog(QWidget* parent, const QString& dir, const QString& filter)
{
    return QFileDialog::getOpenFileName(parent, QString(), dir, filter);
}

inline QString save_file_dialog(QWidget* parent, const QString& dir, const QString& filter)
{
    return QFileDialog::getSaveFileName(parent, QString(), dir, filter);
}

inline int confirm_yes_no(QWidget* parent, const QString& message)
{
    return QMessageBox::question(parent, QString(), message, QMessageBox::Yes | QMessageBox::No);
}

inline QString input_text(QWidget* parent, const QString& message, const QString& title = QString(),
                           const QString& text = QString())
{
    bool ok = false;
    QString r = QInputDialog::getText(parent, title, message, QLineEdit::Normal, text, &ok);
    return ok ? r : QString();
}

inline QString input_item(QWidget* parent, const QString& message, const QString& title,
                           const QStringList& items, int current = 0)
{
    if (items.isEmpty())
        return QString();
    bool ok = false;
    QString r = QInputDialog::getItem(parent, title, message, items, current, false, &ok);
    return ok ? r : QString();
}

inline bool gui_headless()
{
    return QGuiApplication::platformName() == QLatin1String("offscreen");
}

inline void show_widget_dialog(QWidget* parent, QWidget* panel, const QString& title = QString())
{
    if (!panel)
        return;
    if (gui_headless())
        return;
    QDialog d(parent);
    d.setWindowTitle(title);
    auto* lay = new QVBoxLayout(&d);
    lay->addWidget(panel);
    auto* box = new QDialogButtonBox(QDialogButtonBox::Ok);
    QObject::connect(box, &QDialogButtonBox::accepted, &d, &QDialog::accept);
    lay->addWidget(box);
    d.exec();
}

inline QAction* popup_action(QMenu* menu, const QString& text, std::function<void()> fn)
{
    QAction* a = menu->addAction(text);
    QObject::connect(a, &QAction::triggered, menu, [fn](bool) {
        if (fn)
            fn();
    });
    return a;
}

inline QMenu* popup_submenu(QMenu* menu, const QString& title)
{
    auto* sub = new QMenu(title, menu);
    sub->setWindowFlags(Qt::Popup);
    sub->hide();
    menu->addMenu(sub);
    return sub;
}

// QMenuBar::addMenu(QMenu*) reparents the QMenu as a *visible child widget* of
// the bar. Help then sits on the routing toolbar, so the first Autoroute click
// never reaches the button (it starts working after a toolbar swap). Keep the
// QMenu as the action's popup, like QMenuBar::addMenu(QString) does.
inline QAction* attach_bar_menu(QMenuBar* bar, QMenu* menu)
{
    if (!bar || !menu)
        return nullptr;
    menu->setWindowFlags(Qt::Popup);
    menu->hide();
    bar->addAction(menu->menuAction());
    return menu->menuAction();
}

inline QAction* attach_submenu(QMenu* parent, QMenu* sub)
{
    if (!parent || !sub)
        return nullptr;
    // Same as File→Export / popup_submenu: the submenu widget is a Qt::Popup
    // child of the parent QMenu. setParent without Qt::Popup turns the QMenu
    // into a laid-out child (empty boxes, no cascade). A parentless QMenu plus
    // addAction(menuAction()) does not cascade under a menubar menu.
    QString title = sub->title();
    if (title.isEmpty() && sub->menuAction())
        title = sub->menuAction()->text();
    if (!title.isEmpty())
        sub->setTitle(title);
    sub->setParent(parent, Qt::Popup);
    sub->hide();
    return parent->addMenu(sub);
}

template <class T>
T* input_choice(QWidget* parent, const QString& message, const QString& title,
                java::Array<T*> items, T* current)
{
    if (items.is_null || items.length <= 0)
        return current;
    if (gui_headless())
        return current ? current : items[0];
    QStringList names;
    int sel = 0;
    for (int i = 0; i < items.length; ++i) {
        names << (items[i] ? items[i]->toString() : QString());
        if (current && items[i] == current)
            sel = i;
    }
    bool ok = false;
    QString chosen = QInputDialog::getItem(parent, title, message, names, sel, false, &ok);
    if (!ok)
        return nullptr;
    for (int i = 0; i < items.length; ++i) {
        if (items[i] && items[i]->toString() == chosen)
            return items[i];
    }
    return items[0];
}

inline QString input_text_dialog(QWidget* parent, const QString& message, const QString& initial = QString())
{
    if (gui_headless())
        return initial.isNull() ? QStringLiteral("offscreen") : initial;
    bool ok = false;
    QString s = QInputDialog::getText(parent, QString(), message, QLineEdit::Normal, initial, &ok);
    return ok ? s : QString();
}

inline int confirm_yes_no_headless(QWidget* parent, const QString& message)
{
    if (gui_headless())
        return QMessageBox::Yes;
    return QMessageBox::question(parent, QString(), message, QMessageBox::Yes | QMessageBox::No);
}

inline java::lang::Object* object_from_item(QListWidgetItem* it)
{
    if (!it)
        return nullptr;
    return reinterpret_cast<java::lang::Object*>(it->data(Qt::UserRole).value<quintptr>());
}

inline void list_add_object(QListWidget* list, java::lang::Object* o)
{
    if (!list)
        return;
    auto* it = new QListWidgetItem(o ? o->toString() : QString());
    it->setData(Qt::UserRole, QVariant::fromValue(reinterpret_cast<quintptr>(o)));
    list->addItem(it);
}

inline java::util::LinkedList<java::lang::Object*>* list_selected_objects(QListWidget* list)
{
    auto* r = new java::util::LinkedList<java::lang::Object*>();
    if (!list)
        return r;
    for (QListWidgetItem* it : list->selectedItems()) {
        if (auto* o = object_from_item(it))
            r->add(o);
    }
    return r;
}

inline java::Array<int32_t> list_selected_indices(QListWidget* list)
{
    if (!list)
        return java::Array<int32_t>(0);
    const QList<QListWidgetItem*> sel = list->selectedItems();
    java::Array<int32_t> out(sel.size());
    int n = 0;
    for (int i = 0; i < list->count(); ++i) {
        if (list->item(i) && list->item(i)->isSelected())
            out[n++] = i;
    }
    return out;
}

inline void list_set_selected_indices(QListWidget* list, const java::Array<int32_t>& idx)
{
    if (!list)
        return;
    list->clearSelection();
    for (int32_t i = 0; i < idx.length; ++i) {
        if (idx[i] >= 0 && idx[i] < list->count())
            list->item(idx[i])->setSelected(true);
    }
}

class FrList : public QListWidget {
public:
    explicit FrList(QWidget* parent = nullptr) : QListWidget(parent)
    {
        setSelectionMode(QAbstractItemView::ExtendedSelection);
    }
    void addElement(java::lang::Object* o) { list_add_object(this, o); }
    java::util::LinkedList<java::lang::Object*>* getSelectedValuesList()
    {
        return list_selected_objects(this);
    }
    java::lang::Object* getSelectedValue()
    {
        return object_from_item(currentItem());
    }
    java::Array<int32_t> getSelectedIndices() { return list_selected_indices(this); }
    void setSelectedIndices(const java::Array<int32_t>& idx) { list_set_selected_indices(this, idx); }
    bool isSelectedIndex(int i) const
    {
        return i >= 0 && i < count() && item(i) && item(i)->isSelected();
    }
    int getVisibleRowCount() const { return count(); }
    void setVisibleRowCount(int) {}
    void setSelectedIndex(int i)
    {
        if (i >= 0 && i < count())
            setCurrentRow(i);
    }
    int getSelectedIndex() const { return currentRow(); }
    java::lang::Object* get(int i) { return (i >= 0 && i < count()) ? object_from_item(item(i)) : nullptr; }
    java::lang::Object* elementAt(int i) { return get(i); }
    int getSize() const { return count(); }
    void set(int i, java::lang::Object* o)
    {
        if (i < 0 || i >= count())
            return;
        item(i)->setText(o ? o->toString() : QString());
        item(i)->setData(Qt::UserRole, QVariant::fromValue(reinterpret_cast<quintptr>(o)));
    }
    bool removeElement(java::lang::Object* o)
    {
        for (int i = 0; i < count(); ++i) {
            if (object_from_item(item(i)) == o) {
                delete takeItem(i);
                return true;
            }
        }
        return false;
    }
    void setSelectionModeSingle() { setSelectionMode(QAbstractItemView::SingleSelection); }
    void setModel(javax::swing::DefaultListModel* m)
    {
        if (model_)
            model_->on_changed = {};
        model_ = m;
        auto reload = [this]() {
            clear();
            if (!model_)
                return;
            for (int i = 0; i < model_->getSize(); ++i)
                addElement(model_->elementAt(i));
        };
        reload();
        if (model_)
            model_->on_changed = reload;
    }
    javax::swing::DefaultListModel* model_ = nullptr;
};

} // namespace gui
