#include "boardgraphics/ItemColorTableModel.h"
#include "boardgraphics/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
ItemColorTableModel::ItemColorTableModel(board::LayerStructure* p_layer_structure, java::util::Locale p_locale) : boardgraphics::ColorTableModel(p_layer_structure->arr->length, p_locale) {
    this->item_colors_precalculated = false;
    this->precalculated_item_colors = nullptr;
    int32_t row_count = java::fr_num(p_layer_structure->arr.length);
    int32_t item_type_count = java::fr_num((boardgraphics::ItemColorTableModel_ColumnNames::values()->length - 1));
    int32_t signal_layer_no = java::fr_num(0);
    for (int32_t layer = 0; (java::fr_cmp(layer, row_count) < 0); ++layer) {
        bool is_signal_layer = java::fr_num(p_layer_structure->arr[layer]->is_signal);
        (java::fr_assign(data[layer], java::Array<java::lang::Object*>((item_type_count + 1))));
        java::Array<java::lang::Object*> curr_row = data[layer];
        (java::fr_assign(curr_row[0], p_layer_structure->arr[layer]->name));
        if (java::fr_eq(layer, 0)) {
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PINS->ordinal()], java::awt::Color(150, 50, 0)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color::red));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::CONDUCTION_AREAS->ordinal()], java::awt::Color(0, 150, 0)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::KEEPOUTS->ordinal()], java::awt::Color(0, 110, 110)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS->ordinal()], java::awt::Color(150, 50, 0)));
        } else         if (java::fr_eq(layer, (row_count - 1))) {
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PINS->ordinal()], java::awt::Color(160, 80, 0)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color::blue));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::CONDUCTION_AREAS->ordinal()], java::awt::Color(100, 100, 0)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::KEEPOUTS->ordinal()], java::awt::Color(0, 100, 160)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS->ordinal()], java::awt::Color(160, 80, 0)));
        } else {
            if (is_signal_layer) {
                int32_t different_inner_colors = java::fr_num(6);
                int32_t remainder = java::fr_num(java::fr_mod(signal_layer_no, different_inner_colors));
                if (java::fr_eq(java::fr_mod(remainder, different_inner_colors), 1)) {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color::GREEN));
                } else                 if (java::fr_eq(java::fr_mod(remainder, different_inner_colors), 2)) {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color::YELLOW));
                } else                 if (java::fr_eq(java::fr_mod(remainder, different_inner_colors), 3)) {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color(200, 100, 255)));
                } else                 if (java::fr_eq(java::fr_mod(remainder, different_inner_colors), 4)) {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color(255, 150, 150)));
                } else                 if (java::fr_eq(java::fr_mod(remainder, different_inner_colors), 5)) {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color(100, 150, 0)));
                } else {
                    (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color(0, 200, 255)));
                }
            } else {
                (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()], java::awt::Color::BLACK));
            }
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PINS->ordinal()], java::awt::Color(255, 150, 0)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::CONDUCTION_AREAS->ordinal()], java::awt::Color(0, 200, 60)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::KEEPOUTS->ordinal()], java::awt::Color(0, 200, 200)));
            (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS->ordinal()], java::awt::Color(150, 50, 0)));
        }
        (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::VIAS->ordinal()], java::awt::Color(200, 200, 0)));
        (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::FIXED_VIAS->ordinal()], curr_row[boardgraphics::ItemColorTableModel_ColumnNames::VIAS->ordinal()]));
        (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::FIXED_TRACES->ordinal()], curr_row[boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()]));
        (java::fr_assign(curr_row[boardgraphics::ItemColorTableModel_ColumnNames::VIA_KEEPOUTS->ordinal()], java::awt::Color(100, 100, 100)));
        if (is_signal_layer) {
            ++signal_layer_no;
        }
    }
}

ItemColorTableModel::ItemColorTableModel(java::io::ObjectInputStream* p_stream) : boardgraphics::ColorTableModel(p_stream) {
    this->item_colors_precalculated = false;
    this->precalculated_item_colors = nullptr;

}

