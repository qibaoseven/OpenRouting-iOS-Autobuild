#include "boardgraphics/ColorTableModel.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
ColorTableModel::ColorTableModel(int32_t p_row_count, java::util::Locale p_locale) {
    (java::fr_assign(this->data, java::Array<java::Array<java::lang::Object*>>(p_row_count)));
    (java::fr_assign(this->locale, p_locale));
}

ColorTableModel::ColorTableModel(java::io::ObjectInputStream* p_stream) {
    (java::fr_assign(this->data, java::array_cast<java::Array<java::lang::Object*>>(p_stream->readObject())));
    (java::fr_assign(this->locale, static_cast<java::util::Locale>(p_stream->readObject())));
}

int32_t ColorTableModel::getRowCount() {
    return java::fr_num(data.length);
}

java::lang::Object* ColorTableModel::getValueAt(int32_t p_row, int32_t p_col) {
    return java::narrow<java::lang::Object*>(this->data[p_row][p_col]);
}

void ColorTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    (java::fr_assign(this->data[p_row][p_col], p_value));
    this->fireTableCellUpdated(p_row, p_col);
}

java::lang::Class* ColorTableModel::getColumnClass(int32_t p_c) {
    return java::narrow<java::lang::Class*>(this->getValueAt(java::fr_num(0), java::fr_num(p_c))->getClass());
}

void ColorTableModel::write_object(java::io::ObjectOutputStream* p_stream) {
    p_stream->writeObject(this->data);
    p_stream->writeObject(this->locale);
}
}
