#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
template<typename p_element_type>
class ArrayStack : public virtual java::lang::Object {
public:
    ArrayStack(int32_t p_max_stack_depth);
    virtual void reset();
    virtual void push(p_element_type p_element);
    virtual p_element_type pop();
    virtual void reallocate();
    int32_t level = 0;
    java::Array<p_element_type> node_arr{};
    ArrayStack();
    virtual ~ArrayStack() = default;
};

template<typename p_element_type>
ArrayStack<p_element_type>::ArrayStack(int32_t p_max_stack_depth) {
    this->level = -1;
    (java::fr_assign(this->node_arr, java::array_cast<p_element_type>(java::Array<java::lang::Object*>(p_max_stack_depth))));
}
template<typename p_element_type>
ArrayStack<p_element_type>::ArrayStack() {
    this->level = -1;
}
template<typename p_element_type>
void ArrayStack<p_element_type>::reset() {
    (java::fr_assign(this->level, -1));
}
template<typename p_element_type>
void ArrayStack<p_element_type>::push(p_element_type p_element) {
    ++this->level;
    if ((java::fr_cmp(this->level, node_arr.length) >= 0)) {
        this->reallocate();
    }
    (java::fr_assign(this->node_arr[this->level], p_element));
}
template<typename p_element_type>
p_element_type ArrayStack<p_element_type>::pop() {
    if ((java::fr_cmp(this->level, 0) < 0)) {
        return nullptr;
    }
    p_element_type result = this->node_arr[this->level];
    --this->level;
    return result;
}
template<typename p_element_type>
void ArrayStack<p_element_type>::reallocate() {
    java::Array<p_element_type> new_arr = java::array_cast<p_element_type>(java::Array<java::lang::Object*>((4 * this->node_arr.length)));
    java::arraycopy(this->node_arr, 0, new_arr, 0, node_arr.length);
    (java::fr_assign(this->node_arr, new_arr));
}
}
