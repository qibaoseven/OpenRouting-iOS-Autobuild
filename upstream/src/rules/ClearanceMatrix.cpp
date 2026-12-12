#include "rules/ClearanceMatrix.h"
#include "rules/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"

namespace rules {
ClearanceMatrix::ClearanceMatrix(int32_t p_class_count, board::LayerStructure* p_layer_structure, java::Array<QString> p_name_arr) {
    (java::fr_assign(this->class_count, java::lang::Math::max(p_class_count, 1)));
    (java::fr_assign(this->layer_structure, p_layer_structure));
    (java::fr_assign(this->row, java::Array<rules::ClearanceMatrix_Row*>(this->class_count)));
    for (int32_t i = 0; (java::fr_cmp(i, this->class_count) < 0); ++i) {
        (java::fr_assign(this->row[i], new rules::ClearanceMatrix_Row(this, p_name_arr[i])));
    }
    (java::fr_assign(this->max_value_on_layer, java::Array<int32_t>(this->layer_structure->arr.length)));
}

rules::ClearanceMatrix* ClearanceMatrix::get_default_instance(board::LayerStructure* p_layer_structure, int32_t p_default_value) {
    java::Array<QString> name_arr = java::Array<QString>(2);
    (java::fr_assign(name_arr[0], QString::fromUtf8("\x6e\x75\x6c\x6c", 4)));
    (java::fr_assign(name_arr[1], QString::fromUtf8("\x64\x65\x66\x61\x75\x6c\x74", 7)));
    rules::ClearanceMatrix* result = java::narrow<rules::ClearanceMatrix*>(new rules::ClearanceMatrix(2, p_layer_structure, name_arr));
    result->set_default_value(java::fr_num(p_default_value));
    return java::narrow<rules::ClearanceMatrix*>(result);
}

int32_t ClearanceMatrix::get_no(QString p_name) {
    for (int32_t i = 0; (java::fr_cmp(i, this->class_count) < 0); ++i) {
        if (java::fr_eq(this->row[i]->name.compare(p_name, Qt::CaseInsensitive), 0)) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

QString ClearanceMatrix::get_name(int32_t p_cl_class) {
    if (((java::fr_cmp(p_cl_class, 0) < 0) || (java::fr_cmp(p_cl_class, row.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6c\x65\x61\x74\x72\x61\x6e\x63\x65\x4d\x61\x74\x72\x69\x78\x2e\x67\x65\x74\x5f\x6e\x61\x6d\x65\x3a\x20\x70\x5f\x63\x6c\x5f\x63\x6c\x61\x73\x73\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 50));
        return QString();
    }
    return this->row[p_cl_class]->name;
}

void ClearanceMatrix::set_default_value(int32_t p_value) {
    for (int32_t i = 0; (java::fr_cmp(i, this->layer_structure->arr.length) < 0); ++i) {
        this->set_default_value(java::fr_num(i), java::fr_num(p_value));
    }
}

void ClearanceMatrix::set_default_value(int32_t p_layer, int32_t p_value) {
    for (int32_t i = 1; (java::fr_cmp(i, this->class_count) < 0); ++i) {
        for (int32_t j = 1; (java::fr_cmp(j, this->class_count) < 0); ++j) {
            this->set_value(java::fr_num(i), java::fr_num(j), java::fr_num(p_layer), java::fr_num(p_value));
        }
    }
}

void ClearanceMatrix::set_value(int32_t p_i, int32_t p_j, int32_t p_value) {
    for (int32_t layer = 0; (java::fr_cmp(layer, this->layer_structure->arr.length) < 0); ++layer) {
        this->set_value(java::fr_num(p_i), java::fr_num(p_j), java::fr_num(layer), java::fr_num(p_value));
    }
}

void ClearanceMatrix::set_inner_value(int32_t p_i, int32_t p_j, int32_t p_value) {
    for (int32_t layer = 1; (java::fr_cmp(layer, (this->layer_structure->arr.length - 1)) < 0); ++layer) {
        this->set_value(java::fr_num(p_i), java::fr_num(p_j), java::fr_num(layer), java::fr_num(p_value));
    }
}

void ClearanceMatrix::set_value(int32_t p_i, int32_t p_j, int32_t p_layer, int32_t p_value) {
    rules::ClearanceMatrix_Row* curr_row = java::narrow<rules::ClearanceMatrix_Row*>(this->row[p_j]);
    rules::ClearanceMatrix_MatrixEntry* curr_entry = java::narrow<rules::ClearanceMatrix_MatrixEntry*>(curr_row->column[p_i]);
    int32_t value = java::fr_num(java::lang::Math::max(p_value, 0));
    (value += java::fr_mod(value, 2));
    (java::fr_assign(curr_entry->layer[p_layer], value));
    (java::fr_assign(curr_row->max_value[p_layer], java::lang::Math::max(curr_row->max_value[p_layer], p_value)));
    (java::fr_assign(this->max_value_on_layer[p_layer], java::lang::Math::max(this->max_value_on_layer[p_layer], p_value)));
}

int32_t ClearanceMatrix::value(int32_t p_i, int32_t p_j, int32_t p_layer) {
    if (((((((java::fr_cmp(p_i, 0) < 0) || (java::fr_cmp(p_i, this->class_count) >= 0)) || (java::fr_cmp(p_j, 0) < 0)) || (java::fr_cmp(p_j, this->class_count) >= 0)) || (java::fr_cmp(p_layer, 0) < 0)) || (java::fr_cmp(p_layer, this->layer_structure->arr.length) >= 0))) {
        return java::fr_num(0);
    }
    return java::fr_num(this->row[p_j]->column[p_i]->layer[p_layer]);
}

int32_t ClearanceMatrix::max_value(int32_t p_i, int32_t p_layer) {
    int32_t i = java::fr_num(java::lang::Math::max(p_i, 0));
    (java::fr_assign(i, java::lang::Math::min(i, (this->class_count - 1))));
    int32_t layer = java::fr_num(java::lang::Math::max(p_layer, 0));
    (java::fr_assign(layer, java::lang::Math::min(layer, (this->layer_structure->arr.length - 1))));
    return java::fr_num(this->row[i]->max_value[layer]);
}

int32_t ClearanceMatrix::max_value(int32_t p_layer) {
    int32_t layer = java::fr_num(java::lang::Math::max(p_layer, 0));
    (java::fr_assign(layer, java::lang::Math::min(layer, (this->layer_structure->arr.length - 1))));
    return java::fr_num(this->max_value_on_layer[layer]);
}

bool ClearanceMatrix::is_layer_dependent(int32_t p_i, int32_t p_j) {
    int32_t compare_value = java::fr_num(this->row[p_j]->column[p_i]->layer[0]);
    for (int32_t l = 1; (java::fr_cmp(l, this->layer_structure->arr.length) < 0); ++l) {
        if ((!java::fr_eq(this->row[p_j]->column[p_i]->layer[l], compare_value))) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool ClearanceMatrix::is_inner_layer_dependent(int32_t p_i, int32_t p_j) {
    if ((java::fr_cmp(this->layer_structure->arr.length, 2) <= 0)) {
        return java::fr_num(false);
    }
    int32_t compare_value = java::fr_num(this->row[p_j]->column[p_i]->layer[1]);
    for (int32_t l = 2; (java::fr_cmp(l, (this->layer_structure->arr.length - 1)) < 0); ++l) {
        if ((!java::fr_eq(this->row[p_j]->column[p_i]->layer[l], compare_value))) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

rules::ClearanceMatrix_Row* ClearanceMatrix::get_row(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, this->row.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6c\x65\x61\x72\x61\x6e\x63\x65\x4d\x61\x74\x72\x69\x78\x2e\x67\x65\x74\x5f\x72\x6f\x77\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 42));
        return nullptr;
    }
    return java::narrow<rules::ClearanceMatrix_Row*>(this->row[p_no]);
}

int32_t ClearanceMatrix::get_class_count() {
    return java::fr_num(this->class_count);
}

int32_t ClearanceMatrix::get_layer_count() {
    return java::fr_num(this->layer_structure->arr.length);
}

int32_t ClearanceMatrix::clearance_compensation_value(int32_t p_clearance_class_no, int32_t p_layer) {
    return java::fr_num(((this->value(java::fr_num(p_clearance_class_no), java::fr_num(p_clearance_class_no), java::fr_num(p_layer)) + 1) / 2));
}

bool ClearanceMatrix::append_class(QString p_class_name) {
    if ((java::fr_cmp(this->get_no(p_class_name), 0) >= 0)) {
        return java::fr_num(false);
    }
    int32_t old_class_count = java::fr_num(this->class_count);
    ++this->class_count;
    java::Array<rules::ClearanceMatrix_Row*> new_row = java::Array<rules::ClearanceMatrix_Row*>(this->class_count);
    for (int32_t i = 0; (java::fr_cmp(i, old_class_count) < 0); ++i) {
        rules::ClearanceMatrix_Row* curr_old_row = java::narrow<rules::ClearanceMatrix_Row*>(this->row[i]);
        (java::fr_assign(new_row[i], new rules::ClearanceMatrix_Row(this, curr_old_row->name)));
        rules::ClearanceMatrix_Row* curr_new_row = java::narrow<rules::ClearanceMatrix_Row*>(new_row[i]);
        (java::fr_assign(curr_new_row->max_value, curr_old_row->max_value));
        for (int32_t j = 0; (java::fr_cmp(j, old_class_count) < 0); ++j) {
            (java::fr_assign(curr_new_row->column[j], curr_old_row->column[j]));
        }
        (java::fr_assign(curr_new_row->column[old_class_count], new rules::ClearanceMatrix_MatrixEntry(this)));
    }
    (java::fr_assign(new_row[old_class_count], new rules::ClearanceMatrix_Row(this, p_class_name)));
    (java::fr_assign(this->row, new_row));
    for (int32_t i = 0; (java::fr_cmp(i, old_class_count) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, this->layer_structure->arr.length) < 0); ++j) {
            int32_t default_value = java::fr_num(this->value(java::fr_num(1), java::fr_num(i), java::fr_num(j)));
            this->set_value(java::fr_num(old_class_count), java::fr_num(i), java::fr_num(j), java::fr_num(default_value));
            this->set_value(java::fr_num(i), java::fr_num(old_class_count), java::fr_num(j), java::fr_num(default_value));
        }
    }
    for (int32_t j = 0; (java::fr_cmp(j, this->layer_structure->arr.length) < 0); ++j) {
        int32_t default_value = java::fr_num(this->value(java::fr_num(1), java::fr_num(1), java::fr_num(j)));
        this->set_value(java::fr_num(old_class_count), java::fr_num(old_class_count), java::fr_num(j), java::fr_num(default_value));
    }
    return java::fr_num(true);
}

void ClearanceMatrix::remove_class(int32_t p_index) {
    int32_t old_class_count = java::fr_num(this->class_count);
    --this->class_count;
    java::Array<rules::ClearanceMatrix_Row*> new_row = java::Array<rules::ClearanceMatrix_Row*>(this->class_count);
    int32_t new_row_index = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, old_class_count) < 0); ++i) {
        if (java::fr_eq(i, p_index)) {
            continue;
        }
        rules::ClearanceMatrix_Row* curr_old_row = java::narrow<rules::ClearanceMatrix_Row*>(this->row[i]);
        (java::fr_assign(new_row[new_row_index], new rules::ClearanceMatrix_Row(this, curr_old_row->name)));
        rules::ClearanceMatrix_Row* curr_new_row = java::narrow<rules::ClearanceMatrix_Row*>(new_row[new_row_index]);
        int32_t new_column_index = java::fr_num(0);
        for (int32_t j = 0; (java::fr_cmp(j, old_class_count) < 0); ++j) {
            if (java::fr_eq(j, p_index)) {
                continue;
            }
            (java::fr_assign(curr_new_row->column[new_column_index], curr_old_row->column[j]));
            ++new_column_index;
        }
        ++new_row_index;
    }
    (java::fr_assign(this->row, new_row));
}

