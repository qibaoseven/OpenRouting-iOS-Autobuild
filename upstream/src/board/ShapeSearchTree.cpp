#include "board/ShapeSearchTree.h"
#include "board/fr_package.h"
#include <memory>
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "rules/ClearanceMatrix.h"
#include "datastructures/Signum.h"
#include "rules/ClearanceMatrix.h"
#include "datastructures/Signum.h"
#include "datastructures/MinAreaTree.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/ShapeBoundingDirections.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/PolylineShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
namespace {
// offset() and enlarge() return their source, an EMPTY singleton or a fresh shape.
void drop_derived_shape(geometry::planar::Shape* p_derived, geometry::planar::Shape* p_src)
{
    if (p_derived == nullptr || p_derived == p_src
        || p_derived == geometry::planar::IntOctagon::EMPTY
        || p_derived == geometry::planar::IntBox::EMPTY
        || p_derived == geometry::planar::Simplex::EMPTY) {
        return;
    }
    auto drop_lines = [](geometry::planar::Simplex* s) {
        for (int32_t i = 0; i < s->arr.length; ++i) {
            delete s->arr[i]->a;
            delete s->arr[i]->b;
            delete s->arr[i]->dir;
            delete s->arr[i];
        }
    };
    if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_derived)) {
        delete box->ll;
        delete box->ur;
    } else if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(p_derived)) {
        // The cached to_Simplex() only served temporary intersects() checks here.
        geometry::planar::Simplex* s = oct->precalculated_to_simplex;
        if (s != nullptr && s != geometry::planar::Simplex::EMPTY) {
            oct->precalculated_to_simplex = nullptr;
            drop_lines(s);
            delete s;
        }
    } else if (geometry::planar::Simplex* s = java::narrow<geometry::planar::Simplex*>(p_derived)) {
        // Simplex::offset/enlarge build every line of the result fresh.
        drop_lines(s);
    }
    delete p_derived;
}

// bounding_shape() converts IntBox, IntOctagon and Circle into a new shape unless the bounding
// directions match the shape; Simplex and PolygonShape return a cache.
void drop_bounds(geometry::planar::RegularTileShape* p_bounds, geometry::planar::ConvexShape* p_shape)
{
    if (java::narrow<geometry::planar::IntBox*>(p_shape) == nullptr && java::narrow<geometry::planar::IntOctagon*>(p_shape) == nullptr
            && java::narrow<geometry::planar::Circle*>(p_shape) == nullptr)
        return;
    drop_derived_shape(p_bounds, p_shape);
}

// After a merge the shapes of p_from_trace except p_kept_no belong to the merged trace.
void release_moved_tree_shapes(board::PolylineTrace* p_from_trace, datastructures::ShapeTree* p_tree, int32_t p_kept_no)
{
    if (p_from_trace->search_trees_info == nullptr)
        return;
    java::Array<geometry::planar::TileShape*> shapes = p_from_trace->search_trees_info->get_precalculated_tree_shapes(p_tree);
    for (int32_t i = 0; i < shapes.length; ++i) {
        if (i != p_kept_no)
            shapes[i] = nullptr;
    }
}
}

int32_t ShapeSearchTree::last_generated_id_no = 0;

ShapeSearchTree::ShapeSearchTree(geometry::planar::ShapeBoundingDirections* p_directions, board::BasicBoard* p_board, int32_t p_compensated_clearance_class_no) : datastructures::MinAreaTree(p_directions) {
    (java::fr_assign(this->compensated_clearance_class_no, p_compensated_clearance_class_no));
    (java::fr_assign(this->board, p_board));
}

bool ShapeSearchTree::is_clearance_compensation_used() {
    return java::fr_num((java::fr_cmp(this->compensated_clearance_class_no, 0) > 0));
}

int32_t ShapeSearchTree::clearance_compensation_value(int32_t p_clearance_class_no, int32_t p_layer) {
    if ((java::fr_cmp(p_clearance_class_no, 0) <= 0)) {
        return java::fr_num(0);
    }
    int32_t result = java::fr_num((this->board->rules->clearance_matrix->value(java::fr_num(p_clearance_class_no), java::fr_num(this->compensated_clearance_class_no), java::fr_num(p_layer)) - this->board->rules->clearance_matrix->clearance_compensation_value(java::fr_num(this->compensated_clearance_class_no), java::fr_num(p_layer))));
    return java::fr_num(java::lang::Math::max(result, 0));
}

