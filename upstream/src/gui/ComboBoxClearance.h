#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include <type_traits>

namespace gui {
class ComboBoxClearance : public QComboBox {
public:
    ComboBoxClearance(rules::ClearanceMatrix* p_clearance_matrix);
    virtual void adjust(rules::ClearanceMatrix* p_new_clearance_matrix);
    virtual int32_t get_selected_class_index();
    virtual int32_t get_class_count();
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
    java::Array<gui::ComboBoxClearance_ClearanceClass*> class_arr{};
    ComboBoxClearance() = default;
    virtual ~ComboBoxClearance() = default;
private:
    void refill();
};
class ComboBoxClearance_ClearanceClass : public virtual java::lang::Object {
public:
    ComboBoxClearance_ClearanceClass(QString p_name, int32_t p_index);
    QString toString() override;
    QString name{};
    int32_t index = 0;
    ComboBoxClearance_ClearanceClass() = default;
    virtual ~ComboBoxClearance_ClearanceClass() = default;
};
}