bool ClearanceMatrix::is_equal(int32_t p_1, int32_t p_2) {
    if (java::fr_eq(p_1, p_2)) {
        return java::fr_num(true);
    }
    if (((((java::fr_cmp(p_1, 0) < 0) || (java::fr_cmp(p_2, 0) < 0)) || (java::fr_cmp(p_1, this->class_count) >= 0)) || (java::fr_cmp(p_2, this->class_count) >= 0))) {
        return java::fr_num(false);
    }
    rules::ClearanceMatrix_Row* row_1 = java::narrow<rules::ClearanceMatrix_Row*>(this->row[p_1]);
    rules::ClearanceMatrix_Row* row_2 = java::narrow<rules::ClearanceMatrix_Row*>(this->row[p_2]);
    for (int32_t i = 1; (java::fr_cmp(i, this->class_count) < 0); ++i) {
        if (!row_1->column[i]->equals(java::narrow<rules::ClearanceMatrix_MatrixEntry*>(row_2->column[i]))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

ClearanceMatrix_Row::ClearanceMatrix_Row(rules::ClearanceMatrix* p_this$0, QString p_name) : this$0(p_this$0) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->column, java::Array<rules::ClearanceMatrix_MatrixEntry*>(this$0->class_count)));
    for (int32_t i = 0; (java::fr_cmp(i, this$0->class_count) < 0); ++i) {
        (java::fr_assign(this->column[i], new rules::ClearanceMatrix_MatrixEntry(this$0)));
    }
    (java::fr_assign(this->max_value, java::Array<int32_t>(this$0->layer_structure->arr.length)));
}

