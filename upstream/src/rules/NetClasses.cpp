#include "rules/NetClasses.h"
#include "rules/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"

namespace rules {
NetClasses::NetClasses() {
    this->class_arr = new java::util::Vector<rules::NetClass*>();
}

int32_t NetClasses::count() {
    return java::fr_num(class_arr->size());
}

rules::NetClass* NetClasses::get(int32_t p_index) {
    /* assert ((java::fr_cmp(p_index, 0) >= 0) && (java::fr_cmp(p_index, (class_arr->size() - 1)) <= 0)) */;
    return java::narrow<rules::NetClass*>(class_arr->get(p_index));
}

rules::NetClass* NetClasses::get(QString p_name) {
    for (auto* fr_fe_curr_class : java::iterate(this->class_arr)) {
        rules::NetClass* curr_class = java::narrow<rules::NetClass*>(fr_fe_curr_class);
{
        if (((curr_class->get_name()) == (p_name))) {
            return java::narrow<rules::NetClass*>(curr_class);
        }
    }
    }
    return nullptr;
}

rules::NetClass* NetClasses::append(QString p_name, board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix) {
    rules::NetClass* new_class = java::narrow<rules::NetClass*>(new rules::NetClass(p_name, p_layer_structure, p_clearance_matrix));
    class_arr->add(new_class);
    return java::narrow<rules::NetClass*>(new_class);
}

rules::NetClass* NetClasses::append(board::LayerStructure* p_layer_structure, rules::ClearanceMatrix* p_clearance_matrix, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x72\x75\x6c\x65\x73\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 23), p_locale);
    QString name_front = resources.getString(QString::fromUtf8("\x63\x6c\x61\x73\x73", 5));
    // integer++ on a boxed Integer pointer is pointer arithmetic in C++, not
    // the Java unbox/increment/box it looks like: it walked off the object and
    // the toString() dereference below segfaulted. Count in a plain int.
    QString new_name = nullptr;
    int32_t index = 0;
    for (; ; ) {
        ++index;
        (java::fr_assign(new_name, (name_front + QString::number(index))));
        if (java::fr_eq(this->get(new_name), nullptr)) {
            break;
        }
    }
    return java::narrow<rules::NetClass*>(this->append(new_name, p_layer_structure, p_clearance_matrix));
}

rules::NetClass* NetClasses::find(int32_t p_trace_half_width, int32_t p_trace_clearance_class, rules::ViaRule* p_via_rule) {
    for (auto* fr_fe_curr_class : java::iterate(this->class_arr)) {
        rules::NetClass* curr_class = java::narrow<rules::NetClass*>(fr_fe_curr_class);
{
        if ((java::fr_eq(curr_class->get_trace_clearance_class(), p_trace_clearance_class) && java::fr_eq(curr_class->get_via_rule(), p_via_rule))) {
            bool trace_widths_equal = java::fr_num(true);
            for (int32_t i = 0; (java::fr_cmp(i, curr_class->layer_count()) < 0); ++i) {
                if ((!java::fr_eq(curr_class->get_trace_half_width(java::fr_num(i)), p_trace_half_width))) {
                    (java::fr_assign(trace_widths_equal, false));
                    break;
                }
            }
            if (trace_widths_equal) {
                return java::narrow<rules::NetClass*>(curr_class);
            }
        }
    }
    }
    return nullptr;
}

rules::NetClass* NetClasses::find(java::Array<int32_t> p_trace_half_width_arr, int32_t p_trace_clearance_class, rules::ViaRule* p_via_rule) {
    for (auto* fr_fe_curr_class : java::iterate(this->class_arr)) {
        rules::NetClass* curr_class = java::narrow<rules::NetClass*>(fr_fe_curr_class);
{
        if (((java::fr_eq(curr_class->get_trace_clearance_class(), p_trace_clearance_class) && java::fr_eq(curr_class->get_via_rule(), p_via_rule)) && java::fr_eq(p_trace_half_width_arr.length, curr_class->layer_count()))) {
            bool trace_widths_equal = java::fr_num(true);
            for (int32_t i = 0; (java::fr_cmp(i, curr_class->layer_count()) < 0); ++i) {
                if ((!java::fr_eq(curr_class->get_trace_half_width(java::fr_num(i)), p_trace_half_width_arr[i]))) {
                    (java::fr_assign(trace_widths_equal, false));
                    break;
                }
            }
            if (trace_widths_equal) {
                return java::narrow<rules::NetClass*>(curr_class);
            }
        }
    }
    }
    return nullptr;
}

bool NetClasses::remove(rules::NetClass* p_net_class) {
    return java::fr_num(this->class_arr->remove(p_net_class));
}
}
