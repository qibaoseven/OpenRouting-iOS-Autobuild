#include "board/PolylineTrace.h"
#include "board/fr_package.h"
#include <memory>
#include "datastructures/Signum.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Vector.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "rules/Net.h"
#include "datastructures/Signum.h"
#include "datastructures/Stoppable.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/IntOctagon.h"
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
#include "geometry/planar/TmpObjects.h"

namespace board {
namespace {
void retire_polyline(board::BasicBoard* p_board, geometry::planar::Polyline* p_lines)
{
    if (p_lines != nullptr && p_board != nullptr && p_board->item_list != nullptr && p_board->item_list->track_dropped)
        p_board->retired_polylines.push_back(p_lines);
}
}

PolylineTrace::PolylineTrace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::Trace(p_layer, p_half_width, p_net_no_arr, p_clearance_type, p_id_no, p_group_no, p_fixed_state, p_board) {
    if ((java::fr_cmp(p_polyline->arr.length, 3) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x54\x72\x61\x63\x65\x3a\x20\x70\x5f\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x3e\x3d\x20\x33\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
    }
    (java::fr_assign(this->lines, p_polyline));
}

board::Item* PolylineTrace::copy(int32_t p_id_no) {
    java::Array<int32_t> curr_net_no_arr = java::Array<int32_t>(this->net_count());
    for (int32_t i = 0; (java::fr_cmp(i, curr_net_no_arr.length) < 0); ++i) {
        (java::fr_assign(curr_net_no_arr[i], this->get_net_no(java::fr_num(i))));
    }
    return java::narrow<board::Item*>(new board::PolylineTrace(this->lines, this->get_layer(), this->get_half_width(), curr_net_no_arr, this->clearance_class_no(), p_id_no, this->get_component_no(), this->get_fixed_state(), board));
}

bool PolylineTrace::is_on_layer(int32_t p_layer) {
    return java::fr_num(java::fr_eq(this->get_layer(), p_layer));
}

geometry::planar::Point* PolylineTrace::first_corner() {
    return java::narrow<geometry::planar::Point*>(lines->corner(java::fr_num(0)));
}

geometry::planar::Point* PolylineTrace::last_corner() {
    return java::narrow<geometry::planar::Point*>(lines->corner(java::fr_num((this->lines->arr.length - 2))));
}

int32_t PolylineTrace::corner_count() {
    return java::fr_num((this->lines->arr.length - 1));
}

double PolylineTrace::get_length() {
    return java::fr_num(lines->length_approx());
}

geometry::planar::IntBox* PolylineTrace::bounding_box() {
    geometry::planar::IntBox* result = java::narrow<geometry::planar::IntBox*>(this->lines->bounding_box());
    return java::narrow<geometry::planar::IntBox*>(result->offset(java::fr_num(this->get_half_width())));
}

void PolylineTrace::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) {
    if (java::fr_eq(p_graphics_context, nullptr)) {
        return;
    }
    int32_t layer = java::fr_num(this->get_layer());
    java::awt::Color color = p_color_arr[layer];
    double display_width = java::fr_num(this->get_half_width());
    double intensity = java::fr_num((p_intensity * p_graphics_context->get_layer_visibility(java::fr_num(layer))));
    p_graphics_context->draw(lines->corner_approx_arr(), java::fr_num(display_width), java::fr_deref(color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(intensity));
}

geometry::planar::Polyline* PolylineTrace::polyline() {
    return java::narrow<geometry::planar::Polyline*>(this->lines);
}

java::Array<geometry::planar::TileShape*> PolylineTrace::calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) {
    return p_search_tree->calculate_tree_shapes(this);
}

int32_t PolylineTrace::tile_shape_count() {
    return java::fr_num(java::lang::Math::max((this->lines->arr.length - 2), 0));
}

void PolylineTrace::translate_by(geometry::planar::Vector* p_vector) {
    (java::fr_assign(this->lines, lines->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    this->clear_derived_data();
}

void PolylineTrace::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    (java::fr_assign(this->lines, lines->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    this->clear_derived_data();
}

void PolylineTrace::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    (java::fr_assign(this->lines, this->lines->rotate_approx(java::fr_num(java::lang::Math::toRadians(p_angle_in_degree)), java::narrow<geometry::planar::FloatPoint*>(p_pole))));
}

void PolylineTrace::change_placement_side(geometry::planar::IntPoint* p_pole) {
    (java::fr_assign(this->lines, lines->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    if ((!java::fr_eq(this->board, nullptr))) {
        this->set_layer(java::fr_num(((this->board->get_layer_count() - this->get_layer()) - 1)));
    }
    this->clear_derived_data();
}

bool PolylineTrace::combine() {
    if (!this->is_on_the_board()) {
        return java::fr_num(false);
    }
    bool something_changed;
    if (this->combine_at_start(java::fr_num(true))) {
        (java::fr_assign(something_changed, true));
        this->combine();
    } else     if (this->combine_at_end(java::fr_num(true))) {
        (java::fr_assign(something_changed, true));
        this->combine();
    } else {
        (java::fr_assign(something_changed, false));
    }
    if (something_changed) {
        this->board->communication->observers->notify_changed(this);
        this->board->additional_update_after_change(java::narrow<board::Item*>(this));
    }
    return java::fr_num(something_changed);
}

bool PolylineTrace::combine_at_start(bool p_ignore_areas) {
    geometry::planar::Point* start_corner = java::narrow<geometry::planar::Point*>(this->first_corner());
    std::unique_ptr<java::util::Collection<board::Item*>> contacts(this->get_normal_contacts(java::narrow<geometry::planar::Point*>(start_corner), java::fr_num(false)));
    if (p_ignore_areas) {
        std::unique_ptr<java::util::Iterator<board::Item*>> it(contacts->iterator());
        while (it->hasNext()) {
                if ((java::narrow<board::ConductionArea*>(java::narrow<board::Item*>(it->next())) != nullptr)) {
                    it->remove();
                }
            }
    }
    if ((!java::fr_eq(contacts->size(), 1))) {
        return java::fr_num(false);
    }
    board::PolylineTrace* other_trace = nullptr;
    bool trace_found = java::fr_num(false);
    bool reverse_order = java::fr_num(false);
    std::unique_ptr<java::util::Iterator<board::Item*>> it(contacts->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                (java::fr_assign(other_trace, java::narrow<board::PolylineTrace*>(curr_ob)));
                if ((((java::fr_eq(other_trace->get_layer(), this->get_layer()) && other_trace->nets_equal(this)) && java::fr_eq(other_trace->get_half_width(), this->get_half_width())) && java::fr_eq(other_trace->get_fixed_state(), this->get_fixed_state()))) {
                    if (start_corner->equals(other_trace->last_corner())) {
                        (java::fr_assign(trace_found, true));
                        break;
                    } else                     if (start_corner->equals(other_trace->first_corner())) {
                        (java::fr_assign(reverse_order, true));
                        (java::fr_assign(trace_found, true));
                        break;
                    }
                }
            }
        }
    if (!trace_found) {
        return java::fr_num(false);
    }
    this->board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(this));
    java::Array<geometry::planar::Line*> this_lines = lines->arr;
    java::Array<geometry::planar::Line*> other_lines;
    if (reverse_order) {
        (java::fr_assign(other_lines, java::Array<geometry::planar::Line*>(other_trace->lines->arr.length)));
        for (int32_t i = 0; (java::fr_cmp(i, other_lines.length) < 0); ++i) {
            (java::fr_assign(other_lines[i], other_trace->lines->arr[((other_lines.length - 1) - i)]->opposite()));
        }
    } else {
        (java::fr_assign(other_lines, other_trace->lines->arr));
    }
    bool skip_line = java::fr_num(other_lines[(other_lines.length - 2)]->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(this_lines[1])));
    int32_t new_line_count = java::fr_num(((this_lines.length + other_lines.length) - 2));
    if (skip_line) {
        --new_line_count;
    }
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(new_line_count);
    java::arraycopy(other_lines, 0, new_lines, 0, (other_lines.length - 1));
    int32_t join_pos = java::fr_num((other_lines.length - 1));
    if (skip_line) {
        --join_pos;
    }
    java::arraycopy(this_lines, 1, new_lines, join_pos, (this_lines.length - 1));
    geometry::planar::Polyline* joined_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
    if ((!java::fr_eq(joined_polyline->arr.length, new_line_count))) {
        this->board->search_tree_manager->remove(java::narrow<board::Item*>(this));
        retire_polyline(this->board, this->lines);
        (java::fr_assign(this->lines, joined_polyline));
        this->clear_derived_data();
        this->board->search_tree_manager->insert(java::narrow<board::Item*>(this));
    } else {
        int32_t to_no = java::fr_num(other_lines.length);
        if (skip_line) {
            --to_no;
        }
        this->board->search_tree_manager->merge_entries_in_front(java::narrow<board::PolylineTrace*>(other_trace), java::narrow<board::PolylineTrace*>(this), java::narrow<geometry::planar::Polyline*>(joined_polyline), java::fr_num((other_lines.length - 3)), java::fr_num(to_no));
        other_trace->clear_search_tree_entries();
        retire_polyline(this->board, this->lines);
        (java::fr_assign(this->lines, joined_polyline));
    }
    if ((java::fr_cmp(this->lines->arr.length, 3) < 0)) {
        this->board->remove_item(java::narrow<board::Item*>(this));
    }
    this->board->remove_item(java::narrow<board::Item*>(other_trace));
    if ((java::narrow<board::RoutingBoard*>(board) != nullptr)) {
        geometry::planar::FloatPoint* start_f = start_corner->to_float();
        java::narrow<board::RoutingBoard*>(board)->join_changed_area(start_f, java::fr_num(this->get_layer()));
        delete start_f;
    }
    return java::fr_num(true);
}

bool PolylineTrace::combine_at_end(bool p_ignore_areas) {
    geometry::planar::Point* end_corner = java::narrow<geometry::planar::Point*>(this->last_corner());
    std::unique_ptr<java::util::Collection<board::Item*>> contacts(this->get_normal_contacts(java::narrow<geometry::planar::Point*>(end_corner), java::fr_num(false)));
    if (p_ignore_areas) {
        std::unique_ptr<java::util::Iterator<board::Item*>> it(contacts->iterator());
        while (it->hasNext()) {
                if ((java::narrow<board::ConductionArea*>(java::narrow<board::Item*>(it->next())) != nullptr)) {
                    it->remove();
                }
            }
    }
    if ((!java::fr_eq(contacts->size(), 1))) {
        return java::fr_num(false);
    }
    board::PolylineTrace* other_trace = nullptr;
    bool trace_found = java::fr_num(false);
    bool reverse_order = java::fr_num(false);
    std::unique_ptr<java::util::Iterator<board::Item*>> it(contacts->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                (java::fr_assign(other_trace, java::narrow<board::PolylineTrace*>(curr_ob)));
                if ((((java::fr_eq(other_trace->get_layer(), this->get_layer()) && other_trace->nets_equal(this)) && java::fr_eq(other_trace->get_half_width(), this->get_half_width())) && java::fr_eq(other_trace->get_fixed_state(), this->get_fixed_state()))) {
                    if (end_corner->equals(other_trace->first_corner())) {
                        (java::fr_assign(trace_found, true));
                        break;
                    } else                     if (end_corner->equals(other_trace->last_corner())) {
                        (java::fr_assign(reverse_order, true));
                        (java::fr_assign(trace_found, true));
                        break;
                    }
                }
            }
        }
    if (!trace_found) {
        return java::fr_num(false);
    }
    this->board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(this));
    java::Array<geometry::planar::Line*> this_lines = lines->arr;
    java::Array<geometry::planar::Line*> other_lines;
    if (reverse_order) {
        (java::fr_assign(other_lines, java::Array<geometry::planar::Line*>(other_trace->lines->arr.length)));
        for (int32_t i = 0; (java::fr_cmp(i, other_lines.length) < 0); ++i) {
            (java::fr_assign(other_lines[i], other_trace->lines->arr[((other_lines.length - 1) - i)]->opposite()));
        }
    } else {
        (java::fr_assign(other_lines, other_trace->lines->arr));
    }
    bool skip_line = java::fr_num(this_lines[(this_lines.length - 2)]->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(other_lines[1])));
    int32_t new_line_count = java::fr_num(((this_lines.length + other_lines.length) - 2));
    if (skip_line) {
        --new_line_count;
    }
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(new_line_count);
    java::arraycopy(this_lines, 0, new_lines, 0, (this_lines.length - 1));
    int32_t join_pos = java::fr_num((this_lines.length - 1));
    if (skip_line) {
        --join_pos;
    }
    java::arraycopy(other_lines, 1, new_lines, join_pos, (other_lines.length - 1));
    geometry::planar::Polyline* joined_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
    if ((!java::fr_eq(joined_polyline->arr.length, new_line_count))) {
        this->board->search_tree_manager->remove(java::narrow<board::Item*>(this));
        this->clear_search_tree_entries();
        retire_polyline(this->board, this->lines);
        (java::fr_assign(this->lines, joined_polyline));
        this->clear_derived_data();
        this->board->search_tree_manager->insert(java::narrow<board::Item*>(this));
    } else {
        int32_t to_no = java::fr_num(this_lines.length);
        if (skip_line) {
            --to_no;
        }
        this->board->search_tree_manager->merge_entries_at_end(java::narrow<board::PolylineTrace*>(other_trace), java::narrow<board::PolylineTrace*>(this), java::narrow<geometry::planar::Polyline*>(joined_polyline), java::fr_num((this_lines.length - 3)), java::fr_num(to_no));
        other_trace->clear_search_tree_entries();
        retire_polyline(this->board, this->lines);
        (java::fr_assign(this->lines, joined_polyline));
    }
    if ((java::fr_cmp(this->lines->arr.length, 3) < 0)) {
        this->board->remove_item(java::narrow<board::Item*>(this));
    }
    this->board->remove_item(java::narrow<board::Item*>(other_trace));
    if ((java::narrow<board::RoutingBoard*>(board) != nullptr)) {
        geometry::planar::FloatPoint* end_f = end_corner->to_float();
        java::narrow<board::RoutingBoard*>(board)->join_changed_area(end_f, java::fr_num(this->get_layer()));
        delete end_f;
    }
    return java::fr_num(true);
}