void ShapeSearchTree::change_entries(board::PolylineTrace* p_obj, geometry::planar::Polyline* p_new_polyline, int32_t p_keep_at_start_count, int32_t p_keep_at_end_count) {
    int32_t compensated_half_width = java::fr_num((p_obj->get_half_width() + this->clearance_compensation_value(java::fr_num(p_obj->clearance_class_no()), java::fr_num(p_obj->get_layer()))));
    java::Array<geometry::planar::TileShape*> changed_shapes = this->offset_shapes(java::narrow<geometry::planar::Polyline*>(p_new_polyline), java::fr_num(compensated_half_width), java::fr_num(p_keep_at_start_count), java::fr_num(((p_new_polyline->arr.length - 1) - p_keep_at_end_count)));
    int32_t old_shape_count = java::fr_num(p_obj->tree_shape_count(java::narrow<datastructures::ShapeTree*>(this)));
    int32_t new_shape_count = java::fr_num(((changed_shapes.length + p_keep_at_start_count) + p_keep_at_end_count));
    java::Array<datastructures::ShapeTree_Leaf*> new_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>(new_shape_count);
    java::Array<geometry::planar::TileShape*> new_precalculated_tree_shapes = java::Array<geometry::planar::TileShape*>(new_shape_count);
    java::Array<datastructures::ShapeTree_Leaf*> old_entries = p_obj->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    for (int32_t i = 0; (java::fr_cmp(i, p_keep_at_start_count) < 0); ++i) {
        (java::fr_assign(new_leaf_arr[i], old_entries[i]));
        (java::fr_assign(new_precalculated_tree_shapes[i], p_obj->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(i))));
    }
    for (int32_t i = p_keep_at_start_count; (java::fr_cmp(i, (old_shape_count - p_keep_at_end_count)) < 0); ++i) {
        this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(old_entries[i]));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_keep_at_end_count) < 0); ++i) {
        int32_t new_index = java::fr_num(((new_shape_count - p_keep_at_end_count) + i));
        int32_t old_index = java::fr_num(((old_shape_count - p_keep_at_end_count) + i));
        (java::fr_assign(new_leaf_arr[new_index], old_entries[old_index]));
        (java::fr_assign(new_leaf_arr[new_index]->shape_index_in_object, new_index));
        (java::fr_assign(new_precalculated_tree_shapes[new_index], p_obj->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(old_index))));
    }
    for (int32_t i = p_keep_at_start_count; (java::fr_cmp(i, (new_shape_count - p_keep_at_end_count)) < 0); ++i) {
        (java::fr_assign(new_precalculated_tree_shapes[i], changed_shapes[(i - p_keep_at_start_count)]));
    }
    p_obj->set_precalculated_tree_shapes(new_precalculated_tree_shapes, java::narrow<board::ShapeSearchTree*>(this));
    for (int32_t i = p_keep_at_start_count; (java::fr_cmp(i, (new_shape_count - p_keep_at_end_count)) < 0); ++i) {
        (java::fr_assign(new_leaf_arr[i], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_obj), java::fr_num(i))));
    }
    p_obj->set_search_tree_entries(new_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
}

void ShapeSearchTree::merge_entries_in_front(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no) {
    int32_t compensated_half_width = java::fr_num((p_to_trace->get_half_width() + this->clearance_compensation_value(java::fr_num(p_to_trace->clearance_class_no()), java::fr_num(p_to_trace->get_layer()))));
    java::Array<geometry::planar::TileShape*> link_shapes = this->offset_shapes(java::narrow<geometry::planar::Polyline*>(p_joined_polyline), java::fr_num(compensated_half_width), java::fr_num(p_from_entry_no), java::fr_num(p_to_entry_no));
    bool change_order = java::fr_num(p_from_trace->first_corner()->equals(p_to_trace->first_corner()));
    int32_t from_shape_count_minus_1 = java::fr_num((p_from_trace->tile_shape_count() - 1));
    int32_t remove_no;
    if (change_order) {
        (java::fr_assign(remove_no, 0));
    } else {
        (java::fr_assign(remove_no, from_shape_count_minus_1));
    }
    java::Array<datastructures::ShapeTree_Leaf*> from_trace_entries = p_from_trace->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    java::Array<datastructures::ShapeTree_Leaf*> to_trace_entries = p_to_trace->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(from_trace_entries[remove_no]));
    this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(to_trace_entries[0]));
    int32_t new_shape_count = java::fr_num((((from_trace_entries.length + link_shapes.length) + to_trace_entries.length) - 2));
    java::Array<datastructures::ShapeTree_Leaf*> new_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>(new_shape_count);
    int32_t old_to_shape_count = java::fr_num(to_trace_entries.length);
    java::Array<geometry::planar::TileShape*> new_precalculated_tree_shapes = java::Array<geometry::planar::TileShape*>(new_shape_count);
    for (int32_t i = 0; (java::fr_cmp(i, from_shape_count_minus_1) < 0); ++i) {
        int32_t from_no;
        if (change_order) {
            (java::fr_assign(from_no, (from_shape_count_minus_1 - i)));
        } else {
            (java::fr_assign(from_no, i));
        }
        (java::fr_assign(new_precalculated_tree_shapes[i], p_from_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(from_no))));
        (java::fr_assign(new_leaf_arr[i], from_trace_entries[from_no]));
        (java::fr_assign(new_leaf_arr[i]->object, p_to_trace));
        (java::fr_assign(new_leaf_arr[i]->shape_index_in_object, i));
    }
    for (int32_t i = 1; (java::fr_cmp(i, old_to_shape_count) < 0); ++i) {
        int32_t curr_ind = java::fr_num((((from_shape_count_minus_1 + link_shapes.length) + i) - 1));
        (java::fr_assign(new_precalculated_tree_shapes[curr_ind], p_to_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(i))));
        (java::fr_assign(new_leaf_arr[curr_ind], to_trace_entries[i]));
        (java::fr_assign(new_leaf_arr[curr_ind]->shape_index_in_object, curr_ind));
    }
    for (int32_t i = 0; (java::fr_cmp(i, link_shapes.length) < 0); ++i) {
        int32_t curr_ind = java::fr_num((from_shape_count_minus_1 + i));
        (java::fr_assign(new_precalculated_tree_shapes[curr_ind], link_shapes[i]));
    }
    p_to_trace->set_precalculated_tree_shapes(new_precalculated_tree_shapes, java::narrow<board::ShapeSearchTree*>(this));
    release_moved_tree_shapes(p_from_trace, this, remove_no);
    for (int32_t i = 0; (java::fr_cmp(i, link_shapes.length) < 0); ++i) {
        int32_t curr_ind = java::fr_num((from_shape_count_minus_1 + i));
        (java::fr_assign(new_leaf_arr[curr_ind], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_to_trace), java::fr_num(curr_ind))));
    }
    p_to_trace->set_search_tree_entries(new_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
}

