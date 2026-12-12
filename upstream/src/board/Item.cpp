#include "board/Item.h"
#include "board/fr_package.h"
#include <memory>
#include "board/Via.h"
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/IntBox.h"
#include "rules/Nets.h"
#include "boardgraphics/Drawable.h"
#include "boardgraphics/GraphicsContext.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "datastructures/ShapeTree.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "datastructures/UndoableObjects.h"
#include "datastructures/ShapeTree.h"
#include "datastructures/ShapeTree.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/TileShape.h"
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

namespace board {
double Item::PROTECT_FANOUT_LENGTH = 400;

Item::Item(java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_component_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) {
    this->search_trees_info = nullptr;
    this->component_no = 0;
    this->on_the_board = false;
    if (java::fr_eq(p_net_no_arr, nullptr)) {
        (java::fr_assign(this->net_no_arr, java::Array<int32_t>(0)));
    } else {
        (java::fr_assign(this->net_no_arr, java::Array<int32_t>(p_net_no_arr.length)));
        java::arraycopy(p_net_no_arr, 0, this->net_no_arr, 0, p_net_no_arr.length);
    }
    (java::fr_assign(this->clearance_class, p_clearance_type));
    (java::fr_assign(this->component_no, p_component_no));
    (java::fr_assign(this->fixed_state, p_fixed_state));
    (java::fr_assign(this->board, p_board));
    if ((java::fr_cmp(p_id_no, 0) <= 0)) {
        (java::fr_assign(this->id_no, this->board->communication->id_no_generator->new_no()));
    } else {
        (java::fr_assign(this->id_no, p_id_no));
    }
}

Item::Item() {
    this->search_trees_info = nullptr;
    this->component_no = 0;
    this->on_the_board = false;
}

int32_t Item::compareTo(java::lang::Object* p_other) {
    int32_t result;
    if ((java::narrow<board::Item*>(p_other) != nullptr)) {
        (java::fr_assign(result, (java::narrow<board::Item*>(p_other)->id_no - this->id_no)));
    } else {
        (java::fr_assign(result, 1));
    }
    return java::fr_num(result);
}

int32_t Item::get_id_no() {
    return java::fr_num(this->id_no);
}

bool Item::contains_net(int32_t p_net_no) {
    if ((java::fr_cmp(p_net_no, 0) <= 0)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, net_no_arr.length) < 0); ++i) {
        if (java::fr_eq(this->net_no_arr[i], p_net_no)) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool Item::is_obstacle(int32_t p_net_no) {
    return java::fr_num(!this->contains_net(java::fr_num(p_net_no)));
}

bool Item::is_trace_obstacle(int32_t p_net_no) {
    return java::fr_num(!this->contains_net(java::fr_num(p_net_no)));
}

bool Item::shares_net(board::Item* p_other) {
    return java::fr_num(this->shares_net_no(p_other->net_no_arr));
}

bool Item::shares_net_no(java::Array<int32_t> p_net_no_arr) {
    for (int32_t i = 0; (java::fr_cmp(i, net_no_arr.length) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, p_net_no_arr.length) < 0); ++j) {
            if (java::fr_eq(this->net_no_arr[i], p_net_no_arr[j])) {
                return java::fr_num(true);
            }
        }
    }
    return java::fr_num(false);
}

geometry::planar::TileShape* Item::get_tile_shape(int32_t p_index) {
    if (java::fr_eq(this->board, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x67\x65\x74\x5f\x74\x69\x6c\x65\x5f\x73\x68\x61\x70\x65\x3a\x20\x62\x6f\x61\x72\x64\x20\x69\x73\x20\x6e\x75\x6c\x6c", 34));
        return nullptr;
    }
    return java::narrow<geometry::planar::TileShape*>(this->get_tree_shape(java::narrow<datastructures::ShapeTree*>(this->board->search_tree_manager->get_default_tree()), java::fr_num(p_index)));
}

int32_t Item::tree_shape_count(datastructures::ShapeTree* p_tree) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::fr_num(0);
    }
    java::Array<geometry::planar::TileShape*> precalculated_tree_shapes = this->get_precalculated_tree_shapes(java::narrow<datastructures::ShapeTree*>(p_tree));
    return java::fr_num(precalculated_tree_shapes.length);
}

geometry::planar::TileShape* Item::get_tree_shape(datastructures::ShapeTree* p_tree, int32_t p_index) {
    if (java::fr_eq(this->board, nullptr)) {
        return nullptr;
    }
    java::Array<geometry::planar::TileShape*> precalculated_tree_shapes = this->get_precalculated_tree_shapes(java::narrow<datastructures::ShapeTree*>(p_tree));
    return java::narrow<geometry::planar::TileShape*>(precalculated_tree_shapes[p_index]);
}

