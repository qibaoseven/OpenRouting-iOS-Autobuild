/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#ifndef FR_JAVA_SWING_H
#define FR_JAVA_SWING_H

#include "java_awt.h"
#include "java_io.h"
#include "java_util.h"
#include <functional>
#include <vector>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMenu>
#include <QAction>
#include <QtWidgets/QSizePolicy>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QLabel>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QSlider>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QAbstractItemView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QColorDialog>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QStyledItemDelegate>
#include <QtGui/QIcon>
#include <QtGui/QDesktopServices>
#include <QtGui/QWheelEvent>
#include <QtGui/QCloseEvent>
#include <QtGui/QShowEvent>
#include <QtCore/QCoreApplication>
#include <QtGui/QMouseEvent>
#include <QtCore/QEvent>
#include <QtGui/QHelpEvent>
#include <QtWidgets/QToolTip>
#include <QtCore/QUrl>
#include <QtCore/QTimer>
#include <QtCore/QDateTime>
#include <QtCore/QSignalBlocker>
#include <QtCore/QHash>

namespace javax {
namespace swing {
class DefaultCellEditor;
namespace event {
struct ChangeEvent {};
}
namespace table {
class TableCellRenderer {
public:
    virtual ~TableCellRenderer() = default;
    virtual QColor rendererBackground(java::lang::Object* v, bool = false)
    {
        QColor c;
        if (java::awt::color_from_object(v, &c))
            return c;
        return QColor();
    }
};
class JTableHeader : public QHeaderView {
public:
    QStringList column_tool_tips;
    JTableHeader() : QHeaderView(Qt::Horizontal) {}
    void setBackground(const QColor& c)
    {
        QPalette pal = palette();
        pal.setColor(QPalette::Button, c);
        setPalette(pal);
    }
    void set_column_tool_tips(const java::Array<QString>& tips)
    {
        column_tool_tips.clear();
        if (tips.is_null)
            return;
        for (int32_t i = 0; i < tips.length; ++i)
            column_tool_tips.append(tips[i]);
    }
protected:
    bool event(QEvent* e) override
    {
        if (e && e->type() == QEvent::ToolTip) {
            auto* he = static_cast<QHelpEvent*>(e);
            int i = logicalIndexAt(he->pos());
            if (i >= 0 && i < column_tool_tips.size() && !column_tool_tips.at(i).isEmpty()) {
                QToolTip::showText(he->globalPos(), column_tool_tips.at(i), this);
                return true;
            }
        }
        return QHeaderView::event(e);
    }
};
class TableColumn {
public:
    int model_index = 0;
    DefaultCellEditor* editor = nullptr;
    void* renderer = nullptr;
    ::QTableWidget* table = nullptr;
    int getModelIndex() const { return model_index; }
    void setCellEditor(void* e);
    void setCellRenderer(void* r);
};
class TableColumnModel {
public:
    std::vector<TableColumn> cols;
    ::QTableWidget* table = nullptr;
    int getColumnIndexAtX(int x) const
    {
        if (!table)
            return 0;
        int i = table->columnAt(x);
        return i < 0 ? 0 : i;
    }
    TableColumn* getColumn(int i)
    {
        if (i < 0 || i >= static_cast<int>(cols.size())) {
            static TableColumn dummy;
            return &dummy;
        }
        return &cols[static_cast<size_t>(i)];
    }
};
class DefaultTableCellRenderer : public QWidget {
public:
    virtual ~DefaultTableCellRenderer() = default;
    QColor bg;
    void setBackground(const QColor& c)
    {
        bg = c;
        QPalette pal = palette();
        pal.setColor(QPalette::Window, c);
        pal.setColor(QPalette::Base, c);
        setPalette(pal);
        setAutoFillBackground(true);
    }
};
class AbstractTableModel : public virtual java::lang::Object {
public:
    virtual ~AbstractTableModel() = default;
    virtual int32_t getRowCount() = 0;
    virtual int32_t getColumnCount() { return 0; }
    virtual java::lang::Object* getValueAt(int32_t, int32_t) = 0;
    virtual void setValueAt(java::lang::Object*, int32_t, int32_t) {}
    virtual QString getColumnName(int32_t) { return QString(); }
    virtual java::lang::Class* getColumnClass(int32_t) { return nullptr; }
    virtual bool isCellEditable(int32_t, int32_t) { return false; }
    std::function<void()> view_reload;
    std::function<void(int32_t, int32_t)> view_cell;
    void fireTableDataChanged() { if (view_reload) view_reload(); }
    void fireTableRowsUpdated(int32_t, int32_t) { if (view_reload) view_reload(); }
    void fireTableCellUpdated(int32_t r, int32_t c)
    {
        if (view_cell)
            view_cell(r, c);
        else if (view_reload)
            view_reload();
    }
    template <class T>
    void addTableModelListener(T* l)
    {
        if (!l)
            return;
        model_listeners.push_back([l]() {
            int dummy = 0;
            l->tableChanged(&dummy);
        });
    }
    std::vector<std::function<void()>> model_listeners;
};
}
namespace text {
class BadLocationException : public java::lang::Exception {
};
class Style {
public:
    QString name;
    bool bold = false;
    QWidget* component = nullptr;
};
class StyledDocument {
public:
    QTextEdit* edit = nullptr;
    std::vector<Style*> styles;
    Style* addStyle(const QString& name, Style*)
    {
        auto* s = new Style();
        s->name = name;
        styles.push_back(s);
        return s;
    }
    Style* getStyle(const QString& name)
    {
        for (auto* s : styles)
            if (s && s->name == name)
                return s;
        return addStyle(name, nullptr);
    }
    int getLength() const { return edit ? edit->toPlainText().size() : 0; }
    void insertString(int, const QString& s, Style* st)
    {
        if (!edit)
            return;
        if (st && st->component) {
            QString id = QStringLiteral("frbtn%1").arg(reinterpret_cast<quintptr>(st->component));
            components[id] = st->component;
            QString label = s.isEmpty() ? QStringLiteral("info") : s.toHtmlEscaped();
            edit->insertHtml(QStringLiteral("<a href=\"%1\" style=\"color:#0000ee;text-decoration:underline;\">%2</a>").arg(id, label));
            return;
        }
        if (st && st->bold)
            edit->setFontWeight(QFont::Bold);
        else
            edit->setFontWeight(QFont::Normal);
        if (!s.isEmpty())
            edit->insertPlainText(s);
    }
    QHash<QString, QWidget*> components;
};
class StyleContext {
public:
    static constexpr const char* DEFAULT_STYLE = "default";
    static StyleContext* getDefaultStyleContext()
    {
        static StyleContext c;
        return &c;
    }
    Style* getStyle(const char*)
    {
        static Style s;
        return &s;
    }
    Style* getStyle(const QString&)
    {
        static Style s;
        return &s;
    }
};
class StyleConstants {
public:
    static const int ALIGN_CENTER = 0;
    static void setBold(Style* s, bool v)
    {
        if (s)
            s->bold = v;
    }
    static void setAlignment(Style*, int) {}
    static void setComponent(Style* s, QWidget* w)
    {
        if (s)
            s->component = w;
    }
};
}
namespace border {
class Border {
public:
    virtual ~Border() = default;
    int top = 0, left = 0, bottom = 0, right = 0;
    QColor matte;
    bool is_matte = false;
    void apply(QWidget* w) const
    {
        if (!w)
            return;
        w->setContentsMargins(left, top, right, bottom);
        if (is_matte)
            w->setStyleSheet(QStringLiteral("border: %1px solid %2;")
                                 .arg(qMax(1, top))
                                 .arg(matte.name()));
    }
};
}
class DefaultCellEditor {
public:
    QWidget* editorComponent = nullptr;
    DefaultCellEditor() = default;
    explicit DefaultCellEditor(QWidget* w) : editorComponent(w) {}
    void setClickCountToStart(int) {}
    virtual ~DefaultCellEditor() = default;
    virtual void fireEditingStopped() {}
    virtual java::lang::Object* getCellEditorValue();
    virtual void prepareForEdit(java::lang::Object* value, int row, int col)
    {
        (void)value;
        (void)row;
        (void)col;
    }
};
class JViewport : public QWidget {
public:
    QScrollArea* sa = nullptr;
    java::awt::Point getViewPosition() const
    {
        if (!sa)
            return java::awt::Point();
        return java::awt::Point(sa->horizontalScrollBar()->value(), sa->verticalScrollBar()->value());
    }
    void setViewPosition(const QPoint& p)
    {
        if (!sa)
            return;
        sa->horizontalScrollBar()->setValue(p.x());
        sa->verticalScrollBar()->setValue(p.y());
    }
};
class DefaultListModel : public virtual java::lang::Object {
public:
    QStringList items;
    std::vector<java::lang::Object*> obj_items;
    std::function<void()> on_changed;
    void notify_changed() { if (on_changed) on_changed(); }
    void addElement(const QString& s)
    {
        items.append(s);
        obj_items.push_back(nullptr);
        notify_changed();
    }
    void addElement(java::lang::Object* o)
    {
        items.append(o ? o->toString() : QString());
        obj_items.push_back(o);
        notify_changed();
    }
    void clear()
    {
        items.clear();
        obj_items.clear();
        notify_changed();
    }
    int size() const { return items.size(); }
    int getSize() const { return items.size(); }
    QString getElementAt(int i) const { return items.value(i); }
    java::lang::Object* elementAt(int i) const
    {
        if (i >= 0 && i < static_cast<int>(obj_items.size()))
            return obj_items[static_cast<size_t>(i)];
        return nullptr;
    }
    java::lang::Object* get(int i) const { return elementAt(i); }
    void set(int i, java::lang::Object* o)
    {
        while (items.size() <= i)
        {
            items.append(QString());
            obj_items.push_back(nullptr);
        }
        items[i] = o ? o->toString() : QString();
        obj_items[static_cast<size_t>(i)] = o;
        notify_changed();
    }
    void removeAllElements() { clear(); }
    bool removeElement(java::lang::Object* o)
    {
        for (int i = 0; i < static_cast<int>(obj_items.size()); ++i)
        {
            if (obj_items[static_cast<size_t>(i)] == o)
            {
                items.removeAt(i);
                obj_items.erase(obj_items.begin() + i);
                notify_changed();
                return true;
            }
        }
        return false;
    }
    void setElementAt(const QString& s, int i)
    {
        while (items.size() <= i)
            items.append(QString());
        items[i] = s;
        notify_changed();
    }
};
}
}

