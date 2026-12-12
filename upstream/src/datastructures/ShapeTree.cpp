#include "datastructures/ShapeTree.h"
#include "datastructures/fr_package.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/RegularTileShape.h"

namespace datastructures {
ShapeTree::ShapeTree(geometry::planar::ShapeBoundingDirections* p_directions) {
    (java::fr_assign(this->bounding_directions, p_directions));
    (java::fr_assign(this->root, nullptr));
    (java::fr_assign(this->leaf_count, 0));
}

void ShapeTree::insert(datastructures::ShapeTree_Storable* p_obj) {
    int32_t shape_count = java::fr_num(p_obj->tree_shape_count(this));
    if ((java::fr_cmp(shape_count, 0) <= 0)) {
        return;
    }
    java::Array<datastructures::ShapeTree_Leaf*> leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>(shape_count);
    for (int32_t i = 0; (java::fr_cmp(i, shape_count) < 0); ++i) {
        (java::fr_assign(leaf_arr[i], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_obj), java::fr_num(i))));
    }
    p_obj->set_search_tree_entries(leaf_arr, this);
}

datastructures::ShapeTree_Leaf* ShapeTree::insert(datastructures::ShapeTree_Storable* p_object, int32_t p_index) {
    geometry::planar::Shape* object_shape = java::narrow<geometry::planar::Shape*>(p_object->get_tree_shape(this, p_index));
    if (java::fr_eq(object_shape, nullptr)) {
        return nullptr;
    }
    geometry::planar::RegularTileShape* bounding_shape = java::narrow<geometry::planar::RegularTileShape*>(object_shape->bounding_shape(java::narrow<geometry::planar::ShapeBoundingDirections*>(this->bounding_directions)));
    if (java::fr_eq(bounding_shape, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x65\x65\x2e\x69\x6e\x73\x65\x72\x74\x3a\x20\x62\x6f\x75\x6e\x64\x69\x6e\x67\x20\x73\x68\x61\x70\x65\x20\x6f\x66\x20\x54\x72\x65\x65\x4f\x62\x6a\x65\x63\x74\x20\x69\x73\x20\x6e\x75\x6c\x6c", 54));
        return nullptr;
    }
    datastructures::ShapeTree_Leaf* new_leaf = java::narrow<datastructures::ShapeTree_Leaf*>(new datastructures::ShapeTree_Leaf(p_object, p_index, nullptr, bounding_shape));
    this->insert(new_leaf);
    return java::narrow<datastructures::ShapeTree_Leaf*>(new_leaf);
}

java::Array<datastructures::ShapeTree_Leaf*> ShapeTree::to_array() {
    java::Array<datastructures::ShapeTree_Leaf*> result = java::Array<datastructures::ShapeTree_Leaf*>(this->leaf_count);
    if (java::fr_eq(result.length, 0)) {
        return result;
    }
    datastructures::ShapeTree_TreeNode* curr_node = java::narrow<datastructures::ShapeTree_TreeNode*>(this->root);
    int32_t curr_index = java::fr_num(0);
    for (; ; ) {
        while ((java::narrow<datastructures::ShapeTree_InnerNode*>(curr_node) != nullptr)) {
                (java::fr_assign(curr_node, java::narrow<datastructures::ShapeTree_InnerNode*>(curr_node)->first_child));
            }
        (java::fr_assign(result[curr_index], java::narrow<datastructures::ShapeTree_Leaf*>(curr_node)));
        ++curr_index;
        datastructures::ShapeTree_InnerNode* curr_parent = java::narrow<datastructures::ShapeTree_InnerNode*>(curr_node->parent);
        while (((!java::fr_eq(curr_parent, nullptr)) && java::fr_eq(curr_parent->second_child, curr_node))) {
                (java::fr_assign(curr_node, curr_parent));
                (java::fr_assign(curr_parent, curr_node->parent));
            }
        if (java::fr_eq(curr_parent, nullptr)) {
            break;
        }
        (java::fr_assign(curr_node, curr_parent->second_child));
    }
    return result;
}

void ShapeTree::remove(java::Array<datastructures::ShapeTree_Leaf*> p_entries) {
    if (java::fr_eq(p_entries, nullptr)) {
        return;
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_entries.length) < 0); ++i) {
        this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(p_entries[i]));
    }
}