java::Array<geometry::planar::TileShape*> Item::get_precalculated_tree_shapes(datastructures::ShapeTree* p_tree) {
    if (java::fr_eq(this->search_trees_info, nullptr)) {
        (java::fr_assign(this->search_trees_info, new board::ItemSearchTreesInfo()));
    }
    java::Array<geometry::planar::TileShape*> precalculated_tree_shapes = this->search_trees_info->get_precalculated_tree_shapes(java::narrow<datastructures::ShapeTree*>(p_tree));
    if (java::fr_eq(precalculated_tree_shapes, nullptr)) {
        (java::fr_assign(precalculated_tree_shapes, this->calculate_tree_shapes(java::narrow<board::ShapeSearchTree*>(java::narrow<board::ShapeSearchTree*>(p_tree)))));
        this->search_trees_info->set_precalculated_tree_shapes(precalculated_tree_shapes, java::narrow<datastructures::ShapeTree*>(p_tree));
    }
    return precalculated_tree_shapes;
}

bool Item::is_on_the_board() {
    return java::fr_num(this->on_the_board);
}

void Item::set_on_the_board(bool p_value) {
    (java::fr_assign(this->on_the_board, p_value));
}

java::lang::Object* Item::clone() {
    return java::narrow<java::lang::Object*>(this->copy(java::fr_num(this->get_id_no())));
}

void Item::move_by(geometry::planar::Vector* p_vector) {
    this->board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(this));
    this->board->search_tree_manager->remove(java::narrow<board::Item*>(this));
    this->translate_by(java::narrow<geometry::planar::Vector*>(p_vector));
    this->board->search_tree_manager->insert(java::narrow<board::Item*>(this));
    this->board->communication->observers->notify_changed(this);
}

bool Item::shares_layer(board::Item* p_other) {
    int32_t max_first_layer = java::fr_num(java::lang::Math::max(this->first_layer(), p_other->first_layer()));
    int32_t min_last_layer = java::fr_num(java::lang::Math::min(this->last_layer(), p_other->last_layer()));
    return java::fr_num((java::fr_cmp(max_first_layer, min_last_layer) <= 0));
}

int32_t Item::first_common_layer(board::Item* p_other) {
    int32_t max_first_layer = java::fr_num(java::lang::Math::max(this->first_layer(), p_other->first_layer()));
    int32_t min_last_layer = java::fr_num(java::lang::Math::min(this->last_layer(), p_other->last_layer()));
    if ((java::fr_cmp(max_first_layer, min_last_layer) > 0)) {
        return java::fr_num(-1);
    }
    return java::fr_num(max_first_layer);
}

int32_t Item::last_common_layer(board::Item* p_other) {
    int32_t max_first_layer = java::fr_num(java::lang::Math::max(this->first_layer(), p_other->first_layer()));
    int32_t min_last_layer = java::fr_num(java::lang::Math::min(this->last_layer(), p_other->last_layer()));
    if ((java::fr_cmp(max_first_layer, min_last_layer) > 0)) {
        return java::fr_num(-1);
    }
    return java::fr_num(min_last_layer);
}

QString Item::component_name() {
    if ((java::fr_cmp(this->component_no, 0) <= 0)) {
        return QString();
    }
    return this->board->components->get(this->component_no)->name;
}

int32_t Item::clearance_violation_count() {
    java::util::Collection<board::ClearanceViolation*>* violations = java::narrow<java::util::Collection<board::ClearanceViolation*>*>(this->clearance_violations());
    return java::fr_num(violations->size());
}

namespace {
bool is_regular(geometry::planar::TileShape* p_shape)
{
    return java::narrow<geometry::planar::RegularTileShape*>(p_shape) != nullptr;
}
}