namespace java {
namespace swing {

template <class T>
inline awt::event::ActionListener fr_wrap_action(T* l)
{
    if (!l)
        return {};
    return [l](awt::event::ActionEvent e) { l->actionPerformed(e); };
}

class ImageIcon {
public:
    QIcon icon;
    ImageIcon() = default;
    explicit ImageIcon(const QString& resource)
    {
        QString p = resource;
        if (p.startsWith('/'))
            p = ":" + p;
        else if (!p.startsWith(':'))
            p = ":/" + p;
        icon = QIcon(p);
    }
    explicit ImageIcon(const QUrl& u)
        : ImageIcon(u.path().isEmpty() ? u.toString() : u.path())
    {
    }
};

class AbstractButton : public QPushButton {
public:
    std::vector<awt::event::ActionListener> listeners;
    AbstractButton(QWidget* parent = nullptr) : QPushButton(parent)
    {
        setAutoDefault(false);
        setDefault(false);
        setFlat(false);
        setAutoExclusive(false);
        setIconSize(QSize(16, 16));
        setFocusPolicy(Qt::NoFocus);
        setAttribute(Qt::WA_LayoutUsesWidgetRect, true);
        setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        connect(this, &QAbstractButton::clicked, this, [this](bool) {
            awt::event::ActionEvent ev;
            ev.source = this;
            for (auto& l : listeners)
                if (l)
                    l(ev);
        });
    }
    void sync_button_style()
    {
        const bool ic = !icon().isNull();
        const bool tx = !text().isEmpty();
        if (ic && !tx) {
            setFixedSize(26, 26);
            setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        } else {
            setMinimumSize(0, 0);
            setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
            setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        }
    }
    void setText(const QString& t)
    {
        QPushButton::setText(t);
        sync_button_style();
    }
    QString getText() const { return text(); }
    void setToolTipText(const QString& t) { setToolTip(t); }
    void setSelected(bool v) { setChecked(v); }
    bool isSelected() const { return isChecked(); }
    void setEnabled(bool v) { QWidget::setEnabled(v); }
    void setBorderPainted(bool) {}
    void setMargin(const QMargins&) {}
    void setAlignmentX(float) {}
    void setAlignmentY(float) {}
    void setContentAreaFilled(bool) {}
    void setForeground(const QColor& c)
    {
        QPalette pal = palette();
        pal.setColor(QPalette::ButtonText, c);
        pal.setColor(QPalette::WindowText, c);
        pal.setColor(QPalette::Text, c);
        setPalette(pal);
    }
    void addActionListener(awt::event::ActionListener l) { listeners.push_back(std::move(l)); }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
    void setIcon(const ImageIcon& i)
    {
        QPushButton::setIcon(i.icon);
        sync_button_style();
    }
    void setBackground(const QColor& c)
    {
        QPalette pal = palette();
        pal.setColor(QPalette::Button, c);
        pal.setColor(QPalette::Window, c);
        setPalette(pal);
        setAutoFillBackground(true);
    }
};

class JButton : public AbstractButton {
public:
    using AbstractButton::AbstractButton;
    JButton() { sync_button_style(); }
    explicit JButton(const QString& t)
    {
        setText(t);
    }
    explicit JButton(const ImageIcon& i) { setIcon(i); }
};

class JToggleButton : public AbstractButton {
public:
    JToggleButton()
    {
        setCheckable(true);
        setAutoExclusive(false);
    }
    explicit JToggleButton(const ImageIcon& i)
    {
        setCheckable(true);
        setAutoExclusive(false);
        setIcon(i);
    }
};

class JCheckBox : public QCheckBox {
public:
    std::vector<awt::event::ActionListener> listeners;
    JCheckBox()
    {
        connect(this, &QCheckBox::clicked, this, [this](bool) {
            awt::event::ActionEvent ev;
            ev.source = this;
            for (auto& l : listeners)
                if (l)
                    l(ev);
        });
    }
    explicit JCheckBox(const QString& t) : JCheckBox() { setText(t); }
    void setSelected(bool v) { setChecked(v); }
    bool isSelected() const { return isChecked(); }
    void setToolTipText(const QString& t) { setToolTip(t); }
    void addActionListener(awt::event::ActionListener l) { listeners.push_back(std::move(l)); }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
};

class JRadioButton : public QRadioButton {
public:
    std::vector<awt::event::ActionListener> listeners;
    JRadioButton()
    {
        connect(this, &QRadioButton::clicked, this, [this](bool) {
            awt::event::ActionEvent ev;
            ev.source = this;
            for (auto& l : listeners)
                if (l)
                    l(ev);
        });
    }
    explicit JRadioButton(const QString& t) : JRadioButton() { setText(t); }
    void setSelected(bool v) { setChecked(v); }
    bool isSelected() const { return isChecked(); }
    void addActionListener(awt::event::ActionListener l) { listeners.push_back(std::move(l)); }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
    void setToolTipText(const QString& t) { setToolTip(t); }
};

class ButtonGroup : public QButtonGroup {
public:
    void add(QAbstractButton* b) { addButton(b); }
};

class JLabel : public QLabel {
public:
    using QLabel::QLabel;
    JLabel() = default;
    explicit JLabel(const QString& t) : QLabel(t) {}
    void setText(const QString& t)
    {
        java::awt::fr_gui_async(this, [this, t]() { QLabel::setText(t); });
    }
    QString getText() const { return text(); }
    void setAlignmentX(float) {}
    void setPreferredSize(const QSize& s) { QLabel::setMinimumSize(s); }
    void setHorizontalAlignment(int a) { setAlignment(static_cast<Qt::Alignment>(a)); }
    void setBorder(javax::swing::border::Border* b) { if (b) b->apply(this); }
    void setOpaque(bool v) { QLabel::setAutoFillBackground(v); }
    void setToolTipText(const QString& t) { setToolTip(t); }
    void setBackground(const QColor& c)
    {
        QPalette pal = palette();
        pal.setColor(QPalette::Window, c);
        pal.setColor(QPalette::Base, c);
        setPalette(pal);
        setAutoFillBackground(true);
    }
};

class JTextField : public QLineEdit {
public:
    using QLineEdit::QLineEdit;
    explicit JTextField(int columns)
    {
        setColumns(columns);
    }
    void setText(const QString& t)
    {
        java::awt::fr_gui_async(this, [this, t]() { QLineEdit::setText(t); });
    }
    QString getText() const { return text(); }
    void setEditable(bool v) { setReadOnly(!v); }
    static const int CENTER = Qt::AlignCenter;
    void setHorizontalAlignment(int a) { setAlignment(static_cast<Qt::Alignment>(a)); }
    void setPreferredSize(const QSize& s) { QLineEdit::setMinimumSize(s); }
    template <class F>
    void addKeyListener(F f)
    {
        connect(this, &QLineEdit::returnPressed, this, [f]() {
            awt::event::KeyEvent ke;
            ke.ch = QLatin1Char('\n');
            ke.key = awt::event::KeyEvent::VK_ENTER;
            if constexpr (std::is_pointer<F>::value)
                f->keyTyped(ke);
            else
                f(ke);
        });
    }
    template <class F>
    void addFocusListener(F f)
    {
        connect(this, &QLineEdit::editingFinished, this, [f]() {
            awt::event::FocusEvent ev;
            if constexpr (std::is_pointer<F>::value)
                f->focusLost(ev);
        });
    }
    void setColumns(int n) { setMinimumWidth(n * 8); }
};

class JFormattedTextField : public JTextField {
public:
    using JTextField::JTextField;
    JFormattedTextField() = default;
    std::function<QString(double)> fmt_format;
    std::function<double(const QString&)> fmt_parse;
    template <class T>
    explicit JFormattedTextField(T* f)
    {
        if (f) {
            fmt_format = [f](double v) { return f->format(v); };
            fmt_parse = [f](const QString& s) { return f->parse(s); };
        }
    }
    void setValue(int v) { setText(fmt_format ? fmt_format(v) : QString::number(v)); }
    void setValue(double v) { setText(fmt_format ? fmt_format(v) : QString::number(v, 'g', 8)); }
    void setValue(float v) { setValue(static_cast<double>(v)); }
    void setValue(java::lang::Number* p) { setValue(p ? p->doubleValue() : 0.0); }
    void setValue(java::lang::Float* p) { setValue(p ? static_cast<double>(p->floatValue()) : 0.0); }
    void setValue(java::lang::Integer* p) { setValue(p ? p->intValue() : 0); }
    template <class T>
    void setValue(T* p) { setText(p ? p->toString() : QString()); }
    java::lang::Object* getValue() const
    {
        double v = fmt_parse ? fmt_parse(text()) : text().toDouble();
        return new java::lang::Number(v);
    }
};

class JComboBox : public QComboBox {
public:
    std::vector<awt::event::ActionListener> listeners;
    JComboBox()
    {
        connect(this, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
            awt::event::ActionEvent ev;
            ev.source = this;
            for (auto& l : listeners)
                if (l)
                    l(ev);
        });
    }
    void addItem(const QString& t)
    {
        java::awt::fr_gui_sync(this, [this, t]() {
            QComboBox::addItem(t);
            obj_items.push_back(nullptr);
        });
    }
    template <class T>
    void addItem(T* o)
    {
        java::awt::fr_gui_sync(this, [this, o]() {
            obj_items.push_back(o);
            QComboBox::addItem(o ? o->toString() : QString());
        });
    }
    template <class T>
    explicit JComboBox(java::util::Vector<T>* v) : JComboBox()
    {
        if (!v)
            return;
        for (int32_t i = 0; i < v->size(); ++i)
            addItem(v->get(i));
    }
    java::lang::Object* getSelectedItem() const
    {
        int i = currentIndex();
        if (i >= 0 && i < static_cast<int>(obj_items.size()))
            return obj_items[i];
        return nullptr;
    }
    void setSelectedItem(const QString& s) { setCurrentText(s); }
    template <class T>
    void setSelectedItem(T* p)
    {
        if (!p)
            return;
        for (int i = 0; i < static_cast<int>(obj_items.size()); ++i)
        {
            if (obj_items[i] == static_cast<void*>(p))
            {
                setCurrentIndex(i);
                return;
            }
        }
        setCurrentText(p->toString());
    }
    void setSelectedIndex(int i) { setCurrentIndex(i); }
    int getSelectedIndex() const { return currentIndex(); }
    int getItemCount() const { return count(); }
    QString getItemAt(int i) const { return itemText(i); }
    void addActionListener(awt::event::ActionListener l) { listeners.push_back(std::move(l)); }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
    void removeAllItems()
    {
        java::awt::fr_gui_sync(this, [this]() {
            clear();
            obj_items.clear();
        });
    }
    template <class M>
    void setModel(M* m)
    {
        java::awt::fr_gui_sync(this, [this, m]() {
            QSignalBlocker block(this);
            QComboBox::clear();
            obj_items.clear();
            if (!m)
                return;
            for (auto* o : m->items)
            {
                obj_items.push_back(o);
                QComboBox::addItem(o ? o->toString() : QString());
            }
        });
    }
    void setFocusTraversalPolicyProvider(bool) {}
    void setInheritsPopupMenu(bool) {}
    void setOpaque(bool v) { setAutoFillBackground(v); }
    void setPreferredSize(const QSize& s) { QComboBox::setMinimumSize(s); }
    std::vector<java::lang::Object*> obj_items;
};

class JTable : public QTableWidget {
public:
    javax::swing::table::AbstractTableModel* model_ = nullptr;
    javax::swing::table::TableColumnModel col_model_{};
    javax::swing::table::JTableHeader* header_ = nullptr;
    javax::swing::table::TableColumnModel* columnModel = &col_model_;
    javax::swing::DefaultCellEditor* default_editor_ = nullptr;
    void* default_renderer_ = nullptr;
    bool reloading_ = false;
    JTable() { ensure_header(); wire(); }
    explicit JTable(javax::swing::table::AbstractTableModel* m)
    {
        ensure_header();
        wire();
        setModel(m);
    }
    void wire();
    void reload_from_model();
    void reload_cell(int r, int c);
    void apply_column_editor(int col);
    virtual javax::swing::table::JTableHeader* createDefaultTableHeader()
    {
        return new javax::swing::table::JTableHeader();
    }
    void setModel(javax::swing::table::AbstractTableModel* m);
    void setPreferredScrollableViewportSize(const QSize& s)
    {
        setMinimumSize(QSize(qMin(s.width(), 400), qMin(s.height(), 200)));
        resize(s);
    }
    void setDefaultRenderer(java::lang::Class*, void* r) { default_renderer_ = r; reload_from_model(); }
    void setDefaultEditor(java::lang::Class*, void* e);
    QColor getSelectionBackground() const { return palette().color(QPalette::Highlight); }
    QColor getBackground() const { return palette().color(QPalette::Base); }
    javax::swing::table::JTableHeader* getTableHeader()
    {
        ensure_header();
        return header_;
    }
    void setRowHeight(int h) { QTableWidget::verticalHeader()->setDefaultSectionSize(h); }
    void setTableHeader(QHeaderView* h)
    {
        header_ = dynamic_cast<javax::swing::table::JTableHeader*>(h);
        if (h)
            setHorizontalHeader(h);
    }
    void setPreferredSize(const QSize& s) { QTableWidget::resize(s); }
    void setAutoResizeMode(int m)
    {
        if (m == AUTO_RESIZE_OFF)
            horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    }
    javax::swing::table::TableColumnModel* getColumnModel() { return &col_model_; }
    void ensure_header()
    {
        if (header_)
            return;
        header_ = new javax::swing::table::JTableHeader();
        setHorizontalHeader(header_);
    }
    void setSelectionMode(int) { setSelectionBehavior(QAbstractItemView::SelectRows); }
    static const int AUTO_RESIZE_OFF = 0;
    int getSelectedRow() const { return currentRow(); }
    ::java::Array<int32_t> getSelectedRows() const
    {
        auto rows = selectionModel() ? selectionModel()->selectedRows() : QModelIndexList();
        ::java::Array<int32_t> a(rows.size());
        for (int i = 0; i < rows.size(); ++i)
            a[i] = rows[i].row();
        return a;
    }
    java::lang::Object* getValueAt(int r, int c)
    {
        return model_ ? model_->getValueAt(r, c) : nullptr;
    }
};

class JScrollPane : public QScrollArea {
public:
    QSize preferred_size_{};
    bool has_preferred_size_ = false;
    JScrollPane()
    {
        setWidgetResizable(false);
        setAlignment(Qt::AlignLeft | Qt::AlignTop);
    }
    explicit JScrollPane(QWidget* w)
    {
        setWidgetResizable(false);
        setAlignment(Qt::AlignLeft | Qt::AlignTop);
        setViewportView(w);
    }
    JScrollPane(QWidget* w, int, int) : JScrollPane(w) {}
    void setViewportView(QWidget* w)
    {
        setWidget(w);
        const bool table_like = w && qobject_cast<QAbstractItemView*>(w);
        setWidgetResizable(table_like);
        if (w && !table_like) {
            const QSize sh = w->sizeHint();
            if (sh.isValid() && sh.width() > 0 && sh.height() > 0)
                w->resize(sh);
        }
    }
    void setPreferredSize(const QSize& s)
    {
        preferred_size_ = s;
        has_preferred_size_ = true;
        updateGeometry();
    }
    QSize sizeHint() const override
    {
        if (has_preferred_size_ && preferred_size_.isValid())
            return preferred_size_;
        if (widget()) {
            const QSize sh = widget()->sizeHint();
            if (sh.isValid())
                return sh + QSize(24, 24);
        }
        return QSize(320, 240);
    }
    QSize minimumSizeHint() const override { return QSize(200, 150); }
    void setVerifyInputWhenFocusTarget(bool) {}
    javax::swing::JViewport* getViewport()
    {
        vp_.sa = this;
        return &vp_;
    }
    java::awt::Rectangle getViewportBorderBounds() const
    {
        if (!viewport())
            return java::awt::Rectangle(0, 0, 1, 1);
        QRect r = viewport()->rect();
        if (r.width() < 1 || r.height() < 1) {
            const QSize sh = has_preferred_size_ ? preferred_size_ : sizeHint();
            return java::awt::Rectangle(0, 0, qMax(1, sh.width()), qMax(1, sh.height()));
        }
        return java::awt::Rectangle(r);
    }
    int getX() const { return x(); }
    int getY() const { return y(); }
    awt::Container* getParent() const { return dynamic_cast<awt::Container*>(parentWidget()); }
    javax::swing::JViewport vp_{};
};

class JPanel : public awt::Container, public virtual lang::Object {
public:
    QBoxLayout* box = nullptr;
    JPanel(QWidget* parent = nullptr) : awt::Container(parent)
    {
        auto* l = new awt::FlowLayout();
        QWidget::setLayout(l);
        box = l;
    }
    void setLayout(QLayout* l)
    {
        if (!l || layout() == l)
            return;
        QLayout* old = layout();
        if (old)
            delete old;
        QWidget::setLayout(l);
        box = qobject_cast<QBoxLayout*>(l);
    }
    void setOpaque(bool v) { setAutoFillBackground(v); }
    void setBorder(javax::swing::border::Border* b) { if (b) b->apply(this); }
    template <class F>
    void addMouseListener(F f)
    {
        mouse_click_ = f;
        setFocusPolicy(Qt::StrongFocus);
    }
    template <class F>
    void addMouseMotionListener(F f)
    {
        mouse_drag_ = f;
        setMouseTracking(true);
        setFocusPolicy(Qt::StrongFocus);
    }
    template <class F>
    void addKeyListener(F f) { key_fn_ = f; setFocusPolicy(Qt::StrongFocus); }
    template <class F>
    void addMouseWheelListener(F f) { wheel_fn_ = f; }
    std::function<void(awt::event::MouseEvent)> mouse_click_;
    std::function<void(awt::event::MouseEvent)> mouse_drag_;
    std::function<void(awt::event::KeyEvent)> key_fn_;
    std::function<void(awt::event::MouseWheelEvent*)> wheel_fn_;
    int click_count_ = 1;
    qint64 last_press_ms_ = 0;
    QPoint last_press_pt_;
    bool mouse_dragged_since_press_ = false;
    bool press_open_ = false;
    qint64 last_clicked_ms_ = 0;
    QPoint last_click_pt_;
    awt::event::MouseEvent make_mouse_ev(QMouseEvent* e, int id)
    {
        awt::event::MouseEvent ev;
        ev.pt = e->pos();
        ev.id = id;
        Qt::MouseButton b = e->button();
        if (b == Qt::NoButton) {
            if (e->buttons() & Qt::RightButton)
                b = Qt::RightButton;
            else if (e->buttons() & Qt::MiddleButton)
                b = Qt::MiddleButton;
            else if (e->buttons() & Qt::LeftButton)
                b = Qt::LeftButton;
        }
        ev.btn = b == Qt::RightButton ? 3 : (b == Qt::MiddleButton ? 2 : (b == Qt::LeftButton ? 1 : 0));
        ev.popup = ev.btn == 3;
        ev.source = this;
        ev.click_count = click_count_;
        int mods = 0;
        if (e->modifiers() & Qt::ShiftModifier)
            mods |= awt::event::MouseEvent::SHIFT_MASK;
        if (e->modifiers() & Qt::ControlModifier)
            mods |= awt::event::MouseEvent::CTRL_MASK;
        if (e->modifiers() & Qt::AltModifier)
            mods |= awt::event::MouseEvent::ALT_MASK;
        if (e->modifiers() & Qt::MetaModifier)
            mods |= awt::event::MouseEvent::META_MASK;
        ev.modifiers = mods;
        return ev;
    }
protected:
    bool event(QEvent* e) override
    {
        if (e && e->type() == QEvent::MouseButtonDblClick)
            return true;
        return awt::Container::event(e);
    }
    void mousePressEvent(QMouseEvent* e) override
    {
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        if ((e->pos() - last_press_pt_).manhattanLength() < 6 && (now - last_press_ms_) < 400)
            ++click_count_;
        else
            click_count_ = 1;
        last_press_ms_ = now;
        last_press_pt_ = e->pos();
        mouse_dragged_since_press_ = false;
        press_open_ = true;
        requestFocusInWindow();
        if (mouse_click_)
            mouse_click_(make_mouse_ev(e, awt::event::MouseEvent::MOUSE_PRESSED));
    }
    void mouseDoubleClickEvent(QMouseEvent* e) override
    {
        Q_UNUSED(e);
    }
    void mouseReleaseEvent(QMouseEvent* e) override
    {
        const bool had_press = press_open_;
        press_open_ = false;
        if (mouse_click_)
            mouse_click_(make_mouse_ev(e, awt::event::MouseEvent::MOUSE_RELEASED));
        if (!had_press || mouse_dragged_since_press_ || !mouse_click_)
            return;
        if (e->button() == Qt::LeftButton) {
            const qint64 now = QDateTime::currentMSecsSinceEpoch();
            if ((e->pos() - last_click_pt_).manhattanLength() < 6 && (now - last_clicked_ms_) < 400)
                return;
            last_clicked_ms_ = now;
            last_click_pt_ = e->pos();
        }
        mouse_click_(make_mouse_ev(e, awt::event::MouseEvent::MOUSE_CLICKED));
    }
    void mouseMoveEvent(QMouseEvent* e) override
    {
        if (!mouse_drag_)
            return;
        if (e->buttons() != Qt::NoButton) {
            mouse_dragged_since_press_ = true;
            mouse_drag_(make_mouse_ev(e, awt::event::MouseEvent::MOUSE_DRAGGED));
        } else {
            if ((e->pos() - last_press_pt_).manhattanLength() < 1)
                return;
            mouse_drag_(make_mouse_ev(e, awt::event::MouseEvent::MOUSE_MOVED));
        }
    }
    void wheelEvent(QWheelEvent* e) override
    {
        if (wheel_fn_)
        {
            awt::event::MouseWheelEvent we;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            we.pt = e->position().toPoint();
#else
            we.pt = e->pos();
#endif
            we.rot = e->angleDelta().y() > 0 ? -1 : 1;
            we.source = this;
            wheel_fn_(&we);
        }
    }
    void keyPressEvent(QKeyEvent* e) override
    {
        if (!key_fn_)
            return;
        awt::event::KeyEvent ke;
        ke.key = e->key();
        if (e->key() == Qt::Key_Escape)
            ke.ch = QChar(awt::event::KeyEvent::VK_ESCAPE);
        else if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter)
            ke.ch = QChar(awt::event::KeyEvent::VK_ENTER);
        else if (e->key() == Qt::Key_Delete)
            ke.ch = QChar(awt::event::KeyEvent::VK_DELETE);
        else if (e->key() >= Qt::Key_0 && e->key() <= Qt::Key_9 && e->text().isEmpty())
            ke.ch = QChar(QLatin1Char('0' + (e->key() - Qt::Key_0)));
        else if (!e->text().isEmpty())
            ke.ch = e->text().at(0);
        key_fn_(ke);
    }
};