java::util::Collection<board::PolylineTrace*>* PolylineTrace::split(geometry::planar::IntOctagon* p_clip_shape) {
    java::util::Collection<board::PolylineTrace*>* result = java::narrow<java::util::Collection<board::PolylineTrace*>*>(new java::util::LinkedList<board::PolylineTrace*>());
    if (!this->nets_normal()) {
        result->add(this);
        return java::narrow<java::util::Collection<board::PolylineTrace*>*>(result);
    }
    bool own_trace_split = java::fr_num(false);
    board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    for (int32_t i = 0; (java::fr_cmp(i, (this->lines->arr.length - 2)) < 0); ++i) {
        if ((!java::fr_eq(p_clip_shape, nullptr))) {
            geometry::planar::LineSegment* curr_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this->lines, (i + 1)));
            geometry::planar::IntBox* segment_box = curr_segment->bounding_box();
            bool disjoint = !p_clip_shape->intersects(segment_box);
            delete segment_box->ll;
            delete segment_box->ur;
            delete segment_box;
            geometry::planar::free_polyline_segment(curr_segment);
            if (disjoint) {
                continue;
            }
        }
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(this->get_tree_shape(java::narrow<datastructures::ShapeTree*>(default_tree), java::fr_num(i)));
        geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this->lines, (i + 1)));
        java::util::Collection<datastructures::ShapeTree_TreeEntry*>* overlapping_tree_entries = java::narrow<java::util::Collection<datastructures::ShapeTree_TreeEntry*>*>(new java::util::LinkedList<datastructures::ShapeTree_TreeEntry*>());
        default_tree->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(this->get_layer()), overlapping_tree_entries);
        java::util::Iterator<datastructures::ShapeTree_TreeEntry*>* it = java::narrow<java::util::Iterator<datastructures::ShapeTree_TreeEntry*>*>(overlapping_tree_entries->iterator());
        // The tree entries are fresh copies owned by the list.
        struct SplitScratch {
            geometry::planar::LineSegment* segment;
            java::util::Collection<datastructures::ShapeTree_TreeEntry*>* entries;
            java::util::Iterator<datastructures::ShapeTree_TreeEntry*>*& it;
            ~SplitScratch()
            {
                delete it;
                for (auto* entry : java::iterate(entries))
                    delete entry;
                delete entries;
                geometry::planar::free_polyline_segment(segment);
            }
        } scratch{curr_line_segment, overlapping_tree_entries, it};
        while (it->hasNext()) {
                if (!this->is_on_the_board()) {
                    return java::narrow<java::util::Collection<board::PolylineTrace*>*>(result);
                }
                datastructures::ShapeTree_TreeEntry* found_entry = java::narrow<datastructures::ShapeTree_TreeEntry*>(java::narrow<datastructures::ShapeTree_TreeEntry*>(it->next()));
                if (!(java::narrow<board::Item*>(found_entry->object) != nullptr)) {
                    continue;
                }
                board::Item* found_item = java::narrow<board::Item*>(java::narrow<board::Item*>(found_entry->object));
                if (java::fr_eq(found_item, this)) {
                    if (((java::fr_cmp(found_entry->shape_index_in_object, (i - 1)) >= 0) && (java::fr_cmp(found_entry->shape_index_in_object, (i + 1)) <= 0))) {
                        continue;
                    }
                    if ((java::fr_cmp(i, found_entry->shape_index_in_object) < 0)) {
                        if (lines->corner(java::fr_num((i + 1)))->equals(lines->corner(java::fr_num(found_entry->shape_index_in_object)))) {
                            continue;
                        }
                    } else                     if ((java::fr_cmp(found_entry->shape_index_in_object, i) < 0)) {
                        if (lines->corner(java::fr_num((found_entry->shape_index_in_object + 1)))->equals(lines->corner(java::fr_num(i)))) {
                            continue;
                        }
                    }
                }
                if (!found_item->shares_net(java::narrow<board::Item*>(this))) {
                    continue;
                }
                if ((java::narrow<board::PolylineTrace*>(found_item) != nullptr)) {
                    board::PolylineTrace* found_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(found_item));
                    geometry::planar::LineSegment* found_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(found_trace->lines, (found_entry->shape_index_in_object + 1)));
                    java::Array<geometry::planar::Line*> intersecting_lines = found_line_segment->intersection(java::narrow<geometry::planar::LineSegment*>(curr_line_segment));
                    java::util::Collection<board::PolylineTrace*>* split_pieces = java::narrow<java::util::Collection<board::PolylineTrace*>*>(new java::util::LinkedList<board::PolylineTrace*>());
                    bool found_trace_split = java::fr_num(false);
                    if ((!java::fr_eq(found_trace, this))) {
                        for (int32_t j = 0; (java::fr_cmp(j, intersecting_lines.length) < 0); ++j) {
                            int32_t line_no = java::fr_num((found_entry->shape_index_in_object + 1));
                            java::Array<board::PolylineTrace*> curr_split_pieces = found_trace->split(java::fr_num(line_no), java::narrow<geometry::planar::Line*>(intersecting_lines[j]));
                            if ((!java::fr_eq(curr_split_pieces, nullptr))) {
                                for (int32_t k = 0; (java::fr_cmp(k, 2) < 0); ++k) {
                                    if ((!java::fr_eq(curr_split_pieces[k], nullptr))) {
                                        (java::fr_assign(found_trace_split, true));
                                        split_pieces->add(curr_split_pieces[k]);
                                    }
                                }
                                if (found_trace_split) {
                                    default_tree->overlapping_tree_entries(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(this->get_layer()), overlapping_tree_entries);
                                    delete it;
                                    (java::fr_assign(it, overlapping_tree_entries->iterator()));
                                    break;
                                }
                            }
                        }
                        if (!found_trace_split) {
                            split_pieces->add(found_trace);
                        }
                    }
                    (java::fr_assign(intersecting_lines, curr_line_segment->intersection(java::narrow<geometry::planar::LineSegment*>(found_line_segment))));
                    for (int32_t j = 0; (java::fr_cmp(j, intersecting_lines.length) < 0); ++j) {
                        java::Array<board::PolylineTrace*> curr_split_pieces = this->split(java::fr_num((i + 1)), java::narrow<geometry::planar::Line*>(intersecting_lines[j]));
                        if ((!java::fr_eq(curr_split_pieces, nullptr))) {
                            (java::fr_assign(own_trace_split, true));
                            for (int32_t k = 0; k < 2; ++k) {
                                if ((!java::fr_eq(curr_split_pieces[k], nullptr))) {
                                    java::util::Collection<board::PolylineTrace*>* sub_pieces = curr_split_pieces[k]->split(p_clip_shape);
                                    result->addAll(sub_pieces);
                                    delete sub_pieces;
                                }
                            }
                            break;
                        }
                    }
                    if ((found_trace_split || own_trace_split)) {
                        java::util::Iterator<board::PolylineTrace*>* it2 = java::narrow<java::util::Iterator<board::PolylineTrace*>*>(split_pieces->iterator());
                        for (int32_t j = 0; (java::fr_cmp(j, 2) < 0); ++j) {
                            while (it2->hasNext()) {
                                    board::PolylineTrace* curr_piece = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(it2->next()));
                                    this->board->remove_if_cycle(java::narrow<board::Trace*>(curr_piece));
                                }
                            delete it2;
                            (java::fr_assign(it2, result->iterator()));
                        }
                        delete it2;
                    }
                    delete split_pieces;
                    geometry::planar::free_polyline_segment(found_line_segment);
                    if (own_trace_split) {
                        break;
                    }
                } else                 if ((java::narrow<board::DrillItem*>(found_item) != nullptr)) {
                    board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(found_item));
                    geometry::planar::Point* split_point = java::narrow<geometry::planar::Point*>(curr_drill_item->get_center());
                    if (curr_line_segment->contains(java::narrow<geometry::planar::Point*>(split_point))) {
                        geometry::planar::Direction* split_line_direction = java::narrow<geometry::planar::Direction*>(curr_line_segment->get_line()->direction()->turn_45_degree(java::fr_num(2)));
                        geometry::planar::Line* split_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(split_point, split_line_direction));
                        java::Array<board::PolylineTrace*> pieces = this->split(java::fr_num((i + 1)), java::narrow<geometry::planar::Line*>(split_line));
                        if (java::fr_eq(pieces, nullptr)) {
                            delete split_line->b;
                            delete split_line;
                            if (split_line_direction != curr_line_segment->get_line()->direction())
                                delete split_line_direction;
                        }
                    }
                } else                 if ((!this->is_user_fixed() && (java::narrow<board::ConductionArea*>(found_item) != nullptr))) {
                    bool ignore_areas = java::fr_num(false);
                    if ((java::fr_cmp(this->net_no_arr.length, 0) > 0)) {
                        rules::Net* curr_net = java::narrow<rules::Net*>(this->board->rules->nets->get(this->net_no_arr[0]));
                        if (((!java::fr_eq(curr_net, nullptr)) && (!java::fr_eq(curr_net->get_class(), nullptr)))) {
                            (java::fr_assign(ignore_areas, curr_net->get_class()->get_ignore_cycles_with_areas()));
                        }
                    }
                    if (((!ignore_areas && this->get_start_contacts()->contains(found_item)) && this->get_end_contacts()->contains(found_item))) {
                        this->board->remove_item(java::narrow<board::Item*>(this));
                        return java::narrow<java::util::Collection<board::PolylineTrace*>*>(result);
                    }
                }
            }
        if (own_trace_split) {
            break;
        }
    }
    if (!own_trace_split) {
        result->add(this);
    }
    if ((java::fr_cmp(result->size(), 1) > 0)) {
        for (auto* fr_fe_curr_item : java::iterate(result)) {
            board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
            this->board->additional_update_after_change(java::narrow<board::Item*>(curr_item));
        }
        }
    }
    return java::narrow<java::util::Collection<board::PolylineTrace*>*>(result);
}