java::util::Collection<board::ClearanceViolation*>* Item::clearance_violations() {
    java::util::Collection<board::ClearanceViolation*>* result = java::narrow<java::util::Collection<board::ClearanceViolation*>*>(new java::util::LinkedList<board::ClearanceViolation*>());
    if (java::fr_eq(this->board, nullptr)) {
        return java::narrow<java::util::Collection<board::ClearanceViolation*>*>(result);
    }
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        geometry::planar::TileShape* curr_tile_shape = java::narrow<geometry::planar::TileShape*>(this->get_tile_shape(java::fr_num(i)));
        java::util::Collection<datastructures::ShapeTree_TreeEntry*>* curr_overlapping_items = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(default_tree->overlapping_tree_entries_with_clearance(java::narrow<geometry::planar::ConvexShape*>(curr_tile_shape), java::fr_num(this->shape_layer(java::fr_num(i))), java::Array<int32_t>(0), java::fr_num(this->clearance_class)));
        java::util::Iterator<datastructures::ShapeTree_TreeEntry*>* it = java::narrow<java::util::Iterator<datastructures::ShapeTree_TreeEntry*>*>(curr_overlapping_items->iterator());
        while (it->hasNext()) {
                datastructures::ShapeTree_TreeEntry* curr_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(java::narrow<datastructures::ShapeTree_TreeEntry*>(it->next()));
                if ((!(java::narrow<board::Item*>(curr_entry->object) != nullptr) || java::fr_eq(curr_entry->object, this))) {
                    continue;
                }
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_entry->object));
                bool is_obstacle = java::fr_num(curr_item->is_obstacle(this));
                if (((is_obstacle && (java::narrow<board::Trace*>(this) != nullptr)) && (java::narrow<board::Trace*>(curr_item) != nullptr))) {
                    board::Trace* this_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(this));
                    geometry::planar::Point* contact_point = java::narrow<geometry::planar::Point*>(this_trace->first_corner());
                    bool contact_found = java::fr_num(false);
                    java::util::Collection<board::Item*>* curr_contacts = java::narrow<java::util::Collection<board::Item*>*>(this_trace->get_normal_contacts(java::narrow<geometry::planar::Point*>(contact_point), java::fr_num(true)));
{
                        if (curr_contacts->contains(curr_item)) {
                            (java::fr_assign(contact_found, true));
                        }
                    }
                    if (!contact_found) {
                        (java::fr_assign(contact_point, this_trace->last_corner()));
                        (java::fr_assign(curr_contacts, this_trace->get_normal_contacts(java::narrow<geometry::planar::Point*>(contact_point), java::fr_num(true))));
{
                            if (curr_contacts->contains(curr_item)) {
                                (java::fr_assign(contact_found, true));
                            }
                        }
                    }
                    if (contact_found) {
                        for (auto* fr_fe_curr_contact : java::iterate(curr_contacts)) {
                            board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
                            if ((java::narrow<board::Pin*>(curr_contact) != nullptr)) {
                                if ((curr_contact->shares_net(java::narrow<board::Item*>(this)) && curr_contact->shares_net(java::narrow<board::Item*>(curr_item)))) {
                                    (java::fr_assign(is_obstacle, false));
                                    break;
                                }
                            }
                        }
                        }
                    }
                }
                if (is_obstacle) {
                    geometry::planar::TileShape* shape_1 = java::narrow<geometry::planar::TileShape*>(curr_tile_shape);
                    geometry::planar::TileShape* shape_2 = java::narrow<geometry::planar::TileShape*>(curr_item->get_tree_shape(java::narrow<datastructures::ShapeTree*>(default_tree), java::fr_num(curr_entry->shape_index_in_object)));
                    if ((java::fr_eq(shape_1, nullptr) || java::fr_eq(shape_2, nullptr))) {
                        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x20\x6e\x75\x6c\x6c\x20\x73\x68\x61\x70\x65", 49));
                        continue;
                    }
                    geometry::planar::TileShape* tree_shape_1 = shape_1;
                    geometry::planar::TileShape* tree_shape_2 = shape_2;
                    if (!this->board->search_tree_manager->is_clearance_compensation_used()) {
                        double cl_offset = java::fr_num((0.5 * this->board->rules->clearance_matrix->value(java::fr_num(curr_item->clearance_class), java::fr_num(this->clearance_class), java::fr_num(this->shape_layer(java::fr_num(i))))));
                        (java::fr_assign(shape_1, java::narrow<geometry::planar::TileShape*>(shape_1->enlarge(cl_offset))));
                        (java::fr_assign(shape_2, java::narrow<geometry::planar::TileShape*>(shape_2->enlarge(cl_offset))));
                    }
                    geometry::planar::TileShape* intersection = java::narrow<geometry::planar::TileShape*>(shape_1->intersection(shape_2));
                    // a simplex intersection may use the lines of the enlarged shapes
                    const bool regular_intersection = is_regular(intersection);
                    if (java::fr_eq(intersection->dimension(), 2)) {
                        board::ClearanceViolation* curr_violation = java::narrow<board::ClearanceViolation*>(new board::ClearanceViolation(this, curr_item, intersection, this->shape_layer(java::fr_num(i))));
                        result->add(curr_violation);
                    } else if (regular_intersection && intersection != shape_1 && intersection != shape_2 && intersection != tree_shape_1 && intersection != tree_shape_2) {
                        geometry::planar::free_offset_shape(intersection);
                    }
                    if (regular_intersection) {
                        if (shape_1 != tree_shape_1 && shape_1 != intersection && is_regular(shape_1))
                            geometry::planar::free_offset_shape(shape_1);
                        if (shape_2 != tree_shape_2 && shape_2 != intersection && is_regular(shape_2))
                            geometry::planar::free_offset_shape(shape_2);
                    }
                }
            }
        delete it;
        for (auto* fr_fe_entry : java::iterate(curr_overlapping_items))
            delete fr_fe_entry;
        delete curr_overlapping_items;
    }
    return java::narrow<java::util::Collection<board::ClearanceViolation*>*>(result);
}

java::util::TreeSet<board::Item*>* Item::get_all_contacts() {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    if (!(java::narrow<board::Connectable*>(this) != nullptr)) {
        return java::narrow<java::util::TreeSet<board::Item*>*>(result);
    }
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        java::util::Collection<board::SearchTreeObject*>* overlapping_items = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(this->get_tile_shape(java::fr_num(i))), java::fr_num(this->shape_layer(java::fr_num(i)))));
        java::util::Iterator<board::SearchTreeObject*>* it = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(overlapping_items->iterator());
        while (it->hasNext()) {
                board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
                if (!(java::narrow<board::Item*>(curr_ob) != nullptr)) {
                    continue;
                }
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
                if ((((!java::fr_eq(curr_item, this)) && (java::narrow<board::Connectable*>(curr_item) != nullptr)) && curr_item->shares_net(java::narrow<board::Item*>(this)))) {
                    result->add(curr_item);
                }
            }
        delete it;
        delete overlapping_items;
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

