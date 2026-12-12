#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "boardgraphics/ColorTableModel.h"
namespace boardgraphics {
class ItemColorTableModel : public boardgraphics::ColorTableModel {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777239LL;
    ItemColorTableModel(board::LayerStructure* p_layer_structure, java::util::Locale p_locale);
    ItemColorTableModel(java::io::ObjectInputStream* p_stream);
    ItemColorTableModel(boardgraphics::ItemColorTableModel* p_item_color_model);
    virtual int32_t getColumnCount();
    virtual int32_t getRowCount();
    virtual QString getColumnName(int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    virtual bool isCellEditable(int32_t p_row, int32_t p_col);
    virtual java::Array<java::awt::Color> get_trace_colors(bool p_fixed);
    virtual java::Array<java::awt::Color> get_via_colors(bool p_fixed);
    virtual java::Array<java::awt::Color> get_pin_colors();
    virtual java::Array<java::awt::Color> get_conduction_colors();
    virtual java::Array<java::awt::Color> get_obstacle_colors();
    virtual java::Array<java::awt::Color> get_via_obstacle_colors();
    virtual java::Array<java::awt::Color> get_place_obstacle_colors();
    virtual void set_trace_colors(java::Array<java::awt::Color> p_color_arr, bool p_fixed);
    virtual void set_via_colors(java::Array<java::awt::Color> p_color_arr, bool p_fixed);
    virtual void set_pin_colors(java::Array<java::awt::Color> p_color_arr);
    virtual void set_conduction_colors(java::Array<java::awt::Color> p_color_arr);
    virtual void set_keepout_colors(java::Array<java::awt::Color> p_color_arr);
    virtual void set_via_keepout_colors(java::Array<java::awt::Color> p_color_arr);
    virtual void set_place_keepout_colors(java::Array<java::awt::Color> p_color_arr);
    virtual void set_colors(int32_t p_item_type, java::Array<java::awt::Color> p_color_arr);
    virtual void precalulate_item_colors();
    bool item_colors_precalculated = false;
    java::Array<java::Array<java::awt::Color>> precalculated_item_colors{};
    using boardgraphics::ColorTableModel::setValueAt;
    using boardgraphics::ColorTableModel::getRowCount;
    ItemColorTableModel();
    virtual ~ItemColorTableModel() = default;
};
class ItemColorTableModel_ColumnNames : public java::lang::Enum {
public:
    static boardgraphics::ItemColorTableModel_ColumnNames* LAYER;
    static boardgraphics::ItemColorTableModel_ColumnNames* TRACES;
    static boardgraphics::ItemColorTableModel_ColumnNames* FIXED_TRACES;
    static boardgraphics::ItemColorTableModel_ColumnNames* VIAS;
    static boardgraphics::ItemColorTableModel_ColumnNames* FIXED_VIAS;
    static boardgraphics::ItemColorTableModel_ColumnNames* PINS;
    static boardgraphics::ItemColorTableModel_ColumnNames* CONDUCTION_AREAS;
    static boardgraphics::ItemColorTableModel_ColumnNames* KEEPOUTS;
    static boardgraphics::ItemColorTableModel_ColumnNames* VIA_KEEPOUTS;
    static boardgraphics::ItemColorTableModel_ColumnNames* PLACE_KEEPOUTS;
    static java::Array<boardgraphics::ItemColorTableModel_ColumnNames*> values();
    ItemColorTableModel_ColumnNames(QString p_name, int32_t p_ord = 0);
    virtual ~ItemColorTableModel_ColumnNames() = default;
};
}