void ShapeSearchTree::merge_entries_at_end(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no) {
    int32_t compensated_half_width = java::fr_num((p_to_trace->get_half_width() + this->clearance_compensation_value(java::fr_num(p_to_trace->clearance_class_no()), java::fr_num(p_to_trace->get_layer()))));
    java::Array<geometry::planar::TileShape*> link_shapes = this->offset_shapes(java::narrow<geometry::planar::Polyline*>(p_joined_polyline), java::fr_num(compensated_half_width), java::fr_num(p_from_entry_no), java::fr_num(p_to_entry_no));
    bool change_order = java::fr_num(p_from_trace->last_corner()->equals(p_to_trace->last_corner()));
    java::Array<datastructures::ShapeTree_Leaf*> from_trace_entries = p_from_trace->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    java::Array<datastructures::ShapeTree_Leaf*> to_trace_entries = p_to_trace->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    int32_t to_shape_count_minus_1 = java::fr_num((p_to_trace->tile_shape_count() - 1));
    this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(to_trace_entries[to_shape_count_minus_1]));
    int32_t remove_no;
    if (change_order) {
        (java::fr_assign(remove_no, (p_from_trace->tile_shape_count() - 1)));
    } else {
        (java::fr_assign(remove_no, 0));
    }
    this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(from_trace_entries[remove_no]));
    int32_t new_shape_count = java::fr_num((((from_trace_entries.length + link_shapes.length) + to_trace_entries.length) - 2));
    java::Array<datastructures::ShapeTree_Leaf*> new_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>(new_shape_count);
    java::Array<geometry::planar::TileShape*> new_precalculated_tree_shapes = java::Array<geometry::planar::TileShape*>(new_shape_count);
    for (int32_t i = 0; (java::fr_cmp(i, to_shape_count_minus_1) < 0); ++i) {
        (java::fr_assign(new_precalculated_tree_shapes[i], p_to_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(i))));
        (java::fr_assign(new_leaf_arr[i], to_trace_entries[i]));
    }
    for (int32_t i = 1; (java::fr_cmp(i, from_trace_entries.length) < 0); ++i) {
        int32_t curr_ind = java::fr_num((((to_shape_count_minus_1 + link_shapes.length) + i) - 1));
        int32_t from_no;
        if (change_order) {
            (java::fr_assign(from_no, ((from_trace_entries.length - i) - 1)));
        } else {
            (java::fr_assign(from_no, i));
        }
        (java::fr_assign(new_precalculated_tree_shapes[curr_ind], p_from_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(from_no))));
        (java::fr_assign(new_leaf_arr[curr_ind], from_trace_entries[from_no]));
        (java::fr_assign(new_leaf_arr[curr_ind]->object, p_to_trace));
        (java::fr_assign(new_leaf_arr[curr_ind]->shape_index_in_object, curr_ind));
    }
    for (int32_t i = 0; (java::fr_cmp(i, link_shapes.length) < 0); ++i) {
        int32_t curr_ind = java::fr_num((to_shape_count_minus_1 + i));
        (java::fr_assign(new_precalculated_tree_shapes[curr_ind], link_shapes[i]));
    }
    p_to_trace->set_precalculated_tree_shapes(new_precalculated_tree_shapes, java::narrow<board::ShapeSearchTree*>(this));
    release_moved_tree_shapes(p_from_trace, this, remove_no);
    for (int32_t i = 0; (java::fr_cmp(i, link_shapes.length) < 0); ++i) {
        int32_t curr_ind = java::fr_num((to_shape_count_minus_1 + i));
        (java::fr_assign(new_leaf_arr[curr_ind], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_to_trace), java::fr_num(curr_ind))));
    }
    p_to_trace->set_search_tree_entries(new_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
}

void ShapeSearchTree::reuse_entries_after_cutout(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_start_piece, board::PolylineTrace* p_end_piece) {
    java::Array<datastructures::ShapeTree_Leaf*> start_piece_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>((p_start_piece->polyline()->arr.length - 2));
    java::Array<datastructures::ShapeTree_Leaf*> from_trace_entries = p_from_trace->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    for (int32_t i = 0; (java::fr_cmp(i, (start_piece_leaf_arr.length - 1)) < 0); ++i) {
        (java::fr_assign(start_piece_leaf_arr[i], from_trace_entries[i]));
        (java::fr_assign(start_piece_leaf_arr[i]->object, p_start_piece));
        (java::fr_assign(start_piece_leaf_arr[i]->shape_index_in_object, i));
        (java::fr_assign(from_trace_entries[i], nullptr));
    }
    (java::fr_assign(start_piece_leaf_arr[(start_piece_leaf_arr.length - 1)], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_start_piece), java::fr_num((start_piece_leaf_arr.length - 1)))));
    java::Array<datastructures::ShapeTree_Leaf*> end_piece_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>((p_end_piece->polyline()->arr.length - 2));
    (java::fr_assign(end_piece_leaf_arr[0], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_end_piece), java::fr_num(0))));
    for (int32_t i = 1; (java::fr_cmp(i, end_piece_leaf_arr.length) < 0); ++i) {
        int32_t from_index = java::fr_num(((from_trace_entries.length - end_piece_leaf_arr.length) + i));
        (java::fr_assign(end_piece_leaf_arr[i], from_trace_entries[from_index]));
        (java::fr_assign(end_piece_leaf_arr[i]->object, p_end_piece));
        (java::fr_assign(end_piece_leaf_arr[i]->shape_index_in_object, i));
        (java::fr_assign(from_trace_entries[from_index], nullptr));
    }
    p_start_piece->set_search_tree_entries(start_piece_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
    p_end_piece->set_search_tree_entries(end_piece_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
}

void ShapeSearchTree::overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, java::util::TreeSet<board::SearchTreeObject*>* p_obstacles) {
    java::util::Collection<datastructures::ShapeTree_TreeEntry*>* tree_entries = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(new java::util::LinkedList<datastructures::ShapeTree_TreeEntry*>());
    this->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, tree_entries);
    if ((!java::fr_eq(p_obstacles, nullptr))) {
        java::util::Iterator<datastructures::ShapeTree_TreeEntry*>* it = java::narrow<java::util::Iterator<datastructures::ShapeTree_TreeEntry*>*>(tree_entries->iterator());
        while (it->hasNext()) {
                datastructures::ShapeTree_TreeEntry* curr_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(java::narrow<datastructures::ShapeTree_TreeEntry*>(it->next()));
                p_obstacles->add(java::narrow<board::SearchTreeObject*>(curr_entry->object));
            }
        delete it;
    }
    for (auto* fr_fe_entry : java::iterate(tree_entries))
        delete fr_fe_entry;
    delete tree_entries;
}