java::util::TreeSet<board::Item*>* Item::get_all_contacts(int32_t p_layer) {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    if (!(java::narrow<board::Connectable*>(this) != nullptr)) {
        return java::narrow<java::util::TreeSet<board::Item*>*>(result);
    }
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        if ((!java::fr_eq(this->shape_layer(java::fr_num(i)), p_layer))) {
            continue;
        }
        java::util::Collection<board::SearchTreeObject*>* overlapping_items = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(this->get_tile_shape(java::fr_num(i))), java::fr_num(p_layer)));
        java::util::Iterator<board::SearchTreeObject*>* it = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(overlapping_items->iterator());
        while (it->hasNext()) {
                board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
                if (!(java::narrow<board::Item*>(curr_ob) != nullptr)) {
                    continue;
                }
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
                if ((((!java::fr_eq(curr_item, this)) && (java::narrow<board::Connectable*>(curr_item) != nullptr)) && curr_item->shares_net(java::narrow<board::Item*>(this)))) {
                    result->add(curr_item);
                }
            }
        delete it;
        delete overlapping_items;
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool Item::is_connected() {
    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(this->get_all_contacts());
    return java::fr_num((java::fr_cmp(contacts->size(), 0) > 0));
}

bool Item::is_connected_on_layer(int32_t p_layer) {
    java::util::Collection<board::Item*>* contacts_on_layer = java::narrow<java::util::Collection<board::Item*>*>(this->get_all_contacts(java::fr_num(p_layer)));
    return java::fr_num((java::fr_cmp(contacts_on_layer->size(), 0) > 0));
}

java::util::TreeSet<board::Item*>* Item::get_normal_contacts() {
    return java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
}

geometry::planar::Point* Item::normal_contact_point(board::Item* p_other) {
    return nullptr;
}

geometry::planar::Point* Item::normal_contact_point(board::Trace* p_other) {
    return nullptr;
}

geometry::planar::Point* Item::normal_contact_point(board::DrillItem* p_other) {
    return nullptr;
}

java::util::TreeSet<board::Item*>* Item::get_connected_set(int32_t p_net_no) {
    return java::narrow<java::util::TreeSet<board::Item*>*>(this->get_connected_set(java::fr_num(p_net_no), java::fr_num(false)));
}

java::util::TreeSet<board::Item*>* Item::get_connected_set(int32_t p_net_no, bool p_stop_at_plane) {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    if (((java::fr_cmp(p_net_no, 0) > 0) && !this->contains_net(java::fr_num(p_net_no)))) {
        return java::narrow<java::util::TreeSet<board::Item*>*>(result);
    }
    result->add(this);
    this->get_connected_set_recu(result, java::fr_num(p_net_no), java::fr_num(p_stop_at_plane));
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

void Item::get_connected_set_recu(java::util::TreeSet<board::Item*>* p_result, int32_t p_net_no, bool p_stop_at_plane) {
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    if (java::fr_eq(contact_list, nullptr)) {
        return;
    }
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (((p_stop_at_plane && (java::narrow<board::ConductionArea*>(curr_contact) != nullptr)) && (java::fr_cmp(curr_contact->get_component_no(), 0) <= 0))) {
            continue;
        }
        if (((java::fr_cmp(p_net_no, 0) > 0) && !curr_contact->contains_net(java::fr_num(p_net_no)))) {
            continue;
        }
        if (p_result->add(curr_contact)) {
            curr_contact->get_connected_set_recu(p_result, java::fr_num(p_net_no), java::fr_num(p_stop_at_plane));
        }
    }
    }
}

bool Item::is_overlap() {
    return java::fr_num(false);
}

bool Item::is_cycle_recu(java::util::TreeSet<board::Item*>* p_visited_items, board::Item* p_search_item, board::Item* p_come_from_item, bool p_ignore_areas) {
    if ((p_ignore_areas && (java::narrow<board::ConductionArea*>(this) != nullptr))) {
        return java::fr_num(false);
    }
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    if (java::fr_eq(contact_list, nullptr)) {
        return java::fr_num(false);
    }
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contact_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_contact = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (java::fr_eq(curr_contact, p_come_from_item)) {
                continue;
            }
            if (java::fr_eq(curr_contact, p_search_item)) {
                return java::fr_num(true);
            }
            if (p_visited_items->add(curr_contact)) {
                if (curr_contact->is_cycle_recu(p_visited_items, java::narrow<board::Item*>(p_search_item), java::narrow<board::Item*>(this), java::fr_num(p_ignore_areas))) {
                    return java::fr_num(true);
                }
            }
        }
    return java::fr_num(false);
}

java::util::TreeSet<board::Item*>* Item::get_unconnected_set(int32_t p_net_no) {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    if (((java::fr_cmp(p_net_no, 0) > 0) && !this->contains_net(java::fr_num(p_net_no)))) {
        return java::narrow<java::util::TreeSet<board::Item*>*>(result);
    }
    if ((java::fr_cmp(p_net_no, 0) > 0)) {
        result->addAll(board->get_connectable_items(java::fr_num(p_net_no)));
    } else {
        for (auto fr_fe_curr_net_no : java::iterate(this->net_no_arr)) {
            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
            result->addAll(board->get_connectable_items(java::fr_num(curr_net_no)));
        }
        }
    }
    result->removeAll(this->get_connected_set(java::fr_num(p_net_no)));
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