class BoxLayout : public QBoxLayout {
public:
    static const int X_AXIS = 0;
    static const int Y_AXIS = 1;
    BoxLayout(QWidget* target, int axis)
        : QBoxLayout(axis == X_AXIS ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom)
    {
        setSpacing(0);
        setContentsMargins(2, 1, 2, 1);
        setAlignment(Qt::AlignLeft | Qt::AlignTop);
        (void)target;
    }
};

class JMenuItem : public QAction {
public:
    std::vector<awt::event::ActionListener> listeners;
    JMenuItem(QObject* parent = nullptr) : QAction(parent)
    {
        connect(this, &QAction::triggered, this, [this](bool) {
            fire_action();
        });
    }
    void fire_action()
    {
        awt::event::ActionEvent ev;
        ev.source = this;
        for (auto& l : listeners)
            if (l)
                l(ev);
    }
    explicit JMenuItem(const QString& t) : JMenuItem() { setText(t); }
    explicit JMenuItem(const ImageIcon& i) : JMenuItem() { setIcon(i.icon); }
    void setToolTipText(const QString& t) { setToolTip(t); }
    void addActionListener(awt::event::ActionListener l) { listeners.push_back(std::move(l)); }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
    virtual JMenuItem* add(JMenuItem* it) { return it; }
    virtual void addSeparator() {}
    template <class T>
    void add(T*) {}
};

