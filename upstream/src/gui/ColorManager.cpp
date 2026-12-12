#include "gui/ColorManager.h"
#include "gui/fr_package.h"
#include <QtWidgets/QAbstractButton>
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"

namespace gui {
ColorManager::ColorManager(gui::BoardFrame* p_board_frame) {
    boardgraphics::GraphicsContext* graphics_context = p_board_frame->board_panel->board_handling->graphics_context;
    java::util::ResourceBundle resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    this->setTitle(resources.getString(QStringLiteral("color_manager")));
    auto* lay = new QVBoxLayout(this);
    int32_t textfield_height = 17;
    int32_t table_width = 1100;
    int32_t item_color_table_height = graphics_context->item_color_table->getRowCount() * textfield_height;
    this->item_color_table = new java::swing::JTable(graphics_context->item_color_table);
    item_color_table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, item_color_table_height));
    lay->addWidget(this->init_color_table(this->item_color_table, p_board_frame->get_locale()));
    this->other_color_table = new java::swing::JTable(graphics_context->other_color_table);
    this->other_color_table->setPreferredScrollableViewportSize(java::awt::Dimension(table_width, textfield_height));
    lay->addWidget(this->init_color_table(this->other_color_table, p_board_frame->get_locale()));
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowDisplay_Colors"));
    this->pack();
    this->setResizable(false);
}

void ColorManager::set_table_models(boardgraphics::GraphicsContext* p_graphics_context) {
    this->item_color_table->setModel(p_graphics_context->item_color_table);
    this->other_color_table->setModel(p_graphics_context->other_color_table);
}

java::swing::JScrollPane* ColorManager::init_color_table(java::swing::JTable* p_color_table, java::util::Locale p_locale) {
    java::swing::JScrollPane* scroll_pane = java::narrow<java::swing::JScrollPane*>(new java::swing::JScrollPane(p_color_table));
    p_color_table->setDefaultRenderer(nullptr, new gui::ColorManager_ColorRenderer(true));
    ColorManager::setUpColorEditor(java::narrow<java::swing::JTable*>(p_color_table), java::fr_deref(p_locale));
    return java::narrow<java::swing::JScrollPane*>(scroll_pane);
}

void ColorManager::setUpColorEditor(java::swing::JTable* p_table, java::util::Locale p_locale) {
    java::swing::JButton* button = java::narrow<java::swing::JButton*>(new java::swing::JButton());
    button->setBackground(java::awt::Color::white);
    button->setBorderPainted(false);
    button->setMargin(QMargins(0, 0, 0, 0));
    gui::ColorManager_ColorEditor* colorEditor = java::narrow<gui::ColorManager_ColorEditor*>(new gui::ColorManager_ColorEditor(button));
    p_table->setDefaultEditor(nullptr, colorEditor);
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_locale);
    button->addActionListener([=](java::awt::event::ActionEvent) {
        QColor start = colorEditor->currentColor;
        QColor chosen = gui_headless() ? start : QColorDialog::getColor(start, button, resources.getString(QStringLiteral("pick_a_color")));
        if (chosen.isValid())
            colorEditor->currentColor = chosen;
        button->setBackground(colorEditor->currentColor);
    });
}

ColorManager_ColorRenderer::ColorManager_ColorRenderer(bool p_is_bordered) : java::swing::JLabel() {
    this->unselectedBorder = nullptr;
    this->selectedBorder = nullptr;
    this->isBordered = true;
    (java::fr_assign(this->isBordered, p_is_bordered));
    this->setOpaque(true);
}

ColorManager_ColorRenderer::ColorManager_ColorRenderer() {
    this->unselectedBorder = nullptr;
    this->selectedBorder = nullptr;
    this->isBordered = true;
}

designformats::specctra::Component* ColorManager_ColorRenderer::getTableCellRendererComponent(java::swing::JTable* p_table, java::lang::Object* p_color, bool p_is_selected, bool p_has_focus, int32_t p_row, int32_t p_column) {
    this->setBackground(static_cast<java::awt::Color>(p_color));
    if (this->isBordered) {
        if (p_is_selected) {
            if (java::fr_eq(this->selectedBorder, nullptr)) {
                (java::fr_assign(this->selectedBorder, java::swing::BorderFactory::createMatteBorder(2, 5, 2, 5, p_table->getSelectionBackground())));
            }
            this->setBorder(this->selectedBorder);
        } else {
            if (java::fr_eq(this->unselectedBorder, nullptr)) {
                (java::fr_assign(this->unselectedBorder, java::swing::BorderFactory::createMatteBorder(2, 5, 2, 5, p_table->getBackground())));
            }
            this->setBorder(this->unselectedBorder);
        }
    }
    return java::narrow<designformats::specctra::Component*>(this);
}

QColor ColorManager_ColorRenderer::rendererBackground(java::lang::Object* v, bool)
{
    QColor c;
    if (java::awt::color_from_object(v, &c))
        return c;
    return QColor();
}

ColorManager_ColorEditor::ColorManager_ColorEditor(java::swing::JButton* b) : javax::swing::DefaultCellEditor(new java::swing::JCheckBox()) {
    this->currentColor = nullptr;
    (java::fr_assign(editorComponent, b));
    this->setClickCountToStart(1);
    b->addActionListener([this](java::awt::event::ActionEvent e) {
    this->fireEditingStopped();
            });
}

ColorManager_ColorEditor::ColorManager_ColorEditor() {
    this->currentColor = nullptr;
}

void ColorManager_ColorEditor::fireEditingStopped() {
    javax::swing::DefaultCellEditor::fireEditingStopped();
}

java::lang::Object* ColorManager_ColorEditor::getCellEditorValue() {
    return java::awt::box_color(this->currentColor);
}

void ColorManager_ColorEditor::prepareForEdit(java::lang::Object* value, int, int) {
    (java::fr_assign(this->currentColor, static_cast<java::awt::Color>(value)));
    if (auto* w = qobject_cast<QWidget*>(editorComponent)) {
        QPalette pal = w->palette();
        pal.setColor(QPalette::Button, this->currentColor);
        pal.setColor(QPalette::Window, this->currentColor);
        w->setPalette(pal);
        w->setAutoFillBackground(true);
    }
}

designformats::specctra::Component* ColorManager_ColorEditor::getTableCellEditorComponent(java::swing::JTable* table, java::lang::Object* value, bool isSelected, int32_t row, int32_t column) {
    java::narrow<java::swing::JButton*>(editorComponent)->setText(value ? value->toString() : QString());
    (java::fr_assign(this->currentColor, static_cast<java::awt::Color>(value)));
    return java::narrow<designformats::specctra::Component*>(editorComponent);
}
}