bool PolylineTrace::split_inside_drill_pad_prohibited(int32_t p_line_no, geometry::planar::Line* p_line) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Point* intersection = java::narrow<geometry::planar::Point*>(this->lines->arr[p_line_no]->intersection(java::narrow<geometry::planar::Line*>(p_line)));
    java::util::Collection<board::Item*>* overlap_items = java::narrow<java::util::Collection<board::Item*>*>(this->board->pick_items(java::narrow<geometry::planar::Point*>(intersection), java::fr_num(this->get_layer()), java::narrow<board::ItemSelectionFilter*>(nullptr)));
    bool pad_found = java::fr_num(false);
    for (auto* fr_fe_curr_item : java::iterate(overlap_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if (!curr_item->shares_net(java::narrow<board::Item*>(this))) {
            continue;
        }
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(curr_item));
            if (curr_drill_item->get_center()->equals(intersection)) {
                return java::fr_num(false);
            }
            (java::fr_assign(pad_found, true));
        } else         if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
            if ((((!java::fr_eq(curr_trace, this)) && curr_trace->first_corner()->equals(intersection)) || curr_trace->last_corner()->equals(intersection))) {
                return java::fr_num(false);
            }
        }
    }
    }
    return java::fr_num(pad_found);
}

java::Array<board::Trace*> PolylineTrace::split(geometry::planar::Point* p_point) {
    for (int32_t i = 0; (java::fr_cmp(i, (this->lines->arr.length - 2)) < 0); ++i) {
        geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this->lines, (i + 1)));
        if (curr_line_segment->contains(java::narrow<geometry::planar::Point*>(p_point))) {
            geometry::planar::Direction* split_line_direction = java::narrow<geometry::planar::Direction*>(curr_line_segment->get_line()->direction()->turn_45_degree(java::fr_num(2)));
            geometry::planar::Line* split_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_point, split_line_direction));
            java::Array<board::Trace*> result = this->split(java::fr_num((i + 1)), java::narrow<geometry::planar::Line*>(split_line));
            if ((!java::fr_eq(result, nullptr))) {
                return result;
            }
        }
    }
    return {};
}

