#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace boardgraphics {
class ColorIntensityTable : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777243LL;
    ColorIntensityTable();
    ColorIntensityTable(boardgraphics::ColorIntensityTable* p_color_intesity_table);
    virtual double get_value(int32_t p_no);
    virtual void set_value(int32_t p_no, double p_value);
    java::Array<double> arr{};
    virtual ~ColorIntensityTable() = default;
};
class ColorIntensityTable_ObjectNames : public java::lang::Enum {
public:
    static boardgraphics::ColorIntensityTable_ObjectNames* TRACES;
    static boardgraphics::ColorIntensityTable_ObjectNames* VIAS;
    static boardgraphics::ColorIntensityTable_ObjectNames* PINS;
    static boardgraphics::ColorIntensityTable_ObjectNames* CONDUCTION_AREAS;
    static boardgraphics::ColorIntensityTable_ObjectNames* KEEPOUTS;
    static boardgraphics::ColorIntensityTable_ObjectNames* VIA_KEEPOUTS;
    static boardgraphics::ColorIntensityTable_ObjectNames* PLACE_KEEPOUTS;
    static boardgraphics::ColorIntensityTable_ObjectNames* COMPONENT_OUTLINES;
    static boardgraphics::ColorIntensityTable_ObjectNames* HILIGHT;
    static boardgraphics::ColorIntensityTable_ObjectNames* INCOMPLETES;
    static boardgraphics::ColorIntensityTable_ObjectNames* LENGTH_MATCHING_AREAS;
    static java::Array<boardgraphics::ColorIntensityTable_ObjectNames*> values();
    ColorIntensityTable_ObjectNames(QString p_name, int32_t p_ord = 0);
    virtual ~ColorIntensityTable_ObjectNames() = default;
};
}
