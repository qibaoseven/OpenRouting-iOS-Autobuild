#include "gui/ComboBoxClearance.h"
#include "gui/fr_package.h"
#include "rules/ClearanceMatrix.h"

namespace gui {

void ComboBoxClearance::refill()
{
    clear();
    for (int32_t i = 0; i < class_arr.length; ++i)
        addItem(class_arr[i]->name);
}

ComboBoxClearance::ComboBoxClearance(rules::ClearanceMatrix* p_clearance_matrix)
{
    class_arr = java::Array<ComboBoxClearance_ClearanceClass*>(p_clearance_matrix->get_class_count());
    for (int32_t i = 0; i < class_arr.length; ++i)
        class_arr[i] = new ComboBoxClearance_ClearanceClass(p_clearance_matrix->get_name(i), i);
    refill();
    setCurrentIndex(class_arr.length > 1 ? 1 : 0);
}

void ComboBoxClearance::adjust(rules::ClearanceMatrix* p_new_clearance_matrix)
{
    int32_t old_index = get_selected_class_index();
    class_arr = java::Array<ComboBoxClearance_ClearanceClass*>(p_new_clearance_matrix->get_class_count());
    for (int32_t i = 0; i < class_arr.length; ++i)
        class_arr[i] = new ComboBoxClearance_ClearanceClass(p_new_clearance_matrix->get_name(i), i);
    refill();
    setCurrentIndex(java::lang::Math::min(old_index, class_arr.length - 1));
}

int32_t ComboBoxClearance::get_selected_class_index()
{
    int i = currentIndex();
    if (i < 0 || i >= class_arr.length)
        return 0;
    return class_arr[i]->index;
}

int32_t ComboBoxClearance::get_class_count()
{
    return class_arr.length;
}

ComboBoxClearance_ClearanceClass::ComboBoxClearance_ClearanceClass(QString p_name, int32_t p_index)
{
    name = p_name;
    index = p_index;
}

QString ComboBoxClearance_ClearanceClass::toString()
{
    return name;
}

}
