#include "gui/ComboBoxLayer.h"
#include "gui/fr_package.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace gui {

ComboBoxLayer::ComboBoxLayer(board::LayerStructure* p_layer_structure, java::util::Locale p_locale)
{
    auto resources = bundle("gui.resources.Default", p_locale);
    int32_t signal_layer_count = p_layer_structure->signal_layer_count();
    int32_t item_count = signal_layer_count + 1;
    bool add_inner_layer_item = signal_layer_count > 2;
    if (add_inner_layer_item)
        ++item_count;
    layer_arr = java::Array<ComboBoxLayer_Layer*>(item_count);
    layer_arr[0] = new ComboBoxLayer_Layer(resources.getString(QStringLiteral("all")), ALL_LAYER_INDEX);
    int32_t curr_layer_no = 0;
    if (add_inner_layer_item) {
        layer_arr[1] = new ComboBoxLayer_Layer(resources.getString(QStringLiteral("inner")), INNER_LAYER_INDEX);
        ++curr_layer_no;
    }
    for (int32_t i = 0; i < signal_layer_count; ++i) {
        ++curr_layer_no;
        board::Layer* curr_signal_layer = p_layer_structure->get_signal_layer(i);
        layer_arr[curr_layer_no] = new ComboBoxLayer_Layer(curr_signal_layer->name, p_layer_structure->get_no(curr_signal_layer));
    }
    for (int32_t i = 0; i < layer_arr.length; ++i)
        addItem(layer_arr[i]->name);
    setCurrentIndex(0);
}

gui::ComboBoxLayer_Layer* ComboBoxLayer::get_selected_layer()
{
    return getSelectedItem();
}

gui::ComboBoxLayer_Layer* ComboBoxLayer::getSelectedItem()
{
    int i = currentIndex();
    if (i < 0 || i >= layer_arr.length)
        return nullptr;
    return layer_arr[i];
}

ComboBoxLayer_Layer::ComboBoxLayer_Layer(QString p_name, int32_t p_index)
{
    name = p_name;
    index = p_index;
}

QString ComboBoxLayer_Layer::toString()
{
    return name;
}

}
