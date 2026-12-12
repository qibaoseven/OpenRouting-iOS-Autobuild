/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#include "java_swing.h"
#include <QtWidgets/QStyledItemDelegate>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QLineEdit>

namespace {

QString object_text(java::lang::Object* o)
{
    if (!o)
        return QString();
    if (auto* f = dynamic_cast<java::lang::Float*>(o))
        return f->toString();
    if (auto* i = dynamic_cast<java::lang::Integer*>(o))
        return i->toString();
    if (auto* d = dynamic_cast<java::lang::Double*>(o))
        return d->toString();
    if (auto* n = dynamic_cast<java::lang::Number*>(o))
        return n->toString();
    if (auto* b = dynamic_cast<java::lang::Boolean*>(o))
        return b->booleanValue() ? QStringLiteral("true") : QStringLiteral("false");
    QColor c;
    if (java::awt::color_from_object(o, &c))
        return QString();
    return o->toString();
}

class FrComboDelegate : public QStyledItemDelegate {
public:
    java::swing::JComboBox* proto = nullptr;
    javax::swing::table::AbstractTableModel* model = nullptr;
    int column = 0;
    using QStyledItemDelegate::QStyledItemDelegate;
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem&, const QModelIndex&) const override
    {
        auto* cb = new QComboBox(parent);
        if (proto) {
            for (int i = 0; i < proto->count(); ++i)
                cb->addItem(proto->itemText(i));
        }
        return cb;
    }
    void setEditorData(QWidget* editor, const QModelIndex& index) const override
    {
        auto* cb = qobject_cast<QComboBox*>(editor);
        if (cb)
            cb->setCurrentText(index.data().toString());
    }
    void setModelData(QWidget* editor, QAbstractItemModel*, const QModelIndex& index) const override
    {
        auto* cb = qobject_cast<QComboBox*>(editor);
        if (!cb || !model || !proto)
            return;
        const int i = cb->currentIndex();
        java::lang::Object* v = nullptr;
        if (i >= 0 && i < static_cast<int>(proto->obj_items.size()))
            v = proto->obj_items[static_cast<size_t>(i)];
        if (!v)
            v = java::lang::box_string(cb->currentText());
        model->setValueAt(v, index.row(), column);
    }
};

} // namespace

namespace javax {
namespace swing {

java::lang::Object* DefaultCellEditor::getCellEditorValue()
{
    if (auto* cb = dynamic_cast<java::swing::JComboBox*>(editorComponent))
        return cb->getSelectedItem();
    if (auto* le = qobject_cast<QLineEdit*>(editorComponent))
        return java::lang::box_string(le->text());
    return nullptr;
}

void table::TableColumn::setCellEditor(void* e)
{
    editor = static_cast<DefaultCellEditor*>(e);
    if (auto* jt = dynamic_cast<java::swing::JTable*>(table))
        jt->apply_column_editor(model_index);
}

void table::TableColumn::setCellRenderer(void* r)
{
    renderer = r;
    if (auto* jt = dynamic_cast<java::swing::JTable*>(table))
        jt->reload_from_model();
}

}
}