class JMenu : public JMenuItem {
public:
    QMenu* qmenu = nullptr;
    JMenu(QWidget* parent = nullptr) : JMenuItem(parent)
    {
        qmenu = new QMenu();
        qmenu->setWindowFlags(Qt::Popup);
        qmenu->hide();
    }
    explicit JMenu(const QString& t) : JMenu() { setText(t); }
    void setText(const QString& t)
    {
        QAction::setText(t);
        if (qmenu)
            qmenu->setTitle(t);
    }
    QString getText() const { return text(); }
    JMenuItem* add(JMenuItem* it) override
    {
        if (qmenu && it) {
            if (auto* jm = dynamic_cast<JMenu*>(it)) {
                if (jm->qmenu) {
                    jm->qmenu->setTitle(jm->text());
                    jm->setMenu(jm->qmenu);
                    qmenu->addAction(jm);
                    jm->qmenu->setWindowFlags(Qt::Popup);
                    jm->qmenu->hide();
                    return it;
                }
            }
            qmenu->addAction(it);
        }
        return it;
    }
    QAction* add(const QString& t) { return qmenu ? qmenu->addAction(t) : nullptr; }
    void addSeparator() override { if (qmenu) qmenu->addSeparator(); }
    void add(QMenu* sub)
    {
        if (qmenu && sub) {
            sub->setParent(qmenu, Qt::Popup);
            sub->hide();
            qmenu->addMenu(sub);
        }
    }
    JMenuItem* add(JMenuItem* it, int) { return add(it); }
    void setToolTipText(const QString& t)
    {
        setToolTip(t);
        if (qmenu)
            qmenu->setToolTip(t);
    }
    void addActionListener(awt::event::ActionListener l)
    {
        JMenuItem::addActionListener(l);
    }
    template <class T>
    void addActionListener(T* l) { addActionListener(fr_wrap_action(l)); }
    ::java::lang::Class* getClass() const
    {
        static ::java::lang::Class c;
        return &c;
    }
};

