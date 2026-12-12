#include "datastructures/MinAreaTree.h"
#include "datastructures/fr_package.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/RegularTileShape.h"

namespace datastructures {
MinAreaTree::MinAreaTree(geometry::planar::ShapeBoundingDirections* p_directions) : datastructures::ShapeTree(p_directions) {
    this->node_stack = new datastructures::ArrayStack<datastructures::ShapeTree_TreeNode*>(10000);

}

MinAreaTree::MinAreaTree() {
    this->node_stack = new datastructures::ArrayStack<datastructures::ShapeTree_TreeNode*>(10000);
}

java::util::TreeSet<datastructures::ShapeTree_Leaf*>* MinAreaTree::overlaps(geometry::planar::RegularTileShape* p_shape) {
    java::util::TreeSet<datastructures::ShapeTree_Leaf*>* found_overlaps = java::narrow<java::util::TreeSet<datastructures::ShapeTree_Leaf*>*>(new java::util::TreeSet<datastructures::ShapeTree_Leaf*>());
    if (java::fr_eq(this->root, nullptr)) {
        return java::narrow<java::util::TreeSet<datastructures::ShapeTree_Leaf*>*>(found_overlaps);
    }
    this->node_stack->reset();
    this->node_stack->push(this->root);
    datastructures::ShapeTree_TreeNode* curr_node = nullptr;
    for (; ; ) {
        (java::fr_assign(curr_node, this->node_stack->pop()));
        if (java::fr_eq(curr_node, nullptr)) {
            break;
        }
        if (curr_node->bounding_shape->intersects(p_shape)) {
            if (curr_node->is_leaf) {
                found_overlaps->add(static_cast<datastructures::ShapeTree_Leaf*>(curr_node));
            } else {
                datastructures::ShapeTree_InnerNode* inner = static_cast<datastructures::ShapeTree_InnerNode*>(curr_node);
                this->node_stack->push(inner->first_child);
                this->node_stack->push(inner->second_child);
            }
        }
    }
    return java::narrow<java::util::TreeSet<datastructures::ShapeTree_Leaf*>*>(found_overlaps);
}

void MinAreaTree::insert(datastructures::ShapeTree_Leaf* p_leaf) {
    ++this->leaf_count;
    if (java::fr_eq(root, nullptr)) {
        (java::fr_assign(root, p_leaf));
        return;
    }
    datastructures::ShapeTree_Leaf* leaf_to_replace = java::narrow<datastructures::ShapeTree_Leaf*>(this->position_locate(java::narrow<datastructures::ShapeTree_TreeNode*>(root), java::narrow<datastructures::ShapeTree_Leaf*>(p_leaf)));
    geometry::planar::RegularTileShape* new_bounds = java::narrow<geometry::planar::RegularTileShape*>(p_leaf->bounding_shape->union_(leaf_to_replace->bounding_shape));
    datastructures::ShapeTree_InnerNode* curr_parent = java::narrow<datastructures::ShapeTree_InnerNode*>(leaf_to_replace->parent);
    datastructures::ShapeTree_InnerNode* new_node = java::narrow<datastructures::ShapeTree_InnerNode*>(new datastructures::ShapeTree_InnerNode(new_bounds, curr_parent));
    if ((!java::fr_eq(leaf_to_replace->parent, nullptr))) {
        if (java::fr_eq(leaf_to_replace, curr_parent->first_child)) {
            (java::fr_assign(curr_parent->first_child, new_node));
        } else {
            (java::fr_assign(curr_parent->second_child, new_node));
        }
    }
    (java::fr_assign(leaf_to_replace->parent, new_node));
    (java::fr_assign(p_leaf->parent, new_node));
    (java::fr_assign(new_node->first_child, leaf_to_replace));
    (java::fr_assign(new_node->second_child, p_leaf));
    if (java::fr_eq(root, leaf_to_replace)) {
        (java::fr_assign(root, new_node));
    }
}

datastructures::ShapeTree_Leaf* MinAreaTree::position_locate(datastructures::ShapeTree_TreeNode* p_curr_node, datastructures::ShapeTree_Leaf* p_leaf_to_insert) {
    datastructures::ShapeTree_TreeNode* curr_node = java::narrow<datastructures::ShapeTree_TreeNode*>(p_curr_node);
    while (!curr_node->is_leaf) {
            datastructures::ShapeTree_InnerNode* curr_inner_node = static_cast<datastructures::ShapeTree_InnerNode*>(curr_node);
            geometry::planar::RegularTileShape* old_bounds = java::narrow<geometry::planar::RegularTileShape*>(curr_inner_node->bounding_shape);
            geometry::planar::RegularTileShape* grown_bounds = java::narrow<geometry::planar::RegularTileShape*>(p_leaf_to_insert->bounding_shape->union_(old_bounds));
            (java::fr_assign(curr_inner_node->bounding_shape, grown_bounds));
            if (old_bounds != grown_bounds)
                delete old_bounds;
            geometry::planar::RegularTileShape* first_child_shape = java::narrow<geometry::planar::RegularTileShape*>(curr_inner_node->first_child->bounding_shape);
            geometry::planar::RegularTileShape* union_with_first_child_shape = java::narrow<geometry::planar::RegularTileShape*>(p_leaf_to_insert->bounding_shape->union_(first_child_shape));
            double first_area_increase = java::fr_num((union_with_first_child_shape->area() - first_child_shape->area()));
            delete union_with_first_child_shape;
            geometry::planar::RegularTileShape* second_child_shape = java::narrow<geometry::planar::RegularTileShape*>(curr_inner_node->second_child->bounding_shape);
            geometry::planar::RegularTileShape* union_with_second_child_shape = java::narrow<geometry::planar::RegularTileShape*>(p_leaf_to_insert->bounding_shape->union_(second_child_shape));
            double second_area_increase = java::fr_num((union_with_second_child_shape->area() - second_child_shape->area()));
            delete union_with_second_child_shape;
            if ((java::fr_cmp(first_area_increase, second_area_increase) <= 0)) {
                (java::fr_assign(curr_node, curr_inner_node->first_child));
            } else {
                (java::fr_assign(curr_node, curr_inner_node->second_child));
            }
        }
    return static_cast<datastructures::ShapeTree_Leaf*>(curr_node);
}

void MinAreaTree::remove_leaf(datastructures::ShapeTree_Leaf* p_leaf) {
    if (java::fr_eq(p_leaf, nullptr)) {
        return;
    }
    datastructures::ShapeTree_InnerNode* parent = java::narrow<datastructures::ShapeTree_InnerNode*>(p_leaf->parent);
    (java::fr_assign(p_leaf->bounding_shape, nullptr));
    (java::fr_assign(p_leaf->parent, nullptr));
    (java::fr_assign(p_leaf->object, nullptr));
    --this->leaf_count;
    if (java::fr_eq(parent, nullptr)) {
        (java::fr_assign(root, nullptr));
        delete p_leaf;
        return;
    }
    datastructures::ShapeTree_TreeNode* other_leaf = nullptr;
    if (java::fr_eq(parent->second_child, p_leaf)) {
        (java::fr_assign(other_leaf, parent->first_child));
    } else     if (java::fr_eq(parent->first_child, p_leaf)) {
        (java::fr_assign(other_leaf, parent->second_child));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4d\x69\x6e\x41\x72\x65\x61\x54\x72\x65\x65\x2e\x72\x65\x6d\x6f\x76\x65\x5f\x6c\x65\x61\x66\x3a\x20\x70\x61\x72\x65\x6e\x74\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 44));
        (java::fr_assign(other_leaf, nullptr));
    }
    datastructures::ShapeTree_InnerNode* grand_parent = java::narrow<datastructures::ShapeTree_InnerNode*>(parent->parent);
    (java::fr_assign(other_leaf->parent, grand_parent));
    if (java::fr_eq(grand_parent, nullptr)) {
        (java::fr_assign(root, other_leaf));
    } else {
        if (java::fr_eq(grand_parent->second_child, parent)) {
            (java::fr_assign(grand_parent->second_child, other_leaf));
        } else         if (java::fr_eq(grand_parent->first_child, parent)) {
            (java::fr_assign(grand_parent->first_child, other_leaf));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x4d\x69\x6e\x41\x72\x65\x61\x54\x72\x65\x65\x2e\x72\x65\x6d\x6f\x76\x65\x5f\x6c\x65\x61\x66\x3a\x20\x67\x72\x61\x6e\x64\x5f\x70\x61\x72\x65\x6e\x74\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 50));
        }
    }
    (java::fr_assign(parent->parent, nullptr));
    (java::fr_assign(parent->first_child, nullptr));
    (java::fr_assign(parent->second_child, nullptr));
    delete parent->bounding_shape;
    (java::fr_assign(parent->bounding_shape, nullptr));
    datastructures::ShapeTree_InnerNode* node_to_recalculate = java::narrow<datastructures::ShapeTree_InnerNode*>(grand_parent);
    while ((!java::fr_eq(node_to_recalculate, nullptr))) {
            geometry::planar::RegularTileShape* new_bounds = java::narrow<geometry::planar::RegularTileShape*>(node_to_recalculate->second_child->bounding_shape->union_(node_to_recalculate->first_child->bounding_shape));
            if (new_bounds->contains(java::narrow<geometry::planar::RegularTileShape*>(node_to_recalculate->bounding_shape))) {
                delete new_bounds;
                break;
            }
            delete node_to_recalculate->bounding_shape;
            (java::fr_assign(node_to_recalculate->bounding_shape, new_bounds));
            (java::fr_assign(node_to_recalculate, node_to_recalculate->parent));
        }
    delete p_leaf;
    delete parent;
}
}
