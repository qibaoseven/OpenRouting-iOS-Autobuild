#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ItemSelectionFilter : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777236LL;
    ItemSelectionFilter();
    ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices* p_item_type);
    ItemSelectionFilter(java::Array<board::ItemSelectionFilter_SelectableChoices*> p_item_types);
    ItemSelectionFilter(board::ItemSelectionFilter* p_item_selection_filter);
    virtual void set_selected(board::ItemSelectionFilter_SelectableChoices* p_choice, bool p_value);
    virtual void select_all();
    virtual void deselect_all();
    virtual java::util::TreeSet<board::Item*>* filter(java::util::TreeSet<board::Item*>* p_items);
    virtual bool is_selected(board::ItemSelectionFilter_SelectableChoices* p_choice);
    java::Array<int8_t> values{};
    virtual ~ItemSelectionFilter() = default;
};
class ItemSelectionFilter_SelectableChoices : public java::lang::Enum {
public:
    static board::ItemSelectionFilter_SelectableChoices* TRACES;
    static board::ItemSelectionFilter_SelectableChoices* VIAS;
    static board::ItemSelectionFilter_SelectableChoices* PINS;
    static board::ItemSelectionFilter_SelectableChoices* CONDUCTION;
    static board::ItemSelectionFilter_SelectableChoices* KEEPOUT;
    static board::ItemSelectionFilter_SelectableChoices* VIA_KEEPOUT;
    static board::ItemSelectionFilter_SelectableChoices* COMPONENT_KEEPOUT;
    static board::ItemSelectionFilter_SelectableChoices* BOARD_OUTLINE;
    static board::ItemSelectionFilter_SelectableChoices* FIXED;
    static board::ItemSelectionFilter_SelectableChoices* UNFIXED;
    static java::Array<board::ItemSelectionFilter_SelectableChoices*> values();
    ItemSelectionFilter_SelectableChoices(QString p_name, int32_t p_ord = 0);
    virtual ~ItemSelectionFilter_SelectableChoices() = default;
};
}