java::Array<board::PolylineTrace*> PolylineTrace::split(int32_t p_line_no, geometry::planar::Line* p_new_end_line) {
    if (!this->is_on_the_board()) {
        return {};
    }
    java::Array<geometry::planar::Polyline*> split_polylines = lines->split(java::fr_num(p_line_no), java::narrow<geometry::planar::Line*>(p_new_end_line));
    if (java::fr_eq(split_polylines, nullptr)) {
        return {};
    }
    if ((!java::fr_eq(split_polylines.length, 2))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x54\x72\x61\x63\x65\x2e\x73\x70\x6c\x69\x74\x3a\x20\x61\x72\x72\x61\x79\x20\x6f\x66\x20\x6c\x65\x6e\x67\x74\x68\x20\x32\x20\x65\x78\x70\x65\x63\x74\x65\x64\x20\x66\x6f\x72\x20\x73\x70\x6c\x69\x74\x5f\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x73", 67));
        return {};
    }
    if (this->split_inside_drill_pad_prohibited(java::fr_num(p_line_no), java::narrow<geometry::planar::Line*>(p_new_end_line))) {
        geometry::planar::free_polyline_shell(split_polylines[0]);
        geometry::planar::free_polyline_shell(split_polylines[1]);
        return {};
    }
    this->board->remove_item(java::narrow<board::Item*>(this));
    java::Array<board::PolylineTrace*> result = java::Array<board::PolylineTrace*>(2);
    (java::fr_assign(result[0], this->board->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(split_polylines[0]), java::fr_num(this->get_layer()), java::fr_num(this->get_half_width()), net_no_arr, java::fr_num(this->clearance_class_no()), java::narrow<board::FixedState*>(this->get_fixed_state()))));
    (java::fr_assign(result[1], this->board->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(split_polylines[1]), java::fr_num(this->get_layer()), java::fr_num(this->get_half_width()), net_no_arr, java::fr_num(this->clearance_class_no()), java::narrow<board::FixedState*>(this->get_fixed_state()))));
    return result;
}

