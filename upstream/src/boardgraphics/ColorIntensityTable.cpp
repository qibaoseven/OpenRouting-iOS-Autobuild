#include "boardgraphics/ColorIntensityTable.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
ColorIntensityTable::ColorIntensityTable() {
    (java::fr_assign(this->arr, java::Array<double>(boardgraphics::ColorIntensityTable_ObjectNames::values()->length)));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::TRACES->ordinal()], 0.4));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::VIAS->ordinal()], 0.6));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::PINS->ordinal()], 0.6));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::CONDUCTION_AREAS->ordinal()], 0.2));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::KEEPOUTS->ordinal()], 0.2));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::VIA_KEEPOUTS->ordinal()], 0.2));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::PLACE_KEEPOUTS->ordinal()], 0.2));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::COMPONENT_OUTLINES->ordinal()], 1));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::HILIGHT->ordinal()], 0.8));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::INCOMPLETES->ordinal()], 1));
    (java::fr_assign(this->arr[boardgraphics::ColorIntensityTable_ObjectNames::LENGTH_MATCHING_AREAS->ordinal()], 0.1));
}

ColorIntensityTable::ColorIntensityTable(boardgraphics::ColorIntensityTable* p_color_intesity_table) {
    (java::fr_assign(this->arr, java::Array<double>(p_color_intesity_table->arr.length)));
    for (int32_t i = 0; (java::fr_cmp(i, this->arr.length) < 0); ++i) {
        (java::fr_assign(this->arr[i], p_color_intesity_table->arr[i]));
    }
}

double ColorIntensityTable::get_value(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, boardgraphics::ColorIntensityTable_ObjectNames::values()->length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6c\x6f\x72\x49\x6e\x74\x65\x6e\x73\x69\x74\x79\x54\x61\x62\x6c\x65\x2e\x67\x65\x74\x5f\x76\x61\x6c\x75\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 48));
        return java::fr_num(0);
    }
    return java::fr_num(this->arr[p_no]);
}

void ColorIntensityTable::set_value(int32_t p_no, double p_value) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, boardgraphics::ColorIntensityTable_ObjectNames::values()->length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6c\x6f\x72\x49\x6e\x74\x65\x6e\x73\x69\x74\x79\x54\x61\x62\x6c\x65\x2e\x73\x65\x74\x5f\x76\x61\x6c\x75\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 48));
        return;
    }
    (java::fr_assign(this->arr[p_no], p_value));
}

ColorIntensityTable_ObjectNames::ColorIntensityTable_ObjectNames(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::TRACES = new ColorIntensityTable_ObjectNames(QString::fromUtf8("TRACES"), 0);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::VIAS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("VIAS"), 1);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::PINS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("PINS"), 2);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::CONDUCTION_AREAS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("CONDUCTION_AREAS"), 3);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::KEEPOUTS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("KEEPOUTS"), 4);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::VIA_KEEPOUTS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("VIA_KEEPOUTS"), 5);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::PLACE_KEEPOUTS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("PLACE_KEEPOUTS"), 6);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::COMPONENT_OUTLINES = new ColorIntensityTable_ObjectNames(QString::fromUtf8("COMPONENT_OUTLINES"), 7);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::HILIGHT = new ColorIntensityTable_ObjectNames(QString::fromUtf8("HILIGHT"), 8);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::INCOMPLETES = new ColorIntensityTable_ObjectNames(QString::fromUtf8("INCOMPLETES"), 9);

boardgraphics::ColorIntensityTable_ObjectNames* ColorIntensityTable_ObjectNames::LENGTH_MATCHING_AREAS = new ColorIntensityTable_ObjectNames(QString::fromUtf8("LENGTH_MATCHING_AREAS"), 10);

java::Array<boardgraphics::ColorIntensityTable_ObjectNames*> ColorIntensityTable_ObjectNames::values() {
    java::Array<boardgraphics::ColorIntensityTable_ObjectNames*> a(11);
    a[0] = TRACES;
    a[1] = VIAS;
    a[2] = PINS;
    a[3] = CONDUCTION_AREAS;
    a[4] = KEEPOUTS;
    a[5] = VIA_KEEPOUTS;
    a[6] = PLACE_KEEPOUTS;
    a[7] = COMPONENT_OUTLINES;
    a[8] = HILIGHT;
    a[9] = INCOMPLETES;
    a[10] = LENGTH_MATCHING_AREAS;
    return a;
}
}