java::util::TreeSet<board::Item*>* Item::get_connection_items() {
    return java::narrow<java::util::TreeSet<board::Item*>*>(this->get_connection_items(java::narrow<board::Item_StopConnectionOption*>(board::Item_StopConnectionOption::NONE)));
}

java::util::TreeSet<board::Item*>* Item::get_connection_items(board::Item_StopConnectionOption* p_stop_option) {
    std::unique_ptr<java::util::TreeSet<board::Item*>> contacts(this->get_normal_contacts());
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    if (this->is_route()) {
        result->add(this);
    }
    std::unique_ptr<java::util::Iterator<board::Item*>> it(contacts->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            geometry::planar::Point* prev_contact_point = java::narrow<geometry::planar::Point*>(this->normal_contact_point(curr_item));
            if (java::fr_eq(prev_contact_point, nullptr)) {
                continue;
            }
            int32_t prev_contact_layer = java::fr_num(this->first_common_layer(java::narrow<board::Item*>(curr_item)));
            if ((java::narrow<board::Trace*>(this) != nullptr)) {
                board::Trace* start_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(this));
                std::unique_ptr<java::util::Collection<board::Item*>> check_contacts(start_trace->get_normal_contacts(java::narrow<geometry::planar::Point*>(prev_contact_point), java::fr_num(false)));
                if ((!java::fr_eq(check_contacts->size(), 1))) {
                    continue;
                }
            }
            for (; ; ) {
                if (!curr_item->is_route()) {
                    break;
                }
                if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
                    if (java::fr_eq(p_stop_option, board::Item_StopConnectionOption::VIA)) {
                        break;
                    }
                    if (java::fr_eq(p_stop_option, board::Item_StopConnectionOption::FANOUT_VIA)) {
                        if (curr_item->is_fanout_via(result)) {
                            break;
                        }
                    }
                }
                result->add(curr_item);
                std::unique_ptr<java::util::Collection<board::Item*>> curr_ob_contacts(curr_item->get_normal_contacts());
                geometry::planar::Point* next_contact_point = nullptr;
                int32_t next_contact_layer = java::fr_num(-1);
                board::Item* next_contact = nullptr;
                bool fork_found = java::fr_num(false);
                std::unique_ptr<java::util::Iterator<board::Item*>> curr_it(curr_ob_contacts->iterator());
                while (curr_it->hasNext()) {
                        board::Item* tmp_contact = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_it->next()));
                        int32_t tmp_contact_layer = java::fr_num(curr_item->first_common_layer(java::narrow<board::Item*>(tmp_contact)));
                        if ((java::fr_cmp(tmp_contact_layer, 0) >= 0)) {
                            geometry::planar::Point* tmp_contact_point = java::narrow<geometry::planar::Point*>(curr_item->normal_contact_point(tmp_contact));
                            if (java::fr_eq(tmp_contact_point, nullptr)) {
                                (java::fr_assign(fork_found, true));
                                break;
                            }
                            if (((!java::fr_eq(prev_contact_layer, tmp_contact_layer)) || !prev_contact_point->equals(tmp_contact_point))) {
                                if ((!java::fr_eq(next_contact, nullptr))) {
                                    (java::fr_assign(fork_found, true));
                                    break;
                                }
                                (java::fr_assign(next_contact, tmp_contact));
                                (java::fr_assign(next_contact_point, tmp_contact_point));
                                (java::fr_assign(next_contact_layer, tmp_contact_layer));
                            }
                        }
                    }
                if ((java::fr_eq(next_contact, nullptr) || fork_found)) {
                    break;
                }
                (java::fr_assign(curr_item, next_contact));
                (java::fr_assign(prev_contact_point, next_contact_point));
                (java::fr_assign(prev_contact_layer, next_contact_layer));
            }
        }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool Item::is_tail() {
    return java::fr_num(false);
}

java::Array<geometry::planar::Point*> Item::get_ratsnest_corners() {
    return java::Array<geometry::planar::Point*>(0);
}

void Item::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::awt::Color p_color, double p_intensity) {
    java::Array<java::awt::Color> color_arr = java::Array<java::awt::Color>(board->get_layer_count());
    for (int32_t i = 0; (java::fr_cmp(i, color_arr.length) < 0); ++i) {
        (java::fr_assign(color_arr[i], p_color));
    }
    this->draw(java::narrow<java::awt::Graphics*>(p_g), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context), color_arr, java::fr_num(p_intensity));
}

void Item::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context) {
    java::Array<java::awt::Color> layer_colors = this->get_draw_colors(java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
    this->draw(java::narrow<java::awt::Graphics*>(p_g), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context), layer_colors, java::fr_num(this->get_draw_intensity(java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context))));
}