int32_t ShapeTree::size() {
    return java::fr_num(this->leaf_count);
}

void ShapeTree::statistics(QString p_message) {
    java::Array<datastructures::ShapeTree_Leaf*> leaf_arr = this->to_array();
    double cumulative_depth = java::fr_num(0);
    int32_t maximum_depth = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, leaf_arr.length) < 0); ++i) {
        if ((!java::fr_eq(leaf_arr[i], nullptr))) {
            int32_t distance_to_root = java::fr_num(leaf_arr[i]->distance_to_root());
            (cumulative_depth += distance_to_root);
            (java::fr_assign(maximum_depth, java::lang::Math::max(maximum_depth, distance_to_root)));
        }
    }
    double everage_depth = java::fr_num((cumulative_depth / leaf_arr.length));
    java::lang::System::out.print(QString::fromUtf8("\x4d\x69\x6e\x41\x72\x65\x61\x54\x72\x65\x65\x3a\x20\x45\x6e\x74\x72\x79\x20\x63\x6f\x75\x6e\x74\x3a\x20", 26));
    java::lang::System::out.print(leaf_arr.length);
    java::lang::System::out.print(QString::fromUtf8("\x20\x6c\x6f\x67\x3a\x20", 6));
    java::lang::System::out.print(java::lang::Math::round(java::lang::Math::log(leaf_arr.length)));
    java::lang::System::out.print(QString::fromUtf8("\x20\x45\x76\x65\x72\x61\x67\x65\x20\x64\x65\x70\x74\x68\x3a\x20", 16));
    java::lang::System::out.print(java::lang::Math::round(everage_depth));
    java::lang::System::out.print(QString::fromUtf8("\x20", 1));
    java::lang::System::out.print(QString::fromUtf8("\x20\x4d\x61\x78\x69\x6d\x75\x6d\x20\x64\x65\x70\x74\x68\x3a\x20", 16));
    java::lang::System::out.print(maximum_depth);
    java::lang::System::out.print(QString::fromUtf8("\x20", 1));
    java::lang::System::out.println(p_message);
}



ShapeTree_TreeEntry::ShapeTree_TreeEntry(datastructures::ShapeTree_Storable* p_object, int32_t p_shape_index_in_object) {
    (java::fr_assign(this->object, p_object));
    (java::fr_assign(this->shape_index_in_object, p_shape_index_in_object));
}



ShapeTree_InnerNode::ShapeTree_InnerNode(geometry::planar::RegularTileShape* p_bounding_shape, datastructures::ShapeTree_InnerNode* p_parent) {
    (java::fr_assign(bounding_shape, p_bounding_shape));
    (java::fr_assign(parent, p_parent));
    (java::fr_assign(this->first_child, nullptr));
    (java::fr_assign(this->second_child, nullptr));
}

ShapeTree_Leaf::ShapeTree_Leaf(datastructures::ShapeTree_Storable* p_object, int32_t p_index, datastructures::ShapeTree_InnerNode* p_parent, geometry::planar::RegularTileShape* p_bounding_shape) {
    (java::fr_assign(bounding_shape, p_bounding_shape));
    (java::fr_assign(parent, p_parent));
    (java::fr_assign(this->object, p_object));
    (java::fr_assign(this->shape_index_in_object, p_index));
    this->is_leaf = true;
}

int32_t ShapeTree_Leaf::compareTo(datastructures::ShapeTree_Leaf* p_other) {
    int32_t result = java::fr_num(this->object->compareTo(p_other->object));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, (this->shape_index_in_object - p_other->shape_index_in_object)));
    }
    return java::fr_num(result);
}

int32_t ShapeTree_Leaf::distance_to_root() {
    int32_t result = java::fr_num(1);
    datastructures::ShapeTree_InnerNode* curr_parent = java::narrow<datastructures::ShapeTree_InnerNode*>(this->parent);
    while ((!java::fr_eq(curr_parent->parent, nullptr))) {
            (java::fr_assign(curr_parent, curr_parent->parent));
            ++result;
        }
    return java::fr_num(result);
}
}