void ClearanceMatrix_Row::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x73\x70\x61\x63\x69\x6e\x67\x5f\x66\x72\x6f\x6d\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 28)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    for (int32_t i = 1; (java::fr_cmp(i, this->column.length) < 0); ++i) {
        p_window->newline();
        p_window->indent();
        p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x74\x6f\x5f\x63\x6c\x61\x73\x73", 8))) + QString::fromUtf8("\x20", 1)));
        p_window->append(this$0->row[i]->name);
        rules::ClearanceMatrix_MatrixEntry* curr_column = java::narrow<rules::ClearanceMatrix_MatrixEntry*>(this->column[i]);
        if (curr_column->is_layer_dependent()) {
            p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)));
            for (int32_t j = 0; (java::fr_cmp(j, this$0->layer_structure->arr.length) < 0); ++j) {
                p_window->newline();
                p_window->indent();
                p_window->indent();
                p_window->append(this$0->layer_structure->arr[j]->name);
                p_window->append(QString::fromUtf8("\x20\x3d\x20", 3));
                p_window->append(curr_column->layer[j]);
            }
        } else {
            p_window->append(QString::fromUtf8("\x20\x3d\x20", 3));
            p_window->append(curr_column->layer[0]);
        }
    }
}

ClearanceMatrix_MatrixEntry::ClearanceMatrix_MatrixEntry(rules::ClearanceMatrix* p_this$0) : this$0(p_this$0) {
    (java::fr_assign(this->layer, java::Array<int32_t>(this$0->layer_structure->arr.length)));
    for (int32_t i = 0; (java::fr_cmp(i, this$0->layer_structure->arr.length) < 0); ++i) {
        (java::fr_assign(this->layer[i], 0));
    }
}

bool ClearanceMatrix_MatrixEntry::equals(rules::ClearanceMatrix_MatrixEntry* p_other) {
    for (int32_t i = 0; (java::fr_cmp(i, this$0->layer_structure->arr.length) < 0); ++i) {
        if ((!java::fr_eq(this->layer[i], p_other->layer[i]))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool ClearanceMatrix_MatrixEntry::is_layer_dependent() {
    int32_t compare_value = java::fr_num(this->layer[0]);
    for (int32_t i = 1; (java::fr_cmp(i, this$0->layer_structure->arr.length) < 0); ++i) {
        if ((!java::fr_eq(this->layer[i], compare_value))) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}
}
