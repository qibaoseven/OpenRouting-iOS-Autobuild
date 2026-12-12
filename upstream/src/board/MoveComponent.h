#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class MoveComponent : public virtual java::lang::Object {
public:
    MoveComponent(board::Item* p_item, geometry::planar::Vector* p_translate_vector, int32_t p_max_recursion_depth, int32_t p_max_via_recursion_depth);
    virtual bool check();
    virtual bool insert(int32_t p_tidy_width, int32_t p_pull_tight_accuracy);
    geometry::planar::Vector* translate_vector = nullptr;
    int32_t max_recursion_depth = 0;
    int32_t max_via_recursion_depth = 0;
    board::RoutingBoard* board = nullptr;
    bool all_items_movable = false;
    java::Array<board::MoveComponent_SortedItem*> item_group_arr{};
    board::Component* component = nullptr;
    static int32_t PULL_TIGHT_TIME_LIMIT;
    static int32_t CHECK_TIME_LIMIT;
    MoveComponent();
    virtual ~MoveComponent() = default;
};
class MoveComponent_SortedItem : public virtual java::lang::Object {
public:
    MoveComponent_SortedItem(board::Item* p_item, double p_projection);
    virtual int32_t compareTo(board::MoveComponent_SortedItem* p_other);
    board::Item* item = nullptr;
    double projection = 0;
    MoveComponent_SortedItem() = default;
    virtual ~MoveComponent_SortedItem() = default;
};
}