class JMenuBar : public QMenuBar {
public:
    JMenuBar(QWidget* parent = nullptr) : QMenuBar(parent)
    {
        setNativeMenuBar(false);
    }
    void add(QMenu* m)
    {
        if (!m)
            return;
        m->setWindowFlags(Qt::Popup);
        QMenuBar::addAction(m->menuAction());
        m->hide();
    }
    void add(class JMenu* m);
    void add(QAction* a) { if (a) QMenuBar::addAction(a); }
};

class JPopupMenu : public QMenu {
public:
    JPopupMenu(QWidget* parent = nullptr) : QMenu(parent)
    {
        setWindowFlags(Qt::Popup);
        hide();
    }
    void show(QWidget* w, int x, int y)
    {
        if (w)
            popup(w->mapToGlobal(QPoint(x, y)));
        else
            popup(QCursor::pos());
    }
    JMenuItem* add(JMenuItem* it)
    {
        if (auto* jm = dynamic_cast<JMenu*>(it)) {
            if (jm->qmenu) {
                jm->qmenu->setTitle(jm->text());
                jm->setMenu(jm->qmenu);
                QMenu::addAction(jm);
                jm->qmenu->setWindowFlags(Qt::Popup);
                jm->qmenu->hide();
                return it;
            }
        }
        QMenu::addAction(it);
        return it;
    }
    void add(QMenu* sub)
    {
        if (!sub)
            return;
        sub->setParent(this, Qt::Popup);
        sub->hide();
        QMenu::addMenu(sub);
    }
    void add(QMenu* sub, int) { add(sub); }
    JMenuItem* add(JMenuItem* it, int)
    {
        return add(it);
    }
    QAction* add(const QString& t) { return QMenu::addAction(t); }
    void addSeparator() { QMenu::addSeparator(); }
};