namespace java {
namespace swing {

void JTable::wire()
{
    col_model_.table = this;
    connect(this, &QTableWidget::itemChanged, this, [this](QTableWidgetItem* it) {
        if (reloading_ || !model_ || !it)
            return;
        const int r = it->row();
        const int c = it->column();
        if (!model_->isCellEditable(r, c))
            return;
        const QString t = it->text();
        bool ok = false;
        const double d = t.toDouble(&ok);
        java::lang::Object* v = ok ? static_cast<java::lang::Object*>(java::lang::Float::valueOf(static_cast<float>(d)))
                                   : java::lang::box_string(t);
        model_->setValueAt(v, r, c);
    });
    connect(this, &QTableWidget::cellClicked, this, [this](int r, int c) {
        if (!model_ || !default_editor_ || !default_editor_->editorComponent)
            return;
        if (c < 0 || c >= columnCount())
            return;
        if (col_model_.getColumn(c)->editor)
            return;
        java::lang::Object* val = model_->getValueAt(r, c);
        QColor col;
        if (!java::awt::color_from_object(val, &col) && val)
            return;
        default_editor_->prepareForEdit(val, r, c);
        if (auto* btn = qobject_cast<QAbstractButton*>(default_editor_->editorComponent)) {
            btn->click();
            model_->setValueAt(default_editor_->getCellEditorValue(), r, c);
            reload_cell(r, c);
        }
    });
}

void JTable::setModel(javax::swing::table::AbstractTableModel* m)
{
    if (model_) {
        model_->view_reload = {};
        model_->view_cell = {};
    }
    model_ = m;
    if (model_) {
        model_->view_reload = [this]() { reload_from_model(); };
        model_->view_cell = [this](int32_t r, int32_t c) { reload_cell(r, c); };
    }
    reload_from_model();
}

void JTable::setDefaultEditor(java::lang::Class*, void* e)
{
    default_editor_ = static_cast<javax::swing::DefaultCellEditor*>(e);
}

void JTable::apply_column_editor(int col)
{
    if (col < 0 || col >= static_cast<int>(col_model_.cols.size()))
        return;
    auto* ed = col_model_.cols[static_cast<size_t>(col)].editor;
    if (!ed || !ed->editorComponent)
        return;
    auto* proto = dynamic_cast<JComboBox*>(ed->editorComponent);
    if (!proto)
        return;
    auto* del = new FrComboDelegate(this);
    del->proto = proto;
    del->model = model_;
    del->column = col;
    setItemDelegateForColumn(col, del);
}

void JTable::reload_from_model()
{
    if (!java::awt::fr_gui_thread()) {
        java::awt::fr_gui_sync(this, [this]() { reload_from_model(); });
        return;
    }
    if (!model_) {
        QSignalBlocker block(this);
        setRowCount(0);
        setColumnCount(0);
        return;
    }
    reloading_ = true;
    QSignalBlocker block(this);
    const int cols = model_->getColumnCount();
    const int rows = model_->getRowCount();
    setColumnCount(cols);
    setRowCount(rows);
    col_model_.table = this;
    col_model_.cols.resize(static_cast<size_t>(qMax(0, cols)));
    for (int c = 0; c < cols; ++c) {
        col_model_.cols[static_cast<size_t>(c)].model_index = c;
        col_model_.cols[static_cast<size_t>(c)].table = this;
        auto* hit = new QTableWidgetItem(model_->getColumnName(c));
        setHorizontalHeaderItem(c, hit);
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c)
            reload_cell(r, c);
    }
    for (int c = 0; c < cols; ++c)
        apply_column_editor(c);
    reloading_ = false;
}

void JTable::reload_cell(int r, int c)
{
    if (!java::awt::fr_gui_thread()) {
        java::awt::fr_gui_sync(this, [this, r, c]() { reload_cell(r, c); });
        return;
    }
    if (!model_ || r < 0 || c < 0 || r >= rowCount() || c >= columnCount())
        return;
    QSignalBlocker block(this);
    java::lang::Object* v = model_->getValueAt(r, c);
    auto* item = this->item(r, c);
    if (!item) {
        item = new QTableWidgetItem();
        setItem(r, c, item);
    }
    QColor bg;
    const bool is_color = java::awt::color_from_object(v, &bg);
    if (is_color) {
        item->setText(QString());
        item->setBackground(bg);
        item->setForeground(bg);
    } else {
        item->setText(object_text(v));
        item->setData(Qt::BackgroundRole, QVariant());
    }
    if (is_color && bg.isValid())
        item->setBackground(bg);
    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    if (model_->isCellEditable(r, c) && !is_color)
        flags |= Qt::ItemIsEditable;
    item->setFlags(flags);
}

void JMenuBar::add(JMenu* m)
{
    if (!m)
        return;
    if (m->qmenu) {
        // JMenu is a QAction. QMenuBar::addMenu(QMenu*) reparents that QMenu
        // as a child widget of the menubar; the last menu (Help) then sits
        // on top of the bar and the routing toolbar. Keep the QMenu as the
        // action's popup, like QMenuBar::addMenu(QString) does internally.
        m->qmenu->setTitle(m->text());
        m->qmenu->setWindowFlags(Qt::Popup);
        m->setMenu(m->qmenu);
        QMenuBar::addAction(m);
        m->qmenu->hide();
        return;
    }
    QMenuBar::addAction(m);
}

}
}
