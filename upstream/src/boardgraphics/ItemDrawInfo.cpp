#include "boardgraphics/ItemDrawInfo.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
ItemDrawInfo::ItemDrawInfo(java::Array<java::awt::Color> p_layer_color, double p_intensity) {
    (java::fr_assign(this->layer_color, p_layer_color));
    (java::fr_assign(this->intensity, p_intensity));
}
}