java::util::TreeSet<board::SearchTreeObject*>* ShapeSearchTree::overlapping_objects(geometry::planar::ConvexShape* p_shape, int32_t p_layer) {
    java::util::TreeSet<board::SearchTreeObject*>* result = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(new java::util::TreeSet<board::SearchTreeObject*>());
    this->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), java::Array<int32_t>(0), result);
    return java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(result);
}

void ShapeSearchTree::overlapping_tree_entries(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_tree_entries) {
    this->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), java::Array<int32_t>(0), p_tree_entries);
}

void ShapeSearchTree::overlapping_tree_entries(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_tree_entries) {
    if (java::fr_eq(p_shape, nullptr)) {
        return;
    }
    if (java::fr_eq(p_tree_entries, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x53\x68\x61\x70\x65\x53\x65\x61\x72\x63\x68\x54\x72\x65\x65\x2e\x6f\x76\x65\x72\x6c\x61\x70\x73\x3a\x20\x70\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x65\x6e\x74\x72\x69\x65\x73\x20\x69\x73\x20\x6e\x75\x6c\x6c", 58));
        return;
    }
    geometry::planar::RegularTileShape* bounds = java::narrow<geometry::planar::RegularTileShape*>(p_shape->bounding_shape(bounding_directions));
    if (java::fr_eq(bounds, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x53\x68\x61\x70\x65\x53\x65\x61\x72\x63\x68\x54\x72\x65\x65\x2e\x6f\x76\x65\x72\x6c\x61\x70\x73\x3a\x20\x70\x5f\x73\x68\x61\x70\x65\x20\x6e\x6f\x74\x20\x62\x6f\x75\x6e\x64\x65\x64", 51));
        return;
    }
    java::util::Collection<datastructures::ShapeTree_Leaf*>* tmp_list = java::narrow<java::util::Collection<datastructures::ShapeTree_Leaf*>*>(this->overlaps(java::narrow<geometry::planar::RegularTileShape*>(bounds)));
    java::util::Iterator<datastructures::ShapeTree_Leaf*>* it = java::narrow<java::util::Iterator<datastructures::ShapeTree_Leaf*>*>(tmp_list->iterator());
    bool is_45_degree = java::fr_num((java::narrow<geometry::planar::IntOctagon*>(p_shape) != nullptr));
    while (it->hasNext()) {
            datastructures::ShapeTree_Leaf* curr_leaf = java::narrow<datastructures::ShapeTree_Leaf*>(java::narrow<datastructures::ShapeTree_Leaf*>(it->next()));
            board::SearchTreeObject* curr_object = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(curr_leaf->object));
            int32_t shape_index = java::fr_num(curr_leaf->shape_index_in_object);
            bool ignore_object = java::fr_num(((java::fr_cmp(p_layer, 0) >= 0) && (!java::fr_eq(curr_object->shape_layer(java::fr_num(shape_index)), p_layer))));
            if (!ignore_object) {
                for (int32_t i = 0; (java::fr_cmp(i, p_ignore_net_nos.length) < 0); ++i) {
                    if (!curr_object->is_obstacle(java::fr_num(p_ignore_net_nos[i]))) {
                        (java::fr_assign(ignore_object, true));
                    }
                }
            }
            if (!ignore_object) {
                geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(curr_object->get_tree_shape(this, curr_leaf->shape_index_in_object));
                bool add_item;
                if ((is_45_degree && (java::narrow<geometry::planar::IntOctagon*>(curr_shape) != nullptr))) {
                    (java::fr_assign(add_item, true));
                } else {
                    (java::fr_assign(add_item, curr_shape->intersects(p_shape)));
                }
                if (add_item) {
                    datastructures::ShapeTree_TreeEntry* new_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(new datastructures::ShapeTree_TreeEntry(curr_object, shape_index));
                    p_tree_entries->add(new_entry);
                }
            }
        }
    delete it;
    delete tmp_list;
    drop_bounds(bounds, p_shape);
}

void ShapeSearchTree::overlapping_tree_entries_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_cl_type, java::util::Collection<datastructures::ShapeTree_TreeEntry*>* p_obstacle_entries) {
    if (java::fr_eq(p_shape, nullptr)) {
        return;
    }
    if (java::fr_eq(p_obstacle_entries, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x53\x68\x61\x70\x65\x53\x65\x61\x72\x63\x68\x54\x72\x65\x65\x2e\x6f\x76\x65\x72\x6c\x61\x70\x73\x5f\x77\x69\x74\x68\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x3a\x20\x70\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x65\x6e\x74\x72\x69\x65\x73\x20\x69\x73\x20\x6e\x75\x6c\x6c", 73));
        return;
    }
    rules::ClearanceMatrix* cl_matrix = java::narrow<rules::ClearanceMatrix*>(this->board->rules->clearance_matrix);
    geometry::planar::RegularTileShape* bounds = java::narrow<geometry::planar::RegularTileShape*>(p_shape->bounding_shape(bounding_directions));
    const bool bounds_derived = bounds != nullptr;
    if (java::fr_eq(bounds, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x53\x68\x61\x70\x65\x53\x65\x61\x72\x63\x68\x54\x72\x65\x65\x2e\x6f\x76\x65\x72\x6c\x61\x70\x73\x5f\x77\x69\x74\x68\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x3a\x20\x70\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x6f\x74\x20\x62\x6f\x75\x6e\x64\x65\x64", 69));
        (java::fr_assign(bounds, board->get_bounding_box()));
    }
    int32_t max_clearance = java::fr_num(static_cast<int32_t>((1.2 * cl_matrix->max_value(java::fr_num(p_cl_type), java::fr_num(p_layer)))));
    geometry::planar::RegularTileShape* offset_bounds = java::narrow<geometry::planar::RegularTileShape*>(java::narrow<geometry::planar::RegularTileShape*>(bounds->offset(max_clearance)));
    java::util::Collection<datastructures::ShapeTree_Leaf*>* tmp_list = java::narrow<java::util::Collection<datastructures::ShapeTree_Leaf*>*>(this->overlaps(java::narrow<geometry::planar::RegularTileShape*>(offset_bounds)));
    java::util::Iterator<datastructures::ShapeTree_Leaf*>* it1 = java::narrow<java::util::Iterator<datastructures::ShapeTree_Leaf*>*>(tmp_list->iterator());
    java::util::TreeSet<board::ShapeSearchTree_EntrySortedByClearance*>* sorted_items = java::narrow<java::util::TreeSet<board::ShapeSearchTree_EntrySortedByClearance*>*>(new java::util::TreeSet<board::ShapeSearchTree_EntrySortedByClearance*>());
    while (it1->hasNext()) {
            datastructures::ShapeTree_Leaf* curr_leaf = java::narrow<datastructures::ShapeTree_Leaf*>(java::narrow<datastructures::ShapeTree_Leaf*>(it1->next()));
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_leaf->object));
            int32_t shape_index = java::fr_num(curr_leaf->shape_index_in_object);
            bool ignore_item = java::fr_num(((java::fr_cmp(p_layer, 0) >= 0) && (!java::fr_eq(curr_item->shape_layer(java::fr_num(shape_index)), p_layer))));
            if (!ignore_item) {
                for (int32_t i = 0; (java::fr_cmp(i, p_ignore_net_nos.length) < 0); ++i) {
                    if (!curr_item->is_obstacle(p_ignore_net_nos[i])) {
                        (java::fr_assign(ignore_item, true));
                    }
                }
            }
            if (!ignore_item) {
                int32_t curr_clearance = java::fr_num(cl_matrix->value(java::fr_num(p_cl_type), java::fr_num(curr_item->clearance_class_no()), java::fr_num(p_layer)));
                board::ShapeSearchTree_EntrySortedByClearance* sorted_ob = java::narrow<board::ShapeSearchTree_EntrySortedByClearance*>(new board::ShapeSearchTree_EntrySortedByClearance(curr_leaf, curr_clearance));
                sorted_items->add(sorted_ob);
            }
        }
    java::util::Iterator<board::ShapeSearchTree_EntrySortedByClearance*>* it = java::narrow<java::util::Iterator<board::ShapeSearchTree_EntrySortedByClearance*>*>(sorted_items->iterator());
    int32_t curr_half_clearance = java::fr_num(0);
    geometry::planar::ConvexShape* curr_offset_shape = java::narrow<geometry::planar::ConvexShape*>(p_shape);
    while (it->hasNext()) {
            board::ShapeSearchTree_EntrySortedByClearance* tmp_entry = java::narrow<board::ShapeSearchTree_EntrySortedByClearance*>(java::narrow<board::ShapeSearchTree_EntrySortedByClearance*>(it->next()));
            int32_t tmp_half_clearance = java::fr_num((tmp_entry->clearance / 2));
            if ((!java::fr_eq(tmp_half_clearance, curr_half_clearance))) {
                (java::fr_assign(curr_half_clearance, tmp_half_clearance));
                drop_derived_shape(curr_offset_shape, p_shape);
                (java::fr_assign(curr_offset_shape, java::narrow<geometry::planar::TileShape*>(p_shape->enlarge(curr_half_clearance))));
            }
            geometry::planar::TileShape* tmp_shape = java::narrow<geometry::planar::TileShape*>(tmp_entry->leaf->object->get_tree_shape(this, tmp_entry->leaf->shape_index_in_object));
            geometry::planar::Shape* tmp_enlarged = tmp_shape->enlarge(curr_half_clearance);
            geometry::planar::ConvexShape* tmp_offset_shape = java::narrow<geometry::planar::ConvexShape*>(tmp_enlarged);
            if (curr_offset_shape->intersects(tmp_offset_shape)) {
                p_obstacle_entries->add(new datastructures::ShapeTree_TreeEntry(tmp_entry->leaf->object, tmp_entry->leaf->shape_index_in_object));
            }
            drop_derived_shape(tmp_enlarged, tmp_shape);
        }
    drop_derived_shape(curr_offset_shape, p_shape);
    drop_derived_shape(offset_bounds, bounds);
    if (bounds_derived)
        drop_bounds(bounds, p_shape);
    delete it;
    for (auto* fr_fe_sorted : java::iterate(sorted_items))
        delete fr_fe_sorted;
    delete sorted_items;
    delete it1;
    delete tmp_list;
}

