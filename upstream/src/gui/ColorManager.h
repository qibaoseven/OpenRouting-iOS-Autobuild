#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class ColorManager : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777256LL;
    ColorManager(gui::BoardFrame* p_board_frame);
    virtual void set_table_models(boardgraphics::GraphicsContext* p_graphics_context);
    static java::swing::JScrollPane* init_color_table(java::swing::JTable* p_color_table, java::util::Locale p_locale);
    static void setUpColorEditor(java::swing::JTable* p_table, java::util::Locale p_locale);
    java::swing::JTable* item_color_table = nullptr;
    java::swing::JTable* other_color_table = nullptr;
    ColorManager() = default;
    virtual ~ColorManager() = default;
};
class ColorManager_ColorRenderer : public java::swing::JLabel, public virtual javax::swing::table::TableCellRenderer {
public:
    javax::swing::border::Border* unselectedBorder = nullptr;
    javax::swing::border::Border* selectedBorder = nullptr;
    bool isBordered = false;
    ColorManager_ColorRenderer(bool p_is_bordered);
    virtual QColor rendererBackground(java::lang::Object* v, bool selected = false);
    virtual designformats::specctra::Component* getTableCellRendererComponent(java::swing::JTable* p_table, java::lang::Object* p_color, bool p_is_selected, bool p_has_focus, int32_t p_row, int32_t p_column);
    ColorManager_ColorRenderer();
    virtual ~ColorManager_ColorRenderer() = default;
};
class ColorManager_ColorEditor : public javax::swing::DefaultCellEditor {
public:
    java::awt::Color currentColor{};
    ColorManager_ColorEditor(java::swing::JButton* b);
    virtual void fireEditingStopped();
    virtual java::lang::Object* getCellEditorValue();
    virtual void prepareForEdit(java::lang::Object* value, int row, int col);
    virtual designformats::specctra::Component* getTableCellEditorComponent(java::swing::JTable* table, java::lang::Object* value, bool isSelected, int32_t row, int32_t column);
    ColorManager_ColorEditor();
    virtual ~ColorManager_ColorEditor() = default;
};
}
