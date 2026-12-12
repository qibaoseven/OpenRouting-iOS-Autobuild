#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "boardgraphics/ColorTableModel.h"
namespace boardgraphics {
class OtherColorTableModel : public boardgraphics::ColorTableModel {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777238LL;
    static bool whiteBackground;
    OtherColorTableModel(java::util::Locale p_locale);
    OtherColorTableModel(java::io::ObjectInputStream* p_stream);
    OtherColorTableModel(boardgraphics::OtherColorTableModel* p_item_color_model);
    virtual int32_t getColumnCount();
    virtual QString getColumnName(int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual java::awt::Color get_background_color();
    virtual java::awt::Color get_hilight_color();
    virtual java::awt::Color get_incomplete_color();
    virtual java::awt::Color get_outline_color();
    virtual java::awt::Color get_violations_color();
    virtual java::awt::Color get_component_color(bool p_front);
    virtual java::awt::Color get_length_matching_area_color();
    virtual void set_background_color(java::awt::Color p_color);
    virtual void set_hilight_color(java::awt::Color p_color);
    virtual void set_incomplete_color(java::awt::Color p_color);
    virtual void set_violations_color(java::awt::Color p_color);
    virtual void set_outline_color(java::awt::Color p_color);
    virtual void set_component_color(java::awt::Color p_color, bool p_front);
    virtual void set_length_matching_area_color(java::awt::Color p_color);
    OtherColorTableModel() = default;
    virtual ~OtherColorTableModel() = default;
};
class OtherColorTableModel_ColumnNames : public java::lang::Enum {
public:
    static boardgraphics::OtherColorTableModel_ColumnNames* BACKGROUND;
    static boardgraphics::OtherColorTableModel_ColumnNames* HIGHLIGHT;
    static boardgraphics::OtherColorTableModel_ColumnNames* INCOMPLETES;
    static boardgraphics::OtherColorTableModel_ColumnNames* VIOLATIONS;
    static boardgraphics::OtherColorTableModel_ColumnNames* OUTLINE;
    static boardgraphics::OtherColorTableModel_ColumnNames* COMPONENT_FRONT;
    static boardgraphics::OtherColorTableModel_ColumnNames* COMPONENT_BACK;
    static boardgraphics::OtherColorTableModel_ColumnNames* LENGTH_MATCHING_AREA;
    static java::Array<boardgraphics::OtherColorTableModel_ColumnNames*> values();
    OtherColorTableModel_ColumnNames(QString p_name, int32_t p_ord = 0);
    virtual ~OtherColorTableModel_ColumnNames() = default;
};
}
