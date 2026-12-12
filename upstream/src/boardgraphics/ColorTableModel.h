#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace boardgraphics {
class ColorTableModel : public javax::swing::table::AbstractTableModel {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777242LL;
    ColorTableModel(int32_t p_row_count, java::util::Locale p_locale);
    ColorTableModel(java::io::ObjectInputStream* p_stream);
    virtual int32_t getRowCount();
    virtual java::lang::Object* getValueAt(int32_t p_row, int32_t p_col);
    virtual void setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col);
    virtual java::lang::Class* getColumnClass(int32_t p_c);
    virtual void write_object(java::io::ObjectOutputStream* p_stream);
    java::Array<java::Array<java::lang::Object*>> data{};
    java::util::Locale locale{};
    ColorTableModel() = default;
    virtual ~ColorTableModel() = default;
};
}