bool Item::validate() {
    bool result = java::fr_num(true);
    if (!this->board->search_tree_manager->validate_entries(java::narrow<board::Item*>(this))) {
        (java::fr_assign(result, false));
    }
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(this->get_tile_shape(java::fr_num(i)));
        if (curr_shape->is_empty()) {
            java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 29));
            (java::fr_assign(result, false));
        }
    }
    return java::fr_num(result);
}

bool Item::is_user_fixed() {
    return java::fr_num((java::fr_cmp(fixed_state->ordinal(), board::FixedState::USER_FIXED->ordinal()) >= 0));
}

bool Item::is_delete_fixed() {
    if (((java::fr_cmp(this->component_no, 0) > 0) || this->is_user_fixed())) {
        return java::fr_num(true);
    }
    if ((java::narrow<board::ConductionArea*>(this) != nullptr)) {
        if (!this->board->layer_structure->arr[java::narrow<board::ConductionArea*>(this)->get_layer()]->is_signal) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool Item::is_shove_fixed() {
    return java::fr_num((java::fr_cmp(this->fixed_state->ordinal(), board::FixedState::SHOVE_FIXED->ordinal()) >= 0));
}

board::FixedState* Item::get_fixed_state() {
    return java::narrow<board::FixedState*>(this->fixed_state);
}

bool Item::is_drillable(int32_t p_net_no) {
    return java::fr_num(false);
}

void Item::set_fixed_state(board::FixedState* p_fixed_state) {
    (java::fr_assign(this->fixed_state, p_fixed_state));
}

void Item::unfix() {
    if ((!java::fr_eq(this->fixed_state, board::FixedState::SYSTEM_FIXED))) {
        (java::fr_assign(this->fixed_state, board::FixedState::UNFIXED));
    }
}

bool Item::is_route() {
    return java::fr_num(false);
}

bool Item::is_connectable() {
    return java::fr_num(((java::narrow<board::Connectable*>(this) != nullptr) && (java::fr_cmp(this->net_count(), 0) > 0)));
}

int32_t Item::net_count() {
    return java::fr_num(net_no_arr.length);
}

int32_t Item::get_net_no(int32_t p_no) {
    return java::fr_num(this->net_no_arr[p_no]);
}

int32_t Item::get_component_no() {
    return java::fr_num(this->component_no);
}

bool Item::remove_from_net(int32_t p_net_no) {
    int32_t found_index = java::fr_num(-1);
    for (int32_t i = 0; (java::fr_cmp(i, this->net_no_arr.length) < 0); ++i) {
        if (java::fr_eq(this->net_no_arr[i], p_net_no)) {
            (java::fr_assign(found_index, i));
        }
    }
    if ((java::fr_cmp(found_index, 0) < 0)) {
        return java::fr_num(false);
    }
    java::Array<int32_t> new_net_no_arr = java::Array<int32_t>((this->net_no_arr.length - 1));
    for (int32_t i = 0; (java::fr_cmp(i, found_index) < 0); ++i) {
        (java::fr_assign(new_net_no_arr[i], this->net_no_arr[i]));
    }
    for (int32_t i = found_index; (java::fr_cmp(i, new_net_no_arr.length) < 0); ++i) {
        (java::fr_assign(new_net_no_arr[i], this->net_no_arr[(i + 1)]));
    }
    (java::fr_assign(this->net_no_arr, new_net_no_arr));
    return java::fr_num(true);
}

int32_t Item::clearance_class_no() {
    return java::fr_num(this->clearance_class);
}

void Item::set_clearance_class_no(int32_t p_index) {
    if (((java::fr_cmp(p_index, 0) < 0) || (java::fr_cmp(p_index, this->board->rules->clearance_matrix->get_class_count()) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x73\x65\x74\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x5f\x6e\x6f\x3a\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 49));
        return;
    }
    (java::fr_assign(this->clearance_class, p_index));
}

void Item::change_clearance_class(int32_t p_index) {
    if (((java::fr_cmp(p_index, 0) < 0) || (java::fr_cmp(p_index, this->board->rules->clearance_matrix->get_class_count()) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x73\x65\x74\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x5f\x6e\x6f\x3a\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 49));
        return;
    }
    (java::fr_assign(this->clearance_class, p_index));
    this->clear_derived_data();
    if (((!java::fr_eq(this->board, nullptr)) && this->board->search_tree_manager->is_clearance_compensation_used())) {
        this->board->search_tree_manager->remove(java::narrow<board::Item*>(this));
        this->board->search_tree_manager->insert(java::narrow<board::Item*>(this));
    }
}

void Item::assign_component_no(int32_t p_no) {
    (java::fr_assign(this->component_no, p_no));
}

void Item::assign_net_no(int32_t p_net_no) {
    if (!rules::Nets::is_normal_net_no(java::fr_num(p_net_no))) {
        return;
    }
    if ((java::fr_cmp(p_net_no, this->board->rules->nets->max_net_no()) > 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x61\x73\x73\x69\x67\x6e\x5f\x6e\x65\x74\x5f\x6e\x6f\x3a\x20\x70\x5f\x6e\x65\x74\x5f\x6e\x6f\x20\x74\x6f\x20\x62\x69\x67", 35));
        return;
    }
    this->board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(this));
    if ((java::fr_cmp(p_net_no, 0) <= 0)) {
        (java::fr_assign(this->net_no_arr, java::Array<int32_t>(0)));
    } else {
        if (java::fr_eq(net_no_arr.length, 0)) {
            (java::fr_assign(this->net_no_arr, java::Array<int32_t>(1)));
        } else         if ((java::fr_cmp(net_no_arr.length, 1) > 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x61\x73\x73\x69\x67\x6e\x5f\x6e\x65\x74\x5f\x6e\x6f\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x65\x74\x5f\x63\x6f\x75\x6e\x74\x20\x3e\x20\x31", 44));
        }
        (java::fr_assign(this->net_no_arr[0], p_net_no));
    }
}

bool Item::is_selected_by_fixed_filter(board::ItemSelectionFilter* p_filter) {
    bool result;
    if (this->is_user_fixed()) {
        (java::fr_assign(result, p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::FIXED))));
    } else {
        (java::fr_assign(result, p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::UNFIXED))));
    }
    return java::fr_num(result);
}

