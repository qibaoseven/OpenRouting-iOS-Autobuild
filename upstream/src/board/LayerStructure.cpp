#include "board/LayerStructure.h"
#include "board/fr_package.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
LayerStructure::LayerStructure(java::Array<board::Layer*> p_layer_arr) {
    (java::fr_assign(this->arr, p_layer_arr));
}

int32_t LayerStructure::get_no(QString p_name) {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (((p_name) == (this->arr[i]->name))) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

int32_t LayerStructure::get_no(board::Layer* p_layer) {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (java::fr_eq(p_layer, this->arr[i])) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

int32_t LayerStructure::signal_layer_count() {
    int32_t found_signal_layers = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (this->arr[i]->is_signal) {
            ++found_signal_layers;
        }
    }
    return java::fr_num(found_signal_layers);
}

board::Layer* LayerStructure::get_signal_layer(int32_t p_no) {
    int32_t found_signal_layers = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (this->arr[i]->is_signal) {
            if (java::fr_eq(p_no, found_signal_layers)) {
                return java::narrow<board::Layer*>(this->arr[i]);
            }
            ++found_signal_layers;
        }
    }
    return java::narrow<board::Layer*>(this->arr[(arr.length - 1)]);
}

int32_t LayerStructure::get_signal_layer_no(board::Layer* p_layer) {
    int32_t found_signal_layers = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (java::fr_eq(this->arr[i], p_layer)) {
            return java::fr_num(found_signal_layers);
        }
        if (this->arr[i]->is_signal) {
            ++found_signal_layers;
        }
    }
    return java::fr_num(-1);
}

int32_t LayerStructure::get_layer_no(int32_t p_signal_layer_no) {
    board::Layer* curr_signal_layer = java::narrow<board::Layer*>(this->get_signal_layer(java::fr_num(p_signal_layer_no)));
    return java::fr_num(this->get_no(curr_signal_layer));
}
}