void ShapeSearchTree::overlapping_objects_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_cl_type, java::util::TreeSet<board::SearchTreeObject*>* p_obstacles) {
    java::util::Collection<datastructures::ShapeTree_TreeEntry*>* tree_entries = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(new java::util::LinkedList<datastructures::ShapeTree_TreeEntry*>());
    if (this->is_clearance_compensation_used()) {
        this->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, tree_entries);
    } else {
        this->overlapping_tree_entries_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, java::fr_num(p_cl_type), tree_entries);
    }
    if ((!java::fr_eq(p_obstacles, nullptr))) {
        java::util::Iterator<datastructures::ShapeTree_TreeEntry*>* it = java::narrow<java::util::Iterator<datastructures::ShapeTree_TreeEntry*>*>(tree_entries->iterator());
        while (it->hasNext()) {
                datastructures::ShapeTree_TreeEntry* curr_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(java::narrow<datastructures::ShapeTree_TreeEntry*>(it->next()));
                p_obstacles->add(java::narrow<board::SearchTreeObject*>(curr_entry->object));
            }
        delete it;
    }
    for (auto* fr_fe_entry : java::iterate(tree_entries))
        delete fr_fe_entry;
    delete tree_entries;
}

java::util::TreeSet<board::Item*>* ShapeSearchTree::overlapping_items_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class) {
    java::util::TreeSet<board::SearchTreeObject*>* overlaps = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(new java::util::TreeSet<board::SearchTreeObject*>());
    this->overlapping_objects_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, java::fr_num(p_clearance_class), overlaps);
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_object : java::iterate(overlaps)) {
        board::SearchTreeObject* curr_object = java::narrow<board::SearchTreeObject*>(fr_fe_curr_object);
{
        if ((java::narrow<board::Item*>(curr_object) != nullptr)) {
            result->add(java::narrow<board::Item*>(curr_object));
        }
    }
    }
    delete overlaps;
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