void Item::set_search_tree_entries(java::Array<datastructures::ShapeTree_Leaf*> p_tree_entries, datastructures::ShapeTree* p_tree) {
    if (java::fr_eq(this->board, nullptr)) {
        return;
    }
    if (java::fr_eq(this->search_trees_info, nullptr)) {
        (java::fr_assign(this->search_trees_info, new board::ItemSearchTreesInfo()));
    }
    this->search_trees_info->set_tree_entries(p_tree_entries, java::narrow<datastructures::ShapeTree*>(p_tree));
}

java::Array<datastructures::ShapeTree_Leaf*> Item::get_search_tree_entries(board::ShapeSearchTree* p_tree) {
    if (java::fr_eq(this->search_trees_info, nullptr)) {
        return {};
    }
    return this->search_trees_info->get_tree_entries(java::narrow<datastructures::ShapeTree*>(p_tree));
}

void Item::set_precalculated_tree_shapes(java::Array<geometry::planar::TileShape*> p_shapes, board::ShapeSearchTree* p_tree) {
    if (java::fr_eq(this->board, nullptr)) {
        return;
    }
    if (java::fr_eq(this->search_trees_info, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x74\x65\x6d\x2e\x73\x65\x74\x5f\x70\x72\x65\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x64\x5f\x74\x72\x65\x65\x5f\x73\x68\x61\x70\x65\x73\x20\x73\x65\x61\x72\x63\x68\x5f\x74\x72\x65\x65\x73\x5f\x69\x6e\x66\x6f\x20\x6e\x6f\x74\x20\x61\x6c\x6c\x6f\x63\x61\x74\x65\x64", 66));
        return;
    }
    this->search_trees_info->set_precalculated_tree_shapes(p_shapes, java::narrow<datastructures::ShapeTree*>(p_tree));
}

void Item::clear_search_tree_entries() {
    // merged traces share tree shapes, so they are only freed where all live items are known
    if (this->search_trees_info != nullptr && this->board != nullptr && this->board->item_list != nullptr
        && this->board->item_list->track_dropped && (dynamic_cast<board::PolylineTrace*>(this) != nullptr || dynamic_cast<board::Via*>(this) != nullptr))
        this->board->retired_tree_infos.push_back(this->search_trees_info);
    (java::fr_assign(this->search_trees_info, nullptr));
}

void Item::clear_derived_data() {
    if ((!java::fr_eq(this->search_trees_info, nullptr))) {
        this->search_trees_info->clear_precalculated_tree_shapes();
    }
}

void Item::print_net_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    for (int32_t i = 0; (java::fr_cmp(i, this->net_count()) < 0); ++i) {
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x6e\x65\x74", 3))) + QString::fromUtf8("\x20", 1)));
        rules::Net* curr_net = java::narrow<rules::Net*>(this->board->rules->nets->get(this->get_net_no(java::fr_num(i))));
        p_window->append(curr_net->name, resources.getString(QString::fromUtf8("\x6e\x65\x74\x5f\x69\x6e\x66\x6f", 8)), java::narrow<board::ObjectInfoPanel_Printable*>(curr_net));
    }
}

void Item::print_clearance_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    if ((java::fr_cmp(this->clearance_class, 0) > 0)) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 15))) + QString::fromUtf8("\x20", 1)));
        QString name = this->board->rules->clearance_matrix->get_name(java::fr_num(this->clearance_class));
        p_window->append(name, resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x69\x6e\x66\x6f", 14)), java::narrow<board::ObjectInfoPanel_Printable*>(this->board->rules->clearance_matrix->get_row(java::fr_num(this->clearance_class))));
    }
}

void Item::print_fixed_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    if ((!java::fr_eq(this->fixed_state, board::FixedState::UNFIXED))) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x46\x69\x78\x65\x64\x53\x74\x61\x74\x65", 26), p_locale);
        p_window->append(QString::fromUtf8("\x2c\x20", 2));
        p_window->append(resources.getString(this->fixed_state->toString()));
    }
}

