#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class ClearanceMatrix : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777191LL;
    static rules::ClearanceMatrix* get_default_instance(board::LayerStructure* p_layer_structure, int32_t p_default_value);
    ClearanceMatrix(int32_t p_class_count, board::LayerStructure* p_layer_structure, java::Array<QString> p_name_arr);
    virtual int32_t get_no(QString p_name);
    virtual QString get_name(int32_t p_cl_class);
    virtual void set_default_value(int32_t p_value);
    virtual void set_default_value(int32_t p_layer, int32_t p_value);
    virtual void set_value(int32_t p_i, int32_t p_j, int32_t p_value);
    virtual void set_inner_value(int32_t p_i, int32_t p_j, int32_t p_value);
    virtual void set_value(int32_t p_i, int32_t p_j, int32_t p_layer, int32_t p_value);
    virtual int32_t value(int32_t p_i, int32_t p_j, int32_t p_layer);
    virtual int32_t max_value(int32_t p_i, int32_t p_layer);
    virtual int32_t max_value(int32_t p_layer);
    virtual bool is_layer_dependent(int32_t p_i, int32_t p_j);
    virtual bool is_inner_layer_dependent(int32_t p_i, int32_t p_j);
    virtual rules::ClearanceMatrix_Row* get_row(int32_t p_no);
    virtual int32_t get_class_count();
    virtual int32_t get_layer_count();
    virtual int32_t clearance_compensation_value(int32_t p_clearance_class_no, int32_t p_layer);
    virtual bool append_class(QString p_class_name);
    virtual void remove_class(int32_t p_index);
    virtual bool is_equal(int32_t p_1, int32_t p_2);
    int32_t class_count = 0;
    board::LayerStructure* layer_structure = nullptr;
    java::Array<rules::ClearanceMatrix_Row*> row{};
    java::Array<int32_t> max_value_on_layer{};
    ClearanceMatrix() = default;
    virtual ~ClearanceMatrix() = default;
};
class ClearanceMatrix_Row : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    rules::ClearanceMatrix* this$0 = nullptr;
    static constexpr int64_t serialVersionUID = 7524472765628777192LL;
    ClearanceMatrix_Row(rules::ClearanceMatrix* p_this$0, QString p_name);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    java::Array<int32_t> max_value{};
    java::Array<rules::ClearanceMatrix_MatrixEntry*> column{};
    ClearanceMatrix_Row() = default;
    virtual ~ClearanceMatrix_Row() = default;
};
class ClearanceMatrix_MatrixEntry : public virtual java::lang::Object {
public:
    rules::ClearanceMatrix* this$0 = nullptr;
    static constexpr int64_t serialVersionUID = 7524472765628777193LL;
    ClearanceMatrix_MatrixEntry(rules::ClearanceMatrix* p_this$0);
    virtual bool equals(rules::ClearanceMatrix_MatrixEntry* p_other);
    virtual bool is_layer_dependent();
    java::Array<int32_t> layer{};
    virtual ~ClearanceMatrix_MatrixEntry() = default;
};
}
