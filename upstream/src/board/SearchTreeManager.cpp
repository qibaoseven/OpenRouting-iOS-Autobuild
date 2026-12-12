#include "board/SearchTreeManager.h"
#include "board/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/FortyfiveDegreeBoundingDirections.h"
#include "geometry/planar/Polyline.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/FortyfiveDegreeBoundingDirections.h"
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
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

#include <memory>

namespace board {
SearchTreeManager::SearchTreeManager(board::BasicBoard* p_board) {
    (java::fr_assign(this->board, p_board));
    (java::fr_assign(this->compensated_search_trees, new java::util::LinkedList<board::ShapeSearchTree*>()));
    (java::fr_assign(this->default_tree, new board::ShapeSearchTree(geometry::planar::FortyfiveDegreeBoundingDirections::INSTANCE, p_board, 0)));
    compensated_search_trees->add(this->default_tree);
    (java::fr_assign(this->clearance_compensation_used, false));
}

void SearchTreeManager::insert(board::Item* p_item) {
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        curr_tree->insert(p_item);
    }
    }
    p_item->set_on_the_board(java::fr_num(true));
}

void SearchTreeManager::remove(board::Item* p_item) {
    if (!p_item->is_on_the_board()) {
        return;
    }
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        java::Array<datastructures::ShapeTree_Leaf*> curr_tree_entries = p_item->get_search_tree_entries(java::narrow<board::ShapeSearchTree*>(curr_tree));
{
            if ((!java::fr_eq(curr_tree_entries, nullptr))) {
                curr_tree->remove(curr_tree_entries);
            }
        }
    }
    }
    p_item->clear_search_tree_entries();
    p_item->set_on_the_board(java::fr_num(false));
}

board::ShapeSearchTree* SearchTreeManager::get_default_tree() {
    return java::narrow<board::ShapeSearchTree*>(this->default_tree);
}

bool SearchTreeManager::validate_entries(board::Item* p_item) {
    bool result = java::fr_num(true);
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        if (!curr_tree->validate_entries(java::narrow<board::Item*>(p_item))) {
            (java::fr_assign(result, false));
        }
    }
    }
    return java::fr_num(result);
}

bool SearchTreeManager::is_clearance_compensation_used() {
    return java::fr_num(this->clearance_compensation_used);
}

void SearchTreeManager::set_clearance_compensation_used(bool p_value) {
    if (java::fr_eq(this->clearance_compensation_used, p_value)) {
        return;
    }
    (java::fr_assign(this->clearance_compensation_used, p_value));
    this->remove_all_board_items();
    this->compensated_search_trees->clear();
    int32_t compensated_clearance_class_no;
    if (p_value) {
        (java::fr_assign(compensated_clearance_class_no, 1));
    } else {
        (java::fr_assign(compensated_clearance_class_no, 0));
    }
    (java::fr_assign(this->default_tree, new board::ShapeSearchTree(geometry::planar::FortyfiveDegreeBoundingDirections::INSTANCE, this->board, compensated_clearance_class_no)));
    this->compensated_search_trees->add(this->default_tree);
    this->insert_all_board_items();
}

void SearchTreeManager::clearance_value_changed() {
    java::util::Iterator<board::ShapeSearchTree*>* it = java::narrow<java::util::Iterator<board::ShapeSearchTree*>*>(this->compensated_search_trees->iterator());
    while (it->hasNext()) {
            board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(java::narrow<board::ShapeSearchTree*>(it->next()));
            if ((!java::fr_eq(curr_tree->compensated_clearance_class_no, default_tree->compensated_clearance_class_no))) {
                it->remove();
            }
        }
    if (this->clearance_compensation_used) {
        this->remove_all_board_items();
        this->insert_all_board_items();
    }
}

void SearchTreeManager::clearance_class_removed(int32_t p_no) {
    java::util::Iterator<board::ShapeSearchTree*>* it = java::narrow<java::util::Iterator<board::ShapeSearchTree*>*>(this->compensated_search_trees->iterator());
    if (java::fr_eq(p_no, default_tree->compensated_clearance_class_no)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x61\x72\x63\x68\x74\x72\x65\x65\x4d\x61\x6e\x61\x67\x65\x72\x2e\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x5f\x72\x65\x6d\x6f\x76\x65\x64\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x72\x65\x6d\x6f\x76\x65\x20\x64\x65\x66\x61\x75\x6c\x74\x20\x74\x72\x65\x65", 72));
        return;
    }
    while (it->hasNext()) {
            board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(java::narrow<board::ShapeSearchTree*>(it->next()));
            if (java::fr_eq(curr_tree->compensated_clearance_class_no, p_no)) {
                it->remove();
            }
        }
}