java::util::Collection<datastructures::ShapeTree_TreeEntry*>* ShapeSearchTree::overlapping_tree_entries_with_clearance(geometry::planar::ConvexShape* p_shape, int32_t p_layer, java::Array<int32_t> p_ignore_net_nos, int32_t p_clearance_class) {
    java::util::Collection<datastructures::ShapeTree_TreeEntry*>* result = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(new java::util::LinkedList<datastructures::ShapeTree_TreeEntry*>());
    if (this->is_clearance_compensation_used()) {
        this->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, result);
    } else {
        this->overlapping_tree_entries_with_clearance(java::narrow<geometry::planar::ConvexShape*>(p_shape), java::fr_num(p_layer), p_ignore_net_nos, java::fr_num(p_clearance_class), result);
    }
    return java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(result);
}

void ShapeSearchTree::reduce_trace_shape_at_tie_pin(board::Pin* p_tie_pin, board::PolylineTrace* p_trace) {
    geometry::planar::TileShape* pin_shape = java::narrow<geometry::planar::TileShape*>(p_tie_pin->get_tree_shape_on_layer(java::narrow<board::ShapeSearchTree*>(this), java::fr_num(p_trace->get_layer())));
    geometry::planar::FloatPoint* compare_corner = nullptr;
    int32_t trace_shape_no;
    if (p_trace->first_corner()->equals(p_tie_pin->get_center())) {
        (java::fr_assign(trace_shape_no, 0));
        (java::fr_assign(compare_corner, p_trace->polyline()->corner_approx(java::fr_num(1))));
    } else     if (p_trace->last_corner()->equals(p_tie_pin->get_center())) {
        (java::fr_assign(trace_shape_no, (p_trace->corner_count() - 2)));
        (java::fr_assign(compare_corner, p_trace->polyline()->corner_approx(java::fr_num((p_trace->corner_count() - 2)))));
    } else {
        return;
    }
    geometry::planar::TileShape* trace_shape = java::narrow<geometry::planar::TileShape*>(p_trace->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(trace_shape_no)));
    geometry::planar::TileShape* intersection = java::narrow<geometry::planar::TileShape*>(trace_shape->intersection(pin_shape));
    if ((java::fr_cmp(intersection->dimension(), 2) < 0)) {
        return;
    }
    java::Array<geometry::planar::TileShape*> shape_pieces = trace_shape->cutout(pin_shape);
    geometry::planar::TileShape* new_trace_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::Simplex::EMPTY);
    for (int32_t i = 0; (java::fr_cmp(i, shape_pieces.length) < 0); ++i) {
        if (java::fr_eq(shape_pieces[i]->dimension(), 2)) {
            if ((java::fr_eq(new_trace_shape, geometry::planar::Simplex::EMPTY) || shape_pieces[i]->contains(compare_corner))) {
                (java::fr_assign(new_trace_shape, shape_pieces[i]));
            }
        }
    }
    this->change_item_shape(java::narrow<board::Item*>(p_trace), java::fr_num(trace_shape_no), java::narrow<geometry::planar::TileShape*>(new_trace_shape));
}

void ShapeSearchTree::change_item_shape(board::Item* p_item, int32_t p_shape_no, geometry::planar::TileShape* p_new_shape) {
    java::Array<datastructures::ShapeTree_Leaf*> old_entries = p_item->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    java::Array<datastructures::ShapeTree_Leaf*> new_leaf_arr = java::Array<datastructures::ShapeTree_Leaf*>(old_entries.length);
    java::Array<geometry::planar::TileShape*> new_precalculated_tree_shapes = java::Array<geometry::planar::TileShape*>(old_entries.length);
    this->remove_leaf(java::narrow<datastructures::ShapeTree_Leaf*>(old_entries[p_shape_no]));
    for (int32_t i = 0; (java::fr_cmp(i, new_precalculated_tree_shapes.length) < 0); ++i) {
        if (java::fr_eq(i, p_shape_no)) {
            (java::fr_assign(new_precalculated_tree_shapes[i], p_new_shape));
        } else {
            (java::fr_assign(new_precalculated_tree_shapes[i], p_item->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this), java::fr_num(i))));
            (java::fr_assign(new_leaf_arr[i], old_entries[i]));
        }
    }
    p_item->set_precalculated_tree_shapes(new_precalculated_tree_shapes, java::narrow<board::ShapeSearchTree*>(this));
    (java::fr_assign(new_leaf_arr[p_shape_no], this->insert(java::narrow<datastructures::ShapeTree_Storable*>(p_item), java::fr_num(p_shape_no))));
    p_item->set_search_tree_entries(new_leaf_arr, java::narrow<datastructures::ShapeTree*>(this));
}