class JTextPane : public QTextBrowser {
public:
    javax::swing::text::StyledDocument doc_{};
    JTextPane()
    {
        setOpenExternalLinks(false);
        setOpenLinks(false);
        doc_.edit = this;
        connect(this, &QTextBrowser::anchorClicked, this, [this](const QUrl& u) {
            auto it = doc_.components.find(u.toString());
            if (it == doc_.components.end())
                return;
            if (auto* b = qobject_cast<QAbstractButton*>(it.value()))
                b->click();
        });
    }
    javax::swing::text::StyledDocument* getStyledDocument()
    {
        doc_.edit = this;
        return &doc_;
    }
    void setEditable(bool v) { setReadOnly(!v); }
};

class BorderFactory {
public:
    static javax::swing::border::Border* createEmptyBorder()
    {
        return new javax::swing::border::Border();
    }
    static javax::swing::border::Border* createEmptyBorder(int t, int l, int b, int r)
    {
        auto* x = new javax::swing::border::Border();
        x->top = t;
        x->left = l;
        x->bottom = b;
        x->right = r;
        return x;
    }
    static javax::swing::border::Border* createMatteBorder(int t, int l, int b, int r, const QColor& c)
    {
        auto* x = new javax::swing::border::Border();
        x->top = t;
        x->left = l;
        x->bottom = b;
        x->right = r;
        x->matte = c;
        x->is_matte = true;
        return x;
    }
};

