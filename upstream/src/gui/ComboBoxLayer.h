#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include <type_traits>

namespace gui {
class ComboBoxLayer : public QComboBox {
public:
    ComboBoxLayer(board::LayerStructure* p_layer_structure, java::util::Locale p_locale);
    virtual gui::ComboBoxLayer_Layer* get_selected_layer();
    gui::ComboBoxLayer_Layer* getSelectedItem();
    void setSelectedIndex(int i) { setCurrentIndex(i); }
    int getSelectedIndex() const { return currentIndex(); }
    template <class F>
    void addActionListener(F f)
    {
        connect(this, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [f](int) {
            java::awt::event::ActionEvent ev;
            if constexpr (std::is_pointer<F>::value)
                f->actionPerformed(ev);
            else
                f(ev);
        });
    }
    java::Array<gui::ComboBoxLayer_Layer*> layer_arr{};
    static constexpr int32_t ALL_LAYER_INDEX = -1;
    static constexpr int32_t INNER_LAYER_INDEX = -2;
    ComboBoxLayer() = default;
    virtual ~ComboBoxLayer() = default;
};
class ComboBoxLayer_Layer : public virtual java::lang::Object {
public:
    ComboBoxLayer_Layer(QString p_name, int32_t p_index);
    QString toString() override;
    QString name{};
    int32_t index = 0;
    ComboBoxLayer_Layer() = default;
    virtual ~ComboBoxLayer_Layer() = default;
};
}