bool PolylineTrace::normalize(geometry::planar::IntOctagon* p_clip_shape) {
    bool observers_activated = java::fr_num(false);
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(this->board);
    if ((!java::fr_eq(this->board, nullptr))) {
        (java::fr_assign(observers_activated, !routing_board->observers_active()));
        if (observers_activated) {
            routing_board->start_notify_observers();
        }
    }
    java::util::Collection<board::PolylineTrace*>* split_pieces = java::narrow<java::util::Collection<board::PolylineTrace*>*>(this->split(p_clip_shape));
    bool result = java::fr_num((!java::fr_eq(split_pieces->size(), 1)));
    java::util::Iterator<board::PolylineTrace*>* it = java::narrow<java::util::Iterator<board::PolylineTrace*>*>(split_pieces->iterator());
    while (it->hasNext()) {
            board::PolylineTrace* curr_split_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(it->next()));
            if (curr_split_trace->is_on_the_board()) {
                bool trace_combined = java::fr_num(curr_split_trace->combine());
                if ((java::fr_eq(curr_split_trace->corner_count(), 2) && curr_split_trace->first_corner()->equals(curr_split_trace->last_corner()))) {
                    this->board->remove_item(java::narrow<board::Item*>(curr_split_trace));
                    (java::fr_assign(result, true));
                } else                 if (trace_combined) {
                    curr_split_trace->normalize(java::narrow<geometry::planar::IntOctagon*>(p_clip_shape));
                    (java::fr_assign(result, true));
                }
            }
        }
    delete it;
    delete split_pieces;
    if (observers_activated) {
        routing_board->end_notify_observers();
    }
    return java::fr_num(result);
}