struct SwingConstants {
    static const int CENTER = Qt::AlignCenter;
    static const int LEFT = Qt::AlignLeft;
};

class DefaultListModel : public QStringList {
public:
    void addElement(const QString& s) { append(s); }
    void clear() { QStringList::clear(); }
    int size() const { return count(); }
    QString getElementAt(int i) const { return at(i); }
};

class DefaultComboBoxModel : public QStringList {
public:
    void addElement(const QString& s) { append(s); }
};

} // namespace swing

} // namespace java

inline void java::awt::Desktop::browse(const QUrl& u) { QDesktopServices::openUrl(u); }

inline void java::awt::Container::add(QWidget* w, const char* constraint)
{
    if (!w)
        return;
    if (qobject_cast<QHeaderView*>(w))
        return;
    if (auto* bl = dynamic_cast<BorderLayout*>(layout())) {
        bl->addConstrained(w, constraint);
        return;
    }
    auto* lay = layout();
    if (!lay)
    {
        w->setParent(this);
        return;
    }
    QString c = constraint ? QString::fromLatin1(constraint) : QString();
    if (auto* box = qobject_cast<QBoxLayout*>(lay)) {
        if (c.compare(QLatin1String("North"), Qt::CaseInsensitive) == 0)
            box->insertWidget(0, w);
        else
            box->addWidget(w);
        return;
    }
    lay->addWidget(w);
}