java::Array<geometry::planar::TileShape*> ShapeSearchTree::calculate_tree_shapes(board::DrillItem* p_drill_item) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::Array<geometry::planar::TileShape*>(0);
    }
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(p_drill_item->tile_shape_count());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(p_drill_item->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_shape, nullptr)) {
            (java::fr_assign(result[i], nullptr));
        } else {
            geometry::planar::TileShape* curr_tile_shape = nullptr;
            if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
                (java::fr_assign(curr_tile_shape, curr_shape->bounding_box()));
            } else             if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
                (java::fr_assign(curr_tile_shape, curr_shape->bounding_octagon()));
            } else {
                (java::fr_assign(curr_tile_shape, curr_shape->bounding_tile()));
            }
            int32_t offset_width = java::fr_num(this->clearance_compensation_value(java::fr_num(p_drill_item->clearance_class_no()), java::fr_num(p_drill_item->shape_layer(java::fr_num(i)))));
            if (java::fr_eq(curr_tile_shape, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x53\x65\x61\x72\x63\x68\x54\x72\x65\x65\x2e\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x5f\x74\x72\x65\x65\x5f\x73\x68\x61\x70\x65\x73\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 52));
            } else {
                geometry::planar::TileShape* bounding = curr_tile_shape;
                (java::fr_assign(curr_tile_shape, java::narrow<geometry::planar::TileShape*>(curr_tile_shape->enlarge(offset_width))));
                // only the bounding shapes of a circle are always new
                if (bounding != curr_tile_shape && java::narrow<geometry::planar::Circle*>(curr_shape) != nullptr)
                    geometry::planar::free_offset_shape(bounding);
            }
            (java::fr_assign(result[i], curr_tile_shape));
        }
    }
    return result;
}

java::Array<geometry::planar::TileShape*> ShapeSearchTree::calculate_tree_shapes(board::ObstacleArea* p_obstacle_area) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::Array<geometry::planar::TileShape*>(0);
    }
    java::Array<geometry::planar::TileShape*> convex_shapes = p_obstacle_area->split_to_convex();
    if (java::fr_eq(convex_shapes, nullptr)) {
        return java::Array<geometry::planar::TileShape*>(0);
    }
    double max_tree_shape_width = java::fr_num(50000);
    if (this->board->communication->host_cad_exists()) {
        (java::fr_assign(max_tree_shape_width, java::lang::Math::min((500 * this->board->communication->get_resolution(java::narrow<board::Unit*>(board::Unit::MIL))), max_tree_shape_width)));
    }
    java::util::Collection<geometry::planar::TileShape*>* tree_shape_list = java::narrow<java::util::Collection<geometry::planar::TileShape*>*>(new java::util::LinkedList<geometry::planar::TileShape*>());
    for (int32_t i = 0; (java::fr_cmp(i, convex_shapes.length) < 0); ++i) {
        geometry::planar::TileShape* curr_convex_shape = java::narrow<geometry::planar::TileShape*>(convex_shapes[i]);
        int32_t offset_width = java::fr_num(this->clearance_compensation_value(java::fr_num(p_obstacle_area->clearance_class_no()), java::fr_num(p_obstacle_area->get_layer())));
        (java::fr_assign(curr_convex_shape, java::narrow<geometry::planar::TileShape*>(curr_convex_shape->enlarge(offset_width))));
        java::Array<geometry::planar::TileShape*> curr_tree_shapes = curr_convex_shape->divide_into_sections(java::fr_num(max_tree_shape_width));
        for (int32_t j = 0; (java::fr_cmp(j, curr_tree_shapes.length) < 0); ++j) {
            tree_shape_list->add(curr_tree_shapes[j]);
        }
    }
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(tree_shape_list->size());
    java::util::Iterator<geometry::planar::TileShape*>* it = java::narrow<java::util::Iterator<geometry::planar::TileShape*>*>(tree_shape_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::TileShape*>(it->next())));
    }
    return result;
}

