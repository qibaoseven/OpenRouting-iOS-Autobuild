#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/ShapeTree.h"
namespace datastructures {
class MinAreaTree : public datastructures::ShapeTree {
public:
    MinAreaTree(geometry::planar::ShapeBoundingDirections* p_directions);
    virtual java::util::TreeSet<datastructures::ShapeTree_Leaf*>* overlaps(geometry::planar::RegularTileShape* p_shape);
    virtual void insert(datastructures::ShapeTree_Leaf* p_leaf);
    virtual datastructures::ShapeTree_Leaf* position_locate(datastructures::ShapeTree_TreeNode* p_curr_node, datastructures::ShapeTree_Leaf* p_leaf_to_insert);
    virtual void remove_leaf(datastructures::ShapeTree_Leaf* p_leaf);
    datastructures::ArrayStack<datastructures::ShapeTree_TreeNode*>* node_stack = nullptr;
    using datastructures::ShapeTree::insert;
    using datastructures::ShapeTree::remove_leaf;
    MinAreaTree();
    virtual ~MinAreaTree() = default;
};
}
