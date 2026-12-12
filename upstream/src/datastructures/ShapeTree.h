#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/ShapeTree.h"
namespace datastructures {
class ShapeTree : public virtual java::lang::Object {
public:
    ShapeTree(geometry::planar::ShapeBoundingDirections* p_directions);
    virtual void insert(datastructures::ShapeTree_Storable* p_obj);
    virtual datastructures::ShapeTree_Leaf* insert(datastructures::ShapeTree_Storable* p_object, int32_t p_index);
    virtual java::Array<datastructures::ShapeTree_Leaf*> to_array();
    virtual void insert(datastructures::ShapeTree_Leaf* p_leaf) = 0;
    virtual void remove_leaf(datastructures::ShapeTree_Leaf* p_leaf) = 0;
    virtual void remove(java::Array<datastructures::ShapeTree_Leaf*> p_entries);
    virtual int32_t size();
    virtual void statistics(QString p_message);
    geometry::planar::ShapeBoundingDirections* bounding_directions = nullptr;
    datastructures::ShapeTree_TreeNode* root = nullptr;
    int32_t leaf_count = 0;
    ShapeTree() = default;
    virtual ~ShapeTree() = default;
};
class ShapeTree_Storable : public virtual java::lang::Object {
public:
    virtual int32_t tree_shape_count(datastructures::ShapeTree* p_shape_tree) = 0;
    virtual geometry::planar::TileShape* get_tree_shape(datastructures::ShapeTree* p_tree, int32_t p_index) = 0;
    virtual void set_search_tree_entries(java::Array<datastructures::ShapeTree_Leaf*> p_entries, datastructures::ShapeTree* p_tree) = 0;
    virtual int32_t compareTo(java::lang::Object* p_other) = 0;
    virtual ~ShapeTree_Storable() = default;
};
class ShapeTree_TreeEntry : public virtual java::lang::Object {
public:
    ShapeTree_TreeEntry(datastructures::ShapeTree_Storable* p_object, int32_t p_shape_index_in_object);
    datastructures::ShapeTree_Storable* object = nullptr;
    int32_t shape_index_in_object = 0;
    ShapeTree_TreeEntry() = default;
    virtual ~ShapeTree_TreeEntry() = default;
};
class ShapeTree_TreeNode : public virtual java::lang::Object {
public:
    geometry::planar::RegularTileShape* bounding_shape = nullptr;
    datastructures::ShapeTree_InnerNode* parent = nullptr;
    bool is_leaf = false;
    ShapeTree_TreeNode() = default;
    virtual ~ShapeTree_TreeNode() = default;
};
class ShapeTree_InnerNode : public datastructures::ShapeTree_TreeNode {
public:
    ShapeTree_InnerNode(geometry::planar::RegularTileShape* p_bounding_shape, datastructures::ShapeTree_InnerNode* p_parent);
    datastructures::ShapeTree_TreeNode* first_child = nullptr;
    datastructures::ShapeTree_TreeNode* second_child = nullptr;
    ShapeTree_InnerNode() = default;
    virtual ~ShapeTree_InnerNode() = default;
};
class ShapeTree_Leaf : public datastructures::ShapeTree_TreeNode {
public:
    ShapeTree_Leaf(datastructures::ShapeTree_Storable* p_object, int32_t p_index, datastructures::ShapeTree_InnerNode* p_parent, geometry::planar::RegularTileShape* p_bounding_shape);
    virtual int32_t compareTo(datastructures::ShapeTree_Leaf* p_other);
    virtual int32_t distance_to_root();
    datastructures::ShapeTree_Storable* object = nullptr;
    int32_t shape_index_in_object = 0;
    ShapeTree_Leaf() = default;
    virtual ~ShapeTree_Leaf() = default;
};
}
