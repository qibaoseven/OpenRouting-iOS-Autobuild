#include "board/ItemSelectionFilter.h"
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
ItemSelectionFilter::ItemSelectionFilter() {
    (java::fr_assign(this->values, java::Array<bool>(board::ItemSelectionFilter_SelectableChoices::values()->length)));
    java::util::Arrays::fill(this->values, true);
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::KEEPOUT->ordinal()], false));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::VIA_KEEPOUT->ordinal()], false));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::COMPONENT_KEEPOUT->ordinal()], false));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::CONDUCTION->ordinal()], false));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::BOARD_OUTLINE->ordinal()], false));
}

ItemSelectionFilter::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices* p_item_type) {
    (java::fr_assign(this->values, java::Array<bool>(board::ItemSelectionFilter_SelectableChoices::values()->length)));
    java::util::Arrays::fill(this->values, false);
    (java::fr_assign(this->values[p_item_type->ordinal()], true));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::FIXED->ordinal()], true));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::UNFIXED->ordinal()], true));
}

ItemSelectionFilter::ItemSelectionFilter(java::Array<board::ItemSelectionFilter_SelectableChoices*> p_item_types) {
    (java::fr_assign(this->values, java::Array<bool>(board::ItemSelectionFilter_SelectableChoices::values()->length)));
    java::util::Arrays::fill(this->values, false);
    for (int32_t i = 0; (java::fr_cmp(i, p_item_types.length) < 0); ++i) {
        (java::fr_assign(this->values[p_item_types[i]->ordinal()], true));
    }
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::FIXED->ordinal()], true));
    (java::fr_assign(this->values[board::ItemSelectionFilter_SelectableChoices::UNFIXED->ordinal()], true));
}

ItemSelectionFilter::ItemSelectionFilter(board::ItemSelectionFilter* p_item_selection_filter) {
    (java::fr_assign(this->values, java::Array<bool>(board::ItemSelectionFilter_SelectableChoices::values()->length)));
    for (int32_t i = 0; (java::fr_cmp(i, this->values.length) < 0); ++i) {
        (java::fr_assign(this->values[i], p_item_selection_filter->values[i]));
    }
}

void ItemSelectionFilter::set_selected(board::ItemSelectionFilter_SelectableChoices* p_choice, bool p_value) {
    (java::fr_assign(this->values[p_choice->ordinal()], p_value));
}

void ItemSelectionFilter::select_all() {
    java::util::Arrays::fill(this->values, true);
}

void ItemSelectionFilter::deselect_all() {
    java::util::Arrays::fill(this->values, false);
}

java::util::TreeSet<board::Item*>* ItemSelectionFilter::filter(java::util::TreeSet<board::Item*>* p_items) {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_item : java::iterate(p_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (curr_item->is_selected_by_filter(java::narrow<board::ItemSelectionFilter*>(this))) {
            result->add(curr_item);
        }
    }
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool ItemSelectionFilter::is_selected(board::ItemSelectionFilter_SelectableChoices* p_choice) {
    return java::fr_num(this->values[p_choice->ordinal()]);
}

ItemSelectionFilter_SelectableChoices::ItemSelectionFilter_SelectableChoices(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::TRACES = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("TRACES"), 0);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::VIAS = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("VIAS"), 1);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::PINS = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("PINS"), 2);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::CONDUCTION = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("CONDUCTION"), 3);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::KEEPOUT = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("KEEPOUT"), 4);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::VIA_KEEPOUT = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("VIA_KEEPOUT"), 5);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::COMPONENT_KEEPOUT = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("COMPONENT_KEEPOUT"), 6);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::BOARD_OUTLINE = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("BOARD_OUTLINE"), 7);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::FIXED = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("FIXED"), 8);

board::ItemSelectionFilter_SelectableChoices* ItemSelectionFilter_SelectableChoices::UNFIXED = new ItemSelectionFilter_SelectableChoices(QString::fromUtf8("UNFIXED"), 9);

java::Array<board::ItemSelectionFilter_SelectableChoices*> ItemSelectionFilter_SelectableChoices::values() {
    java::Array<board::ItemSelectionFilter_SelectableChoices*> a(10);
    a[0] = TRACES;
    a[1] = VIAS;
    a[2] = PINS;
    a[3] = CONDUCTION;
    a[4] = KEEPOUT;
    a[5] = VIA_KEEPOUT;
    a[6] = COMPONENT_KEEPOUT;
    a[7] = BOARD_OUTLINE;
    a[8] = FIXED;
    a[9] = UNFIXED;
    return a;
}
}