namespace javax {
namespace swing {

using BoxLayout = java::swing::BoxLayout;
using SwingConstants = java::swing::SwingConstants;
using JTextField = java::swing::JTextField;
using JTable = java::swing::JTable;
using BorderFactory = java::swing::BorderFactory;
using JTextPane = java::swing::JTextPane;
using JComboBox = java::swing::JComboBox;

struct ListSelectionModel {
    static const int SINGLE_SELECTION = 0;
    static const int MULTIPLE_INTERVAL_SELECTION = 2;
};
struct ScrollPaneConstants {
    static const int HORIZONTAL_SCROLLBAR_NEVER = 31;
    static const int HORIZONTAL_SCROLLBAR_AS_NEEDED = 30;
    static const int VERTICAL_SCROLLBAR_AS_NEEDED = 20;
};

class DefaultComboBoxModel {
public:
    std::vector<java::lang::Object*> items;
    DefaultComboBoxModel() = default;
    template <class T>
    explicit DefaultComboBoxModel(java::Array<T> a)
    {
        if (a.is_null)
            return;
        for (int i = 0; i < a.length; ++i)
            items.push_back(a[i]);
    }
    template <class T>
    explicit DefaultComboBoxModel(java::util::Vector<T>* v)
    {
        if (!v)
            return;
        for (int32_t i = 0; i < v->size(); ++i)
            items.push_back(v->get(i));
    }
};

using ComboBoxModel = DefaultComboBoxModel;

}
}

#endif