java::Array<geometry::planar::TileShape*> ShapeSearchTree::calculate_tree_shapes(board::BoardOutline* p_board_outline) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::Array<geometry::planar::TileShape*>(0);
    }
    java::Array<geometry::planar::TileShape*> result;
    if (p_board_outline->keepout_outside_outline_generated()) {
        java::Array<geometry::planar::TileShape*> convex_shapes = p_board_outline->get_keepout_area()->split_to_convex();
        if (java::fr_eq(convex_shapes, nullptr)) {
            return java::Array<geometry::planar::TileShape*>(0);
        }
        java::util::Collection<geometry::planar::TileShape*>* tree_shape_list = java::narrow<java::util::Collection<geometry::planar::TileShape*>*>(new java::util::LinkedList<geometry::planar::TileShape*>());
        for (int32_t layer_no = 0; (java::fr_cmp(layer_no, this->board->layer_structure->arr.length) < 0); ++layer_no) {
            for (int32_t i = 0; (java::fr_cmp(i, convex_shapes.length) < 0); ++i) {
                geometry::planar::TileShape* curr_convex_shape = java::narrow<geometry::planar::TileShape*>(convex_shapes[i]);
                int32_t offset_width = java::fr_num(this->clearance_compensation_value(java::fr_num(p_board_outline->clearance_class_no()), java::fr_num(0)));
                (java::fr_assign(curr_convex_shape, java::narrow<geometry::planar::TileShape*>(curr_convex_shape->enlarge(offset_width))));
                tree_shape_list->add(curr_convex_shape);
            }
        }
        (java::fr_assign(result, java::Array<geometry::planar::TileShape*>(tree_shape_list->size())));
        java::util::Iterator<geometry::planar::TileShape*>* it = java::narrow<java::util::Iterator<geometry::planar::TileShape*>*>(tree_shape_list->iterator());
        for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
            (java::fr_assign(result[i], java::narrow<geometry::planar::TileShape*>(it->next())));
        }
    } else {
        (java::fr_assign(result, java::Array<geometry::planar::TileShape*>((p_board_outline->line_count() * this->board->layer_structure->arr.length))));
        int32_t half_width = java::fr_num(p_board_outline->get_half_width());
        java::Array<geometry::planar::Line*> curr_line_arr = java::Array<geometry::planar::Line*>(3);
        int32_t curr_no = java::fr_num(0);
        for (int32_t layer_no = 0; (java::fr_cmp(layer_no, this->board->layer_structure->arr.length) < 0); ++layer_no) {
            for (int32_t shape_no = 0; (java::fr_cmp(shape_no, p_board_outline->shape_count()) < 0); ++shape_no) {
                geometry::planar::PolylineShape* curr_outline_shape = java::narrow<geometry::planar::PolylineShape*>(p_board_outline->get_shape(java::fr_num(shape_no)));
                int32_t border_line_count = java::fr_num(curr_outline_shape->border_line_count());
                (java::fr_assign(curr_line_arr[0], curr_outline_shape->border_line(java::fr_num((border_line_count - 1)))));
                for (int32_t i = 0; (java::fr_cmp(i, border_line_count) < 0); ++i) {
                    (java::fr_assign(curr_line_arr[1], curr_outline_shape->border_line(java::fr_num(i))));
                    (java::fr_assign(curr_line_arr[2], curr_outline_shape->border_line(java::fr_num(java::fr_mod((i + 1), border_line_count)))));
                    geometry::planar::Polyline* tmp_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_line_arr));
                    int32_t cmp_value = java::fr_num(this->clearance_compensation_value(java::fr_num(p_board_outline->clearance_class_no()), java::fr_num(0)));
                    (java::fr_assign(result[curr_no], tmp_polyline->offset_shape(java::fr_num((half_width + cmp_value)), java::fr_num(0))));
                    ++curr_no;
                    (java::fr_assign(curr_line_arr[0], curr_line_arr[1]));
                }
            }
        }
    }
    return result;
}

geometry::planar::TileShape* ShapeSearchTree::offset_shape(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_no) {
    return java::narrow<geometry::planar::TileShape*>(p_polyline->offset_shape(java::fr_num(p_half_width), java::fr_num(p_no)));
}

java::Array<geometry::planar::TileShape*> ShapeSearchTree::offset_shapes(geometry::planar::Polyline* p_polyline, int32_t p_half_width, int32_t p_from_no, int32_t p_to_no) {
    return p_polyline->offset_shapes(java::fr_num(p_half_width), java::fr_num(p_from_no), java::fr_num(p_to_no));
}

java::Array<geometry::planar::TileShape*> ShapeSearchTree::calculate_tree_shapes(board::PolylineTrace* p_trace) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::Array<geometry::planar::TileShape*>(0);
    }
    int32_t offset_width = java::fr_num((p_trace->get_half_width() + this->clearance_compensation_value(java::fr_num(p_trace->clearance_class_no()), java::fr_num(p_trace->get_layer()))));
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(p_trace->tile_shape_count());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], this->offset_shape(java::narrow<geometry::planar::Polyline*>(p_trace->polyline()), java::fr_num(offset_width), java::fr_num(i))));
    }
    return result;
}

bool ShapeSearchTree::validate_entries(board::Item* p_item) {
    java::Array<datastructures::ShapeTree_Leaf*> curr_tree_entries = p_item->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(this));
    for (int32_t i = 0; (java::fr_cmp(i, curr_tree_entries.length) < 0); ++i) {
        datastructures::ShapeTree_Leaf* curr_leaf = java::narrow<datastructures::ShapeTree_Leaf*>(curr_tree_entries[i]);
        if ((!java::fr_eq(curr_leaf->shape_index_in_object, i))) {
            java::lang::System::out.println(QString::fromUtf8("\x74\x72\x65\x65\x20\x65\x6e\x74\x72\x79\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x66\x6f\x72\x20\x49\x74\x65\x6d", 32));
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

ShapeSearchTree_EntrySortedByClearance::ShapeSearchTree_EntrySortedByClearance(datastructures::ShapeTree_Leaf* p_leaf, int32_t p_clearance) {
    (java::fr_assign(this->leaf, p_leaf));
    (java::fr_assign(this->clearance, p_clearance));
    if ((java::fr_cmp(board::ShapeSearchTree::last_generated_id_no, java::lang::Integer::MAX_VALUE) >= 0)) {
        (java::fr_assign(board::ShapeSearchTree::last_generated_id_no, 0));
    } else {
        ++board::ShapeSearchTree::last_generated_id_no;
    }
    (java::fr_assign(this->entry_id_no, board::ShapeSearchTree::last_generated_id_no));
}

int32_t ShapeSearchTree_EntrySortedByClearance::compareTo(board::ShapeSearchTree_EntrySortedByClearance* p_other) {
    if ((!java::fr_eq(this->clearance, p_other->clearance))) {
        return java::fr_num(datastructures::Signum::as_int(java::fr_num((this->clearance - p_other->clearance))));
    }
    return java::fr_num((this->entry_id_no - p_other->entry_id_no));
}
}