void SearchTreeManager::reset_compensated_trees() {
    java::util::Iterator<board::ShapeSearchTree*>* it = java::narrow<java::util::Iterator<board::ShapeSearchTree*>*>(this->compensated_search_trees->iterator());
    while (it->hasNext()) {
            board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(java::narrow<board::ShapeSearchTree*>(it->next()));
            if ((!java::fr_eq(curr_tree, this->default_tree))) {
                it->remove();
            }
        }
}

void SearchTreeManager::reinsert_tree_items() {
    this->remove_all_board_items();
    this->insert_all_board_items();
}

void SearchTreeManager::remove_all_board_items() {
    if (java::fr_eq(this->board, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x61\x72\x63\x68\x74\x72\x65\x65\x4d\x61\x6e\x61\x67\x65\x72\x2e\x72\x65\x6d\x6f\x76\x65\x5f\x61\x6c\x6c\x5f\x62\x6f\x61\x72\x64\x5f\x69\x74\x65\x6d\x73\x3a\x20\x62\x6f\x61\x72\x64\x20\x69\x73\x20\x6e\x75\x6c\x6c", 55));
        return;
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(this->board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        this->remove(java::narrow<board::Item*>(curr_item));
    }
}

void SearchTreeManager::insert_all_board_items() {
    if (java::fr_eq(this->board, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x61\x72\x63\x68\x74\x72\x65\x65\x4d\x61\x6e\x61\x67\x65\x72\x2e\x69\x6e\x73\x65\x72\x74\x5f\x61\x6c\x6c\x5f\x62\x6f\x61\x72\x64\x5f\x69\x74\x65\x6d\x73\x3a\x20\x62\x6f\x61\x72\x64\x20\x69\x73\x20\x6e\x75\x6c\x6c", 55));
        return;
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(this->board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(this->board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        curr_item->clear_derived_data();
        this->insert(java::narrow<board::Item*>(curr_item));
    }
}

void SearchTreeManager::merge_entries_in_front(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no) {
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        curr_tree->merge_entries_in_front(java::narrow<board::PolylineTrace*>(p_from_trace), java::narrow<board::PolylineTrace*>(p_to_trace), java::narrow<geometry::planar::Polyline*>(p_joined_polyline), java::fr_num(p_from_entry_no), java::fr_num(p_to_entry_no));
    }
    }
}

void SearchTreeManager::merge_entries_at_end(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_to_trace, geometry::planar::Polyline* p_joined_polyline, int32_t p_from_entry_no, int32_t p_to_entry_no) {
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        curr_tree->merge_entries_at_end(java::narrow<board::PolylineTrace*>(p_from_trace), java::narrow<board::PolylineTrace*>(p_to_trace), java::narrow<geometry::planar::Polyline*>(p_joined_polyline), java::fr_num(p_from_entry_no), java::fr_num(p_to_entry_no));
    }
    }
}

void SearchTreeManager::change_entries(board::PolylineTrace* p_obj, geometry::planar::Polyline* p_new_polyline, int32_t p_keep_at_start_count, int32_t p_keep_at_end_count) {
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        curr_tree->change_entries(java::narrow<board::PolylineTrace*>(p_obj), java::narrow<geometry::planar::Polyline*>(p_new_polyline), java::fr_num(p_keep_at_start_count), java::fr_num(p_keep_at_end_count));
    }
    }
}

void SearchTreeManager::reuse_entries_after_cutout(board::PolylineTrace* p_from_trace, board::PolylineTrace* p_start_piece, board::PolylineTrace* p_end_piece) {
    for (auto* fr_fe_curr_tree : java::iterate(this->compensated_search_trees)) {
        board::ShapeSearchTree* curr_tree = java::narrow<board::ShapeSearchTree*>(fr_fe_curr_tree);
{
        curr_tree->reuse_entries_after_cutout(java::narrow<board::PolylineTrace*>(p_from_trace), java::narrow<board::PolylineTrace*>(p_start_piece), java::narrow<board::PolylineTrace*>(p_end_piece));
    }
    }
}
}