ItemColorTableModel::ItemColorTableModel(boardgraphics::ItemColorTableModel* p_item_color_model) : boardgraphics::ColorTableModel(p_item_color_model->data->length, p_item_color_model->locale) {
    this->item_colors_precalculated = false;
    this->precalculated_item_colors = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, this->data.length) < 0); ++i) {
        (java::fr_assign(this->data[i], java::Array<java::lang::Object*>(p_item_color_model->data[i].length)));
        java::arraycopy(p_item_color_model->data[i], 0, this->data[i], 0, this->data[i].length);
    }
}

ItemColorTableModel::ItemColorTableModel() {
    this->item_colors_precalculated = false;
    this->precalculated_item_colors = nullptr;
}

int32_t ItemColorTableModel::getColumnCount() {
    return java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::values()->length);
}

int32_t ItemColorTableModel::getRowCount() {
    return java::fr_num(data.length);
}

QString ItemColorTableModel::getColumnName(int32_t p_col) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x67\x72\x61\x70\x68\x69\x63\x73\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x43\x6f\x6c\x6f\x72\x54\x61\x62\x6c\x65\x4d\x6f\x64\x65\x6c", 39), this->locale);
    return resources.getString(boardgraphics::ItemColorTableModel_ColumnNames::values()[p_col]->toString());
}

void ItemColorTableModel::setValueAt(java::lang::Object* p_value, int32_t p_row, int32_t p_col) {
    boardgraphics::ColorTableModel::setValueAt(p_value, p_row, p_col);
    (java::fr_assign(this->item_colors_precalculated, false));
}

bool ItemColorTableModel::isCellEditable(int32_t p_row, int32_t p_col) {
    return java::fr_num((java::fr_cmp(p_col, 1) >= 0));
}

java::Array<java::awt::Color> ItemColorTableModel::get_trace_colors(bool p_fixed) {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    java::Array<java::awt::Color> result;
    if (p_fixed) {
        (java::fr_assign(result, this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::FIXED_TRACES->ordinal() - 1)]));
    } else {
        (java::fr_assign(result, this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal() - 1)]));
    }
    return result;
}

java::Array<java::awt::Color> ItemColorTableModel::get_via_colors(bool p_fixed) {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    java::Array<java::awt::Color> result;
    if (p_fixed) {
        (java::fr_assign(result, this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::FIXED_VIAS->ordinal() - 1)]));
    } else {
        (java::fr_assign(result, this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::VIAS->ordinal() - 1)]));
    }
    return result;
}

java::Array<java::awt::Color> ItemColorTableModel::get_pin_colors() {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    return this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::PINS->ordinal() - 1)];
}

java::Array<java::awt::Color> ItemColorTableModel::get_conduction_colors() {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    return this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::CONDUCTION_AREAS->ordinal() - 1)];
}

java::Array<java::awt::Color> ItemColorTableModel::get_obstacle_colors() {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    return this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::KEEPOUTS->ordinal() - 1)];
}

java::Array<java::awt::Color> ItemColorTableModel::get_via_obstacle_colors() {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    return this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::VIA_KEEPOUTS->ordinal() - 1)];
}

java::Array<java::awt::Color> ItemColorTableModel::get_place_obstacle_colors() {
    if (!this->item_colors_precalculated) {
        this->precalulate_item_colors();
    }
    return this->precalculated_item_colors[(boardgraphics::ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS->ordinal() - 1)];
}

void ItemColorTableModel::set_trace_colors(java::Array<java::awt::Color> p_color_arr, bool p_fixed) {
    if (p_fixed) {
        this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::FIXED_TRACES->ordinal()), p_color_arr);
    } else {
        this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::TRACES->ordinal()), p_color_arr);
    }
}

void ItemColorTableModel::set_via_colors(java::Array<java::awt::Color> p_color_arr, bool p_fixed) {
    if (p_fixed) {
        this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::FIXED_VIAS->ordinal()), p_color_arr);
    } else {
        this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::VIAS->ordinal()), p_color_arr);
    }
}

void ItemColorTableModel::set_pin_colors(java::Array<java::awt::Color> p_color_arr) {
    this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::PINS->ordinal()), p_color_arr);
}