bool PolylineTrace::pull_tight(board::PullTightAlgo* p_pull_tight_algo) {
    if (!this->is_on_the_board()) {
        return java::fr_num(false);
    }
    if (this->is_shove_fixed()) {
        return java::fr_num(false);
    }
    if (!this->nets_normal()) {
        return java::fr_num(false);
    }
    if (((java::fr_cmp(p_pull_tight_algo->only_net_no_arr.length, 0) > 0) && !this->nets_equal(p_pull_tight_algo->only_net_no_arr))) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(this->net_no_arr.length, 0) > 0)) {
        if (!this->board->rules->nets->get(this->net_no_arr[0])->get_class()->get_pull_tight()) {
            return java::fr_num(false);
        }
    }
    geometry::planar::Polyline* new_lines = java::narrow<geometry::planar::Polyline*>(p_pull_tight_algo->pull_tight(java::narrow<geometry::planar::Polyline*>(this->lines), java::fr_num(this->get_layer()), java::fr_num(this->get_half_width()), net_no_arr, java::fr_num(this->clearance_class_no()), this->touching_pins_at_end_corners()));
    if ((!java::fr_eq(new_lines, this->lines))) {
        this->change(java::narrow<geometry::planar::Polyline*>(new_lines));
        return java::fr_num(true);
    }
    board::AngleRestriction* angle_restriction = java::narrow<board::AngleRestriction*>(this->board->rules->get_trace_angle_restriction());
    if (((!java::fr_eq(angle_restriction, board::AngleRestriction::NINETY_DEGREE)) && (java::fr_cmp(this->board->rules->get_pin_edge_to_turn_dist(), 0) > 0))) {
        if (this->swap_connection_to_pin(java::fr_num(true))) {
            this->pull_tight(java::narrow<board::PullTightAlgo*>(p_pull_tight_algo));
            return java::fr_num(true);
        }
        if (this->swap_connection_to_pin(java::fr_num(false))) {
            this->pull_tight(java::narrow<board::PullTightAlgo*>(p_pull_tight_algo));
            return java::fr_num(true);
        }
        if (this->correct_connection_to_pin(java::fr_num(true), java::narrow<board::AngleRestriction*>(angle_restriction))) {
            this->pull_tight(java::narrow<board::PullTightAlgo*>(p_pull_tight_algo));
            return java::fr_num(true);
        }
        if (this->correct_connection_to_pin(java::fr_num(false), java::narrow<board::AngleRestriction*>(angle_restriction))) {
            this->pull_tight(java::narrow<board::PullTightAlgo*>(p_pull_tight_algo));
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool PolylineTrace::pull_tight(bool p_own_net_only, int32_t p_pull_tight_accuracy, datastructures::Stoppable* p_stoppable_thread) {
    if (!((java::narrow<board::RoutingBoard*>(this->board) != nullptr))) {
        return java::fr_num(false);
    }
    java::Array<int32_t> opt_net_no_arr;
    if (p_own_net_only) {
        (java::fr_assign(opt_net_no_arr, this->net_no_arr));
    } else {
        (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
    }
    board::PullTightAlgo* pull_tight_algo = java::narrow<board::PullTightAlgo*>(board::PullTightAlgo::get_instance(java::narrow<board::RoutingBoard*>(java::narrow<board::RoutingBoard*>(this->board)), opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(nullptr), java::fr_num(p_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::fr_num(-1), java::narrow<geometry::planar::Point*>(nullptr), java::fr_num(-1)));
    return java::fr_num(this->pull_tight(java::narrow<board::PullTightAlgo*>(pull_tight_algo)));
}

bool PolylineTrace::smoothen_end_corners_fork(bool p_own_net_only, int32_t p_pull_tight_accuracy, datastructures::Stoppable* p_stoppable_thread) {
    if (!((java::narrow<board::RoutingBoard*>(this->board) != nullptr))) {
        return java::fr_num(false);
    }
    java::Array<int32_t> opt_net_no_arr;
    if (p_own_net_only) {
        (java::fr_assign(opt_net_no_arr, this->net_no_arr));
    } else {
        (java::fr_assign(opt_net_no_arr, java::Array<int32_t>(0)));
    }
    board::PullTightAlgo* pull_tight_algo = java::narrow<board::PullTightAlgo*>(board::PullTightAlgo::get_instance(java::narrow<board::RoutingBoard*>(java::narrow<board::RoutingBoard*>(this->board)), opt_net_no_arr, java::narrow<geometry::planar::IntOctagon*>(nullptr), java::fr_num(p_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(p_stoppable_thread), java::fr_num(-1), java::narrow<geometry::planar::Point*>(nullptr), java::fr_num(-1)));
    return java::fr_num(pull_tight_algo->smoothen_end_corners_at_trace(java::narrow<board::PolylineTrace*>(this)));
}

geometry::planar::TileShape* PolylineTrace::get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index) {
    if (((java::fr_cmp(p_index, 0) < 0) || (java::fr_cmp(p_index, this->tile_shape_count()) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x54\x72\x61\x63\x65\x2e\x67\x65\x74\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x5f\x73\x68\x61\x70\x65\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 61));
        return nullptr;
    }
    geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this->lines, (p_index + 1)));
    geometry::planar::TileShape* result = java::narrow<geometry::planar::TileShape*>(curr_line_segment->to_simplex()->simplify());
    return java::narrow<geometry::planar::TileShape*>(result);
}

bool PolylineTrace::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

void PolylineTrace::change(geometry::planar::Polyline* p_new_polyline) {
    if (!this->is_on_the_board()) {
        (java::fr_assign(this->lines, p_new_polyline));
        return;
    }
    this->board->additional_update_after_change(java::narrow<board::Item*>(this));
    this->board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(this));
    int32_t last_index = java::fr_num(java::lang::Math::min(p_new_polyline->arr.length, this->lines->arr.length));
    int32_t index_of_first_different_line = java::fr_num(last_index);
    for (int32_t i = 0; (java::fr_cmp(i, last_index) < 0); ++i) {
        if ((!java::fr_eq(p_new_polyline->arr[i], lines->arr[i]))) {
            (java::fr_assign(index_of_first_different_line, i));
            break;
        }
    }
    if (java::fr_eq(index_of_first_different_line, last_index)) {
        return;
    }
    int32_t index_of_last_different_line = java::fr_num(-1);
    for (int32_t i = 1; (java::fr_cmp(i, last_index) <= 0); ++i) {
        if ((!java::fr_eq(p_new_polyline->arr[(p_new_polyline->arr.length - i)], lines->arr[(this->lines->arr.length - i)]))) {
            (java::fr_assign(index_of_last_different_line, (p_new_polyline->arr.length - i)));
            break;
        }
    }
    if ((java::fr_cmp(index_of_last_different_line, 0) < 0)) {
        return;
    }
    int32_t keep_at_start_count = java::fr_num(java::lang::Math::max((index_of_first_different_line - 2), 0));
    int32_t keep_at_end_count = java::fr_num(java::lang::Math::max(((p_new_polyline->arr.length - index_of_last_different_line) - 3), 0));
    this->board->search_tree_manager->change_entries(java::narrow<board::PolylineTrace*>(this), java::narrow<geometry::planar::Polyline*>(p_new_polyline), java::fr_num(keep_at_start_count), java::fr_num(keep_at_end_count));
    retire_polyline(this->board, this->lines);
    (java::fr_assign(this->lines, p_new_polyline));
    this->board->communication->observers->notify_changed(this);
    geometry::planar::IntOctagon* clip_shape = nullptr;
    if ((java::narrow<board::RoutingBoard*>(board) != nullptr)) {
        board::ChangedArea* changed_area = java::narrow<board::ChangedArea*>(java::narrow<board::RoutingBoard*>(board)->changed_area);
        if ((!java::fr_eq(changed_area, nullptr))) {
            (java::fr_assign(clip_shape, changed_area->get_area(java::fr_num(this->get_layer()))));
        }
    }
    this->normalize(java::narrow<geometry::planar::IntOctagon*>(clip_shape));
}

bool PolylineTrace::check_connection_to_pin(bool p_at_start) {
    if (java::fr_eq(this->board, nullptr)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(this->corner_count(), 2) < 0)) {
        return java::fr_num(true);
    }
    java::util::Collection<board::Item*>* contact_list = nullptr;
    if (p_at_start) {
        (java::fr_assign(contact_list, this->get_start_contacts()));
    } else {
        (java::fr_assign(contact_list, this->get_end_contacts()));
    }
    board::Pin* contact_pin = nullptr;
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if ((java::narrow<board::Pin*>(curr_contact) != nullptr)) {
            (java::fr_assign(contact_pin, java::narrow<board::Pin*>(curr_contact)));
            break;
        }
    }
    }
    if (java::fr_eq(contact_pin, nullptr)) {
        return java::fr_num(true);
    }
    java::util::Collection<board::Pin_TraceExitRestriction*>* trace_exit_restrictions = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(contact_pin->get_trace_exit_restrictions(java::fr_num(this->get_layer())));
    if (trace_exit_restrictions->isEmpty()) {
        return java::fr_num(true);
    }
    geometry::planar::Point* end_corner = nullptr;
    geometry::planar::Point* prev_end_corner = nullptr;
    if (p_at_start) {
        (java::fr_assign(end_corner, this->first_corner()));
        (java::fr_assign(prev_end_corner, this->lines->corner(java::fr_num(1))));
    } else {
        (java::fr_assign(end_corner, this->last_corner()));
        (java::fr_assign(prev_end_corner, this->lines->corner(java::fr_num((this->lines->corner_count() - 2)))));
    }
    geometry::planar::Direction* trace_end_direction = java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Point*>(end_corner), java::narrow<geometry::planar::Point*>(prev_end_corner)));
    if (java::fr_eq(trace_end_direction, nullptr)) {
        return java::fr_num(true);
    }
    board::Pin_TraceExitRestriction* matching_exit_restriction = nullptr;
    for (auto* fr_fe_curr_exit_restriction : java::iterate(trace_exit_restrictions)) {
        board::Pin_TraceExitRestriction* curr_exit_restriction = java::narrow<board::Pin_TraceExitRestriction*>(fr_fe_curr_exit_restriction);
{
        if (curr_exit_restriction->direction->equals(java::narrow<geometry::planar::Direction*>(trace_end_direction))) {
            (java::fr_assign(matching_exit_restriction, curr_exit_restriction));
            break;
        }
    }
    }
    if (java::fr_eq(matching_exit_restriction, nullptr)) {
        return java::fr_num(false);
    }
    double edge_to_turn_dist = java::fr_num(this->board->rules->get_pin_edge_to_turn_dist());
    if ((java::fr_cmp(edge_to_turn_dist, 0) < 0)) {
        return java::fr_num(false);
    }
    geometry::planar::FloatPoint* end_f = end_corner->to_float();
    geometry::planar::FloatPoint* prev_end_f = prev_end_corner->to_float();
    double end_line_length = java::fr_num(end_f->distance(prev_end_f));
    delete end_f;
    delete prev_end_f;
    double curr_clearance = java::fr_num(this->board->clearance_value(java::fr_num(this->clearance_class_no()), java::fr_num(contact_pin->clearance_class_no()), java::fr_num(this->get_layer())));
    double add_width = java::fr_num(java::lang::Math::max(edge_to_turn_dist, (curr_clearance + 1)));
    double preserve_length = java::fr_num(((matching_exit_restriction->min_length + this->get_half_width()) + add_width));
    if ((java::fr_cmp(preserve_length, end_line_length) > 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool PolylineTrace::correct_connection_to_pin(bool p_at_start, board::AngleRestriction* p_angle_restriction) {
    if (this->check_connection_to_pin(java::fr_num(p_at_start))) {
        return java::fr_num(false);
    }
    geometry::planar::Polyline* trace_polyline = nullptr;
    java::util::Collection<board::Item*>* contact_list = nullptr;
    if (p_at_start) {
        (java::fr_assign(trace_polyline, this->polyline()));
        (java::fr_assign(contact_list, this->get_start_contacts()));
    } else {
        (java::fr_assign(trace_polyline, this->polyline()->reverse()));
        (java::fr_assign(contact_list, this->get_end_contacts()));
    }
    board::Pin* contact_pin = nullptr;
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if ((java::narrow<board::Pin*>(curr_contact) != nullptr)) {
            (java::fr_assign(contact_pin, java::narrow<board::Pin*>(curr_contact)));
            break;
        }
    }
    }
    if (java::fr_eq(contact_pin, nullptr)) {
        return java::fr_num(false);
    }
    java::util::Collection<board::Pin_TraceExitRestriction*>* trace_exit_restrictions = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(contact_pin->get_trace_exit_restrictions(java::fr_num(this->get_layer())));
    if (trace_exit_restrictions->isEmpty()) {
        return java::fr_num(false);
    }
    geometry::planar::Shape* pin_shape = java::narrow<geometry::planar::Shape*>(contact_pin->get_shape(java::fr_num((this->get_layer() - contact_pin->first_layer()))));
    if (!(java::narrow<geometry::planar::TileShape*>(pin_shape) != nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(contact_pin->get_center());
    double edge_to_turn_dist = java::fr_num(this->board->rules->get_pin_edge_to_turn_dist());
    if ((java::fr_cmp(edge_to_turn_dist, 0) < 0)) {
        return java::fr_num(false);
    }
    double curr_clearance = java::fr_num(this->board->clearance_value(java::fr_num(this->clearance_class_no()), java::fr_num(contact_pin->clearance_class_no()), java::fr_num(this->get_layer())));
    double add_width = java::fr_num(java::lang::Math::max(edge_to_turn_dist, (curr_clearance + 1)));
    geometry::planar::TileShape* offset_pin_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(pin_shape)->offset((this->get_half_width() + add_width))));
    if ((java::fr_eq(p_angle_restriction, board::AngleRestriction::NINETY_DEGREE) || offset_pin_shape->is_IntBox())) {
        (java::fr_assign(offset_pin_shape, offset_pin_shape->bounding_box()));
    } else     if (java::fr_eq(p_angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE)) {
        (java::fr_assign(offset_pin_shape, offset_pin_shape->bounding_octagon()));
    }
    java::Array<java::Array<int32_t>> entries = offset_pin_shape->entrance_points(java::narrow<geometry::planar::Polyline*>(trace_polyline));
    if (java::fr_eq(entries.length, 0)) {
        return java::fr_num(false);
    }
    java::Array<int32_t> latest_entry_tuple = entries[(entries.length - 1)];
    geometry::planar::FloatPoint* trace_entry_location_approx = java::narrow<geometry::planar::FloatPoint*>(trace_polyline->arr[latest_entry_tuple[0]]->intersection_approx(java::narrow<geometry::planar::Line*>(offset_pin_shape->border_line(java::fr_num(latest_entry_tuple[1])))));
    double min_exit_corner_distance = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::Line* nearest_pin_exit_ray = nullptr;
    int32_t nearest_border_line_no = java::fr_num(-1);
    geometry::planar::Direction* pin_exit_direction = nullptr;
    geometry::planar::FloatPoint* nearest_exit_corner = nullptr;
    double TOLERANCE = java::fr_num(1);
    for (auto* fr_fe_curr_exit_restriction : java::iterate(trace_exit_restrictions)) {
        board::Pin_TraceExitRestriction* curr_exit_restriction = java::narrow<board::Pin_TraceExitRestriction*>(fr_fe_curr_exit_restriction);
{
        int32_t curr_intersecting_border_line_no = java::fr_num(offset_pin_shape->intersecting_border_line_no(java::narrow<geometry::planar::Point*>(pin_center), java::narrow<geometry::planar::Direction*>(curr_exit_restriction->direction)));
        geometry::planar::Line* curr_pin_exit_ray = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(pin_center, curr_exit_restriction->direction));
        geometry::planar::FloatPoint* curr_exit_corner = java::narrow<geometry::planar::FloatPoint*>(curr_pin_exit_ray->intersection_approx(java::narrow<geometry::planar::Line*>(offset_pin_shape->border_line(java::fr_num(curr_intersecting_border_line_no)))));
        double curr_exit_corner_distance = java::fr_num(curr_exit_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(trace_entry_location_approx)));
        bool new_nearest_corner_found = java::fr_num(false);
        if ((java::fr_cmp((curr_exit_corner_distance + TOLERANCE), min_exit_corner_distance) < 0)) {
            (java::fr_assign(new_nearest_corner_found, true));
        } else         if ((java::fr_cmp(curr_exit_corner_distance, (min_exit_corner_distance + TOLERANCE)) < 0)) {
            for (int32_t i = 1; (java::fr_cmp(i, trace_polyline->corner_count()) < 0); ++i) {
                geometry::planar::FloatPoint* curr_trace_corner = java::narrow<geometry::planar::FloatPoint*>(trace_polyline->corner_approx(java::fr_num(i)));
                double curr_trace_corner_distance = java::fr_num(curr_trace_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_exit_corner)));
                double old_trace_corner_distance = java::fr_num(curr_trace_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(nearest_exit_corner)));
                if ((java::fr_cmp((curr_trace_corner_distance + TOLERANCE), old_trace_corner_distance) < 0)) {
                    (java::fr_assign(new_nearest_corner_found, true));
                    break;
                } else                 if ((java::fr_cmp(curr_trace_corner_distance, (old_trace_corner_distance + TOLERANCE)) > 0)) {
                    break;
                }
            }
        }
        if (new_nearest_corner_found) {
            if (nearest_exit_corner != nullptr && nearest_exit_corner != curr_exit_corner)
                delete nearest_exit_corner;
            (java::fr_assign(min_exit_corner_distance, curr_exit_corner_distance));
            (java::fr_assign(nearest_pin_exit_ray, curr_pin_exit_ray));
            (java::fr_assign(nearest_border_line_no, curr_intersecting_border_line_no));
            (java::fr_assign(pin_exit_direction, curr_exit_restriction->direction));
            (java::fr_assign(nearest_exit_corner, curr_exit_corner));
        } else {
            delete curr_exit_corner;
        }
    }
    }
    delete nearest_exit_corner;
    delete trace_entry_location_approx;
    java::Array<geometry::planar::Line*> curr_lines;
    int32_t corner_count = java::fr_num(offset_pin_shape->border_line_count());
    int32_t clock_wise_side_diff = java::fr_num(java::fr_mod(((nearest_border_line_no - latest_entry_tuple[1]) + corner_count), corner_count));
    int32_t counter_clock_wise_side_diff = java::fr_num(java::fr_mod(((latest_entry_tuple[1] - nearest_border_line_no) + corner_count), corner_count));
    int32_t curr_border_line_no = java::fr_num(nearest_border_line_no);
    if ((java::fr_cmp(counter_clock_wise_side_diff, clock_wise_side_diff) <= 0)) {
        (java::fr_assign(curr_lines, java::Array<geometry::planar::Line*>((counter_clock_wise_side_diff + 3))));
        for (int32_t i = 0; (java::fr_cmp(i, counter_clock_wise_side_diff) <= 0); ++i) {
            (java::fr_assign(curr_lines[(i + 1)], offset_pin_shape->border_line(java::fr_num(curr_border_line_no))));
            (java::fr_assign(curr_border_line_no, java::fr_mod((curr_border_line_no + 1), corner_count)));
        }
    } else {
        (java::fr_assign(curr_lines, java::Array<geometry::planar::Line*>((clock_wise_side_diff + 3))));
        for (int32_t i = 0; (java::fr_cmp(i, clock_wise_side_diff) <= 0); ++i) {
            (java::fr_assign(curr_lines[(i + 1)], offset_pin_shape->border_line(java::fr_num(curr_border_line_no))));
            (java::fr_assign(curr_border_line_no, java::fr_mod(((curr_border_line_no - 1) + corner_count), corner_count)));
        }
    }
    (java::fr_assign(curr_lines[0], nearest_pin_exit_ray));
    (java::fr_assign(curr_lines[(curr_lines.length - 1)], trace_polyline->arr[latest_entry_tuple[0]]));
    geometry::planar::Polyline* border_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
    if (!this->board->check_polyline_trace(java::narrow<geometry::planar::Polyline*>(border_polyline), java::fr_num(this->get_layer()), java::fr_num(this->get_half_width()), this->net_no_arr, java::fr_num(this->clearance_class_no()))) {
        return java::fr_num(false);
    }
    java::Array<geometry::planar::Line*> cut_lines = java::Array<geometry::planar::Line*>(((trace_polyline->arr.length - latest_entry_tuple[0]) + 1));
    (java::fr_assign(cut_lines[0], curr_lines[(curr_lines.length - 2)]));
    for (int32_t i = 1; (java::fr_cmp(i, cut_lines.length) < 0); ++i) {
        (java::fr_assign(cut_lines[i], trace_polyline->arr[((latest_entry_tuple[0] + i) - 1)]));
    }
    geometry::planar::Polyline* cut_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(cut_lines));
    geometry::planar::Polyline* changed_polyline = nullptr;
    if (cut_polyline->first_corner()->equals(cut_polyline->last_corner())) {
        (java::fr_assign(changed_polyline, border_polyline));
    } else {
        (java::fr_assign(changed_polyline, border_polyline->combine(java::narrow<geometry::planar::Polyline*>(cut_polyline))));
    }
    if (!p_at_start) {
        (java::fr_assign(changed_polyline, changed_polyline->reverse()));
    }
    this->change(java::narrow<geometry::planar::Polyline*>(changed_polyline));
    (java::fr_assign(curr_lines, java::Array<geometry::planar::Line*>(3)));
    (java::fr_assign(curr_lines[0], new geometry::planar::Line(pin_center, pin_exit_direction->turn_45_degree(java::fr_num(2)))));
    (java::fr_assign(curr_lines[1], nearest_pin_exit_ray));
    (java::fr_assign(curr_lines[2], offset_pin_shape->border_line(java::fr_num(nearest_border_line_no))));
    geometry::planar::Polyline* exit_line_segment = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
    this->board->insert_trace(exit_line_segment, java::fr_num(this->get_layer()), java::fr_num(this->get_half_width()), this->net_no_arr, java::fr_num(this->clearance_class_no()), java::narrow<board::FixedState*>(board::FixedState::SHOVE_FIXED));
    return java::fr_num(true);
}