void Item::print_contact_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    if (!contacts->isEmpty()) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
        p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x63\x6f\x6e\x74\x61\x63\x74\x73", 8))) + QString::fromUtf8("\x20", 1)));
        java::lang::Integer* contact_count = java::lang::Integer::valueOf(java::fr_num(contacts->size()));
        p_window->append_items(contact_count->toString(), resources.getString(QString::fromUtf8("\x63\x6f\x6e\x74\x61\x63\x74\x5f\x69\x6e\x66\x6f", 12)), contacts);
    }
}

void Item::print_clearance_violation_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::Collection<board::ClearanceViolation*>* clearance_violations = java::narrow<java::util::Collection<board::ClearanceViolation*>*>(this->clearance_violations());
    if (!clearance_violations->isEmpty()) {
        java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
        p_window->append(QString::fromUtf8("\x2c\x20", 2));
        java::lang::Integer* violation_count = java::lang::Integer::valueOf(java::fr_num(clearance_violations->size()));
        java::util::Collection<board::ObjectInfoPanel_Printable*>* violations = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
        violations->addAll(clearance_violations);
        p_window->append_objects(violation_count->toString(), resources.getString(QString::fromUtf8("\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x5f\x69\x6e\x66\x6f", 14)), violations);
        if (java::fr_eq(violation_count, 1)) {
            p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e", 19))));
        } else {
            p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 20))));
        }
    }
}

void Item::print_connectable_item_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    this->print_clearance_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_fixed_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_net_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_contact_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_violation_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
}

void Item::print_item_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    this->print_clearance_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_fixed_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_violation_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
}

bool Item::nets_normal() {
    for (int32_t i = 0; (java::fr_cmp(i, this->net_no_arr.length) < 0); ++i) {
        if (!rules::Nets::is_normal_net_no(java::fr_num(this->net_no_arr[i]))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool Item::nets_equal(board::Item* p_other) {
    return java::fr_num(this->nets_equal(p_other->net_no_arr));
}

bool Item::nets_equal(java::Array<int32_t> p_net_no_arr) {
    if ((!java::fr_eq(this->net_no_arr.length, p_net_no_arr.length))) {
        return java::fr_num(false);
    }
    for (auto fr_fe_curr_net_no : java::iterate(p_net_no_arr)) {
        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
        if (!this->contains_net(java::fr_num(curr_net_no))) {
            return java::fr_num(false);
        }
    }
    }
    return java::fr_num(true);
}

bool Item::is_fanout_via(java::util::TreeSet<board::Item*>* p_ignore_items) {
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if ((((java::narrow<board::Pin*>(curr_contact) != nullptr) && java::fr_eq(curr_contact->first_layer(), curr_contact->last_layer())) && (java::fr_cmp(curr_contact->get_normal_contacts()->size(), 1) <= 0))) {
            return java::fr_num(true);
        }
        if ((java::narrow<board::Trace*>(curr_contact) != nullptr)) {
            if (((!java::fr_eq(p_ignore_items, nullptr)) && p_ignore_items->contains(curr_contact))) {
                continue;
            }
            board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_contact));
            if ((java::fr_cmp(curr_trace->get_length(), (this->PROTECT_FANOUT_LENGTH * curr_trace->get_half_width())) >= 0)) {
                continue;
            }
            java::util::Collection<board::Item*>* trace_contact_list = java::narrow<java::util::Collection<board::Item*>*>(curr_trace->get_normal_contacts());
            for (auto* fr_fe_tmp_contact : java::iterate(trace_contact_list)) {
                board::Item* tmp_contact = java::narrow<board::Item*>(fr_fe_tmp_contact);
{
                if ((((java::narrow<board::Pin*>(tmp_contact) != nullptr) && java::fr_eq(curr_contact->first_layer(), curr_contact->last_layer())) && (java::fr_cmp(tmp_contact->get_normal_contacts()->size(), 1) <= 0))) {
                    return java::fr_num(true);
                }
                if (((java::narrow<board::PolylineTrace*>(tmp_contact) != nullptr) && java::fr_eq(tmp_contact->get_fixed_state(), board::FixedState::SHOVE_FIXED))) {
                    board::PolylineTrace* contact_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(tmp_contact));
                    if (java::fr_eq(contact_trace->corner_count(), 2)) {
                        return java::fr_num(true);
                    }
                }
            }
            }
        }
    }
    }
    return java::fr_num(false);
}

Item_StopConnectionOption::Item_StopConnectionOption(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

board::Item_StopConnectionOption* Item_StopConnectionOption::NONE = new Item_StopConnectionOption(QString::fromUtf8("NONE"), 0);

board::Item_StopConnectionOption* Item_StopConnectionOption::FANOUT_VIA = new Item_StopConnectionOption(QString::fromUtf8("FANOUT_VIA"), 1);

board::Item_StopConnectionOption* Item_StopConnectionOption::VIA = new Item_StopConnectionOption(QString::fromUtf8("VIA"), 2);

java::Array<board::Item_StopConnectionOption*> Item_StopConnectionOption::values() {
    java::Array<board::Item_StopConnectionOption*> a(3);
    a[0] = NONE;
    a[1] = FANOUT_VIA;
    a[2] = VIA;
    return a;
}
}