void ItemColorTableModel::set_conduction_colors(java::Array<java::awt::Color> p_color_arr) {
    this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::CONDUCTION_AREAS->ordinal()), p_color_arr);
}

void ItemColorTableModel::set_keepout_colors(java::Array<java::awt::Color> p_color_arr) {
    this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::KEEPOUTS->ordinal()), p_color_arr);
}

void ItemColorTableModel::set_via_keepout_colors(java::Array<java::awt::Color> p_color_arr) {
    this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::VIA_KEEPOUTS->ordinal()), p_color_arr);
}

void ItemColorTableModel::set_place_keepout_colors(java::Array<java::awt::Color> p_color_arr) {
    this->set_colors(java::fr_num(boardgraphics::ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS->ordinal()), p_color_arr);
}

void ItemColorTableModel::set_colors(int32_t p_item_type, java::Array<java::awt::Color> p_color_arr) {
    for (int32_t layer = 0; (java::fr_cmp(layer, (this->data.length - 1)) < 0); ++layer) {
        int32_t color_index = java::fr_num(java::fr_mod(layer, p_color_arr.length));
        (java::fr_assign(this->data[layer][p_item_type], p_color_arr[color_index]));
    }
    (java::fr_assign(data[(this->data.length - 1)][p_item_type], p_color_arr[(p_color_arr.length - 1)]));
    (java::fr_assign(this->item_colors_precalculated, false));
}

void ItemColorTableModel::precalulate_item_colors() {
    (java::fr_assign(this->precalculated_item_colors, java::Array<java::Array<java::awt::Color>>((boardgraphics::ItemColorTableModel_ColumnNames::values()->length - 1))));
    for (int32_t i = 0; (java::fr_cmp(i, precalculated_item_colors.length) < 0); ++i) {
        (java::fr_assign(this->precalculated_item_colors[i], java::Array<java::awt::Color>(data.length)));
        java::Array<java::awt::Color> curr_row = this->precalculated_item_colors[i];
        for (int32_t j = 0; (java::fr_cmp(j, data.length) < 0); ++j) {
            (java::fr_assign(curr_row[j], static_cast<java::awt::Color>(this->getValueAt(java::fr_num(j), java::fr_num((i + 1))))));
        }
    }
    (java::fr_assign(this->item_colors_precalculated, true));
}

ItemColorTableModel_ColumnNames::ItemColorTableModel_ColumnNames(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::LAYER = new ItemColorTableModel_ColumnNames(QString::fromUtf8("LAYER"), 0);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::TRACES = new ItemColorTableModel_ColumnNames(QString::fromUtf8("TRACES"), 1);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::FIXED_TRACES = new ItemColorTableModel_ColumnNames(QString::fromUtf8("FIXED_TRACES"), 2);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::VIAS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("VIAS"), 3);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::FIXED_VIAS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("FIXED_VIAS"), 4);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::PINS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("PINS"), 5);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::CONDUCTION_AREAS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("CONDUCTION_AREAS"), 6);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::KEEPOUTS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("KEEPOUTS"), 7);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::VIA_KEEPOUTS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("VIA_KEEPOUTS"), 8);

boardgraphics::ItemColorTableModel_ColumnNames* ItemColorTableModel_ColumnNames::PLACE_KEEPOUTS = new ItemColorTableModel_ColumnNames(QString::fromUtf8("PLACE_KEEPOUTS"), 9);

java::Array<boardgraphics::ItemColorTableModel_ColumnNames*> ItemColorTableModel_ColumnNames::values() {
    java::Array<boardgraphics::ItemColorTableModel_ColumnNames*> a(10);
    a[0] = LAYER;
    a[1] = TRACES;
    a[2] = FIXED_TRACES;
    a[3] = VIAS;
    a[4] = FIXED_VIAS;
    a[5] = PINS;
    a[6] = CONDUCTION_AREAS;
    a[7] = KEEPOUTS;
    a[8] = VIA_KEEPOUTS;
    a[9] = PLACE_KEEPOUTS;
    return a;
}
}