bool PolylineTrace::swap_connection_to_pin(bool p_at_start) {
    geometry::planar::Polyline* trace_polyline = nullptr;
    java::util::Collection<board::Item*>* contact_list = nullptr;
    if (p_at_start) {
        (java::fr_assign(trace_polyline, this->polyline()));
        (java::fr_assign(contact_list, this->get_start_contacts()));
    } else {
        (java::fr_assign(trace_polyline, this->polyline()->reverse()));
        (java::fr_assign(contact_list, this->get_end_contacts()));
    }
    geometry::planar::Polyline* reversed_polyline = p_at_start ? nullptr : trace_polyline;
    geometry::planar::Polyline* contact_polyline = nullptr;
    geometry::planar::Polyline* combined_polyline = nullptr;
    struct DropSwapPolylines {
        geometry::planar::Polyline* reversed;
        geometry::planar::Polyline*& contact;
        geometry::planar::Polyline*& combined;
        ~DropSwapPolylines()
        {
            geometry::planar::free_unkept_polyline(combined, reversed, contact);
            geometry::planar::free_unkept_polyline(reversed, contact, nullptr);
        }
    } drop_swap{reversed_polyline, contact_polyline, combined_polyline};
    if ((!java::fr_eq(contact_list->size(), 1))) {
        return java::fr_num(false);
    }
    board::Item* curr_contact = java::narrow<board::Item*>(java::narrow<board::Item*>(contact_list->iterator()->next()));
    if (!(java::fr_eq(curr_contact->get_fixed_state(), board::FixedState::SHOVE_FIXED) && (java::narrow<board::PolylineTrace*>(curr_contact) != nullptr))) {
        return java::fr_num(false);
    }
    board::PolylineTrace* contact_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_contact));
    contact_polyline = java::narrow<geometry::planar::Polyline*>(contact_trace->polyline());
    geometry::planar::Line* contact_last_line = java::narrow<geometry::planar::Line*>(contact_polyline->arr[(contact_polyline->arr.length - 2)]);
    geometry::planar::Line* first_line = java::narrow<geometry::planar::Line*>(trace_polyline->arr[1]);
    bool check_swap = java::fr_num(java::fr_eq(contact_last_line->direction()->projection(java::narrow<geometry::planar::Direction*>(first_line->direction())), datastructures::Signum::NEGATIVE));
    if (!check_swap) {
        double half_width = java::fr_num(this->get_half_width());
        if (((java::fr_cmp(trace_polyline->arr.length, 3) > 0) && (java::fr_cmp(trace_polyline->corner_approx(java::fr_num(0))->distance_square(java::narrow<geometry::planar::FloatPoint*>(trace_polyline->corner_approx(java::fr_num(1)))), (half_width * half_width)) <= 0))) {
            (java::fr_assign(check_swap, java::fr_eq(contact_last_line->direction()->projection(java::narrow<geometry::planar::Direction*>(trace_polyline->arr[2]->direction())), datastructures::Signum::NEGATIVE)));
        }
    }
    if (!check_swap) {
        return java::fr_num(false);
    }
    board::Pin* contact_pin = nullptr;
    java::util::Collection<board::Item*>* curr_contacts = java::narrow<java::util::Collection<board::Item*>*>(contact_trace->get_start_contacts());
    for (auto* fr_fe_tmp_contact : java::iterate(curr_contacts)) {
        board::Item* tmp_contact = java::narrow<board::Item*>(fr_fe_tmp_contact);
{
        if ((java::narrow<board::Pin*>(tmp_contact) != nullptr)) {
            (java::fr_assign(contact_pin, java::narrow<board::Pin*>(tmp_contact)));
            break;
        }
    }
    }
    if (java::fr_eq(contact_pin, nullptr)) {
        return java::fr_num(false);
    }
    combined_polyline = java::narrow<geometry::planar::Polyline*>(contact_polyline->combine(java::narrow<geometry::planar::Polyline*>(trace_polyline)));
    geometry::planar::Direction* nearest_pin_exit_direction = java::narrow<geometry::planar::Direction*>(contact_pin->calc_nearest_exit_restriction_direction(java::narrow<geometry::planar::Polyline*>(combined_polyline), java::fr_num(this->get_half_width()), java::fr_num(this->get_layer())));
    if ((java::fr_eq(nearest_pin_exit_direction, nullptr) || nearest_pin_exit_direction->equals(java::narrow<geometry::planar::Direction*>(contact_polyline->arr[1]->direction())))) {
        return java::fr_num(false);
    }
    contact_trace->set_fixed_state(java::narrow<board::FixedState*>(this->get_fixed_state()));
    this->combine();
    return java::fr_num(true);
}
}
