#include "boardgraphics/OtherColorTableModel.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
bool OtherColorTableModel::whiteBackground = false;

OtherColorTableModel::OtherColorTableModel(java::util::Locale p_locale) : boardgraphics::ColorTableModel(1, p_locale) {
    (java::fr_assign(data[0], java::Array<java::awt::Color>(boardgraphics::OtherColorTableModel_ColumnNames::values()->length)));
    java::Array<java::lang::Object*> curr_row = data[0];
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::BACKGROUND->ordinal()], java::awt::Color(0, 0, 0)));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::HIGHLIGHT->ordinal()], java::awt::Color(230, 255, 255)));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::INCOMPLETES->ordinal()], java::awt::Color::white));
    if (this->whiteBackground) {
        (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::BACKGROUND->ordinal()], java::awt::Color(255, 255, 255)));
        (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::HIGHLIGHT->ordinal()], java::awt::Color(0, 235, 255)));
        (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::INCOMPLETES->ordinal()], java::awt::Color::black));
    }
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::OUTLINE->ordinal()], java::awt::Color(100, 150, 255)));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::VIOLATIONS->ordinal()], java::awt::Color::magenta));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_FRONT->ordinal()], java::awt::Color::blue));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_BACK->ordinal()], java::awt::Color::red));
    (java::fr_assign(curr_row[boardgraphics::OtherColorTableModel_ColumnNames::LENGTH_MATCHING_AREA->ordinal()], java::awt::Color::green));
}

OtherColorTableModel::OtherColorTableModel(java::io::ObjectInputStream* p_stream) : boardgraphics::ColorTableModel(p_stream) {

}

OtherColorTableModel::OtherColorTableModel(boardgraphics::OtherColorTableModel* p_item_color_model) : boardgraphics::ColorTableModel(p_item_color_model->data->length, p_item_color_model->locale) {
    for (int32_t i = 0; (java::fr_cmp(i, this->data.length) < 0); ++i) {
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>(p_item_color_model->data[i].length)));
        java::arraycopy(p_item_color_model->data[i], 0, this->data[i], 0, this->data[i].length);
    }
}

int32_t OtherColorTableModel::getColumnCount() {
    return java::fr_num(boardgraphics::OtherColorTableModel_ColumnNames::values()->length);
}

QString OtherColorTableModel::getColumnName(int32_t p_col) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x67\x72\x61\x70\x68\x69\x63\x73\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x43\x6f\x6c\x6f\x72\x54\x61\x62\x6c\x65\x4d\x6f\x64\x65\x6c", 39), this->locale);
    return resources.getString(boardgraphics::OtherColorTableModel_ColumnNames::values()[p_col]->toString());
}

bool OtherColorTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num(true);
}

java::awt::Color OtherColorTableModel::get_background_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::BACKGROUND->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_hilight_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::HIGHLIGHT->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_incomplete_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::INCOMPLETES->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_outline_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::OUTLINE->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_violations_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::VIOLATIONS->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_component_color(bool p_front) {
    if (p_front) {
        return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_FRONT->ordinal()]);
    }
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_BACK->ordinal()]);
}

java::awt::Color OtherColorTableModel::get_length_matching_area_color() {
    return java::awt::Color(data[0][boardgraphics::OtherColorTableModel_ColumnNames::LENGTH_MATCHING_AREA->ordinal()]);
}

void OtherColorTableModel::set_background_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::BACKGROUND->ordinal()], p_color));
}

void OtherColorTableModel::set_hilight_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::HIGHLIGHT->ordinal()], p_color));
}

void OtherColorTableModel::set_incomplete_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::INCOMPLETES->ordinal()], p_color));
}

void OtherColorTableModel::set_violations_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::VIOLATIONS->ordinal()], p_color));
}

void OtherColorTableModel::set_outline_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::OUTLINE->ordinal()], p_color));
}

void OtherColorTableModel::set_component_color(java::awt::Color p_color, bool p_front) {
    if (p_front) {
        (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_FRONT->ordinal()], p_color));
    } else {
        (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::COMPONENT_BACK->ordinal()], p_color));
    }
}

void OtherColorTableModel::set_length_matching_area_color(java::awt::Color p_color) {
    (java::fr_assign(data[0][boardgraphics::OtherColorTableModel_ColumnNames::LENGTH_MATCHING_AREA->ordinal()], p_color));
}

OtherColorTableModel_ColumnNames::OtherColorTableModel_ColumnNames(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::BACKGROUND = new OtherColorTableModel_ColumnNames(QString::fromUtf8("BACKGROUND"), 0);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::HIGHLIGHT = new OtherColorTableModel_ColumnNames(QString::fromUtf8("HIGHLIGHT"), 1);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::INCOMPLETES = new OtherColorTableModel_ColumnNames(QString::fromUtf8("INCOMPLETES"), 2);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::VIOLATIONS = new OtherColorTableModel_ColumnNames(QString::fromUtf8("VIOLATIONS"), 3);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::OUTLINE = new OtherColorTableModel_ColumnNames(QString::fromUtf8("OUTLINE"), 4);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::COMPONENT_FRONT = new OtherColorTableModel_ColumnNames(QString::fromUtf8("COMPONENT_FRONT"), 5);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::COMPONENT_BACK = new OtherColorTableModel_ColumnNames(QString::fromUtf8("COMPONENT_BACK"), 6);

boardgraphics::OtherColorTableModel_ColumnNames* OtherColorTableModel_ColumnNames::LENGTH_MATCHING_AREA = new OtherColorTableModel_ColumnNames(QString::fromUtf8("LENGTH_MATCHING_AREA"), 7);

java::Array<boardgraphics::OtherColorTableModel_ColumnNames*> OtherColorTableModel_ColumnNames::values() {
    java::Array<boardgraphics::OtherColorTableModel_ColumnNames*> a(8);
    a[0] = BACKGROUND;
    a[1] = HIGHLIGHT;
    a[2] = INCOMPLETES;
    a[3] = VIOLATIONS;
    a[4] = OUTLINE;
    a[5] = COMPONENT_FRONT;
    a[6] = COMPONENT_BACK;
    a[7] = LENGTH_MATCHING_AREA;
    return a;
}
}
