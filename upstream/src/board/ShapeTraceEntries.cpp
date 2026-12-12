#include "board/ShapeTraceEntries.h"
#include "autoroute/BumpArena.h"
#include "board/fr_package.h"
#include <algorithm>
#include <memory>
#include <vector>
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/RegularTileShape.h"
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
namespace {
// offset() returns the source shape, an EMPTY singleton or a fresh shape.
// A Simplex offset owns fresh translated lines; free them only if none escaped.
struct DropOffsetShapes {
    geometry::planar::TileShape* src;
    geometry::planar::TileShape* first;
    geometry::planar::TileShape* second;
    bool free_simplex_lines = false;
    void drop(geometry::planar::TileShape* p_shape)
    {
        if (p_shape == nullptr || p_shape == src
            || p_shape == geometry::planar::IntOctagon::EMPTY
            || p_shape == geometry::planar::IntBox::EMPTY
            || p_shape == geometry::planar::Simplex::EMPTY) {
            return;
        }
        if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_shape)) {
            delete box->ll;
            delete box->ur;
        } else if (geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(p_shape)) {
            if (free_simplex_lines) {
                for (int32_t i = 0; i < simplex->arr.length; ++i) {
                    delete simplex->arr[i]->a;
                    delete simplex->arr[i]->b;
                    delete simplex->arr[i]->dir;
                    delete simplex->arr[i];
                }
            }
            simplex->delete_precalculated();
        }
        delete p_shape;
    }
    ~DropOffsetShapes()
    {
        drop(second);
        if (first != second)
            drop(first);
    }
};

void release_unkept_simplex_lines(geometry::planar::TileShape* shape, geometry::planar::TileShape* src, java::Array<geometry::planar::Line*> kept)
{
    auto* simplex = dynamic_cast<geometry::planar::Simplex*>(shape);
    if (simplex == nullptr || shape == src || simplex == geometry::planar::Simplex::EMPTY)
        return;
    // the polyline may keep an opposite() copy, which shares a and b with the released line
    auto point_kept = [&](geometry::planar::Point* p) {
        for (int32_t j = 0; j < kept.length; ++j) {
            if (kept[j] != nullptr && (kept[j]->a == p || kept[j]->b == p))
                return true;
        }
        return false;
    };
    for (int32_t i = 0; i < simplex->arr.length; ++i) {
        geometry::planar::Line* line = simplex->arr[i];
        if (line == nullptr)
            continue;
        bool hold = false;
        for (int32_t j = 0; j < kept.length; ++j) {
            if (kept[j] == line)
                hold = true;
        }
        if (hold)
            continue;
        if (!point_kept(line->a))
            delete line->a;
        if (!point_kept(line->b))
            delete line->b;
        delete line->dir;
        delete line;
        simplex->arr[i] = nullptr;
    }
}
}

ShapeTraceEntries::ShapeTraceEntries(geometry::planar::TileShape* p_shape, int32_t p_layer, java::Array<int32_t> p_own_net_nos, int32_t p_cl_type, board::CalcFromSide* p_from_side, board::RoutingBoard* p_board) {
    this->shape_contains_trace_tails = false;
    this->found_obstacle = nullptr;
    (java::fr_assign(this->shape, p_shape));
    (java::fr_assign(this->layer, p_layer));
    (java::fr_assign(this->own_net_nos, p_own_net_nos));
    (java::fr_assign(this->cl_class, p_cl_type));
    (java::fr_assign(this->from_side, p_from_side));
    (java::fr_assign(this->board, p_board));
    (java::fr_assign(this->list_anchor, nullptr));
    (java::fr_assign(this->trace_piece_count, 0));
    (java::fr_assign(this->max_stack_level, 0));
    (java::fr_assign(this->shove_via_list, new java::util::LinkedList<board::Via*>()));
}

ShapeTraceEntries::ShapeTraceEntries() {
    this->shape_contains_trace_tails = false;
    this->found_obstacle = nullptr;
}

ShapeTraceEntries::~ShapeTraceEntries() {
    for (board::ShapeTraceEntries_EntryPoint* entry : all_entries) {
        delete entry->entry_approx;
        delete entry;
    }
    delete shove_via_list;
    for (board::CalcFromSide* curr : own_from_sides)
        delete curr;
}

bool ShapeTraceEntries::store_items(java::util::Collection<board::Item*>* p_item_list, bool p_is_pad_check, bool p_copper_sharing_allowed) {
    std::unique_ptr<java::util::Iterator<board::Item*>> it(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((!p_is_pad_check && (java::narrow<board::ViaObstacleArea*>(curr_item) != nullptr)) || (java::narrow<board::ComponentObstacleArea*>(curr_item) != nullptr))) {
                continue;
            }
            bool contains_own_net = java::fr_num(curr_item->shares_net_no(this->own_net_nos));
            if (((java::narrow<board::ConductionArea*>(curr_item) != nullptr) && (contains_own_net || !java::narrow<board::ConductionArea*>(curr_item)->get_is_obstacle()))) {
                continue;
            }
            if ((curr_item->is_shove_fixed() && !contains_own_net)) {
                (java::fr_assign(this->found_obstacle, curr_item));
                return java::fr_num(false);
            }
            if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
                if ((p_is_pad_check || !contains_own_net)) {
                    shove_via_list->add(java::narrow<board::Via*>(curr_item));
                }
            } else             if ((java::narrow<board::PolylineTrace*>(curr_item) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item));
                if (!this->store_trace(java::narrow<board::PolylineTrace*>(curr_trace))) {
                    return java::fr_num(false);
                }
            } else {
                if (contains_own_net) {
                    if (!p_copper_sharing_allowed) {
                        (java::fr_assign(this->found_obstacle, curr_item));
                        return java::fr_num(false);
                    }
                    if ((p_is_pad_check && !((java::narrow<board::Pin*>(curr_item) != nullptr) && java::narrow<board::Pin*>(curr_item)->drill_allowed()))) {
                        (java::fr_assign(this->found_obstacle, curr_item));
                        return java::fr_num(false);
                    }
                } else {
                    (java::fr_assign(this->found_obstacle, curr_item));
                    return java::fr_num(false);
                }
            }
        }
    this->search_from_side();
    this->resort();
    if (!this->calculate_stack_levels()) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

board::PolylineTrace* ShapeTraceEntries::next_substitute_trace_piece() {
    autoroute::ScratchScope scratch_scope(false);
    java::Array<board::ShapeTraceEntries_EntryPoint*> entries = this->pop_piece();
    if (java::fr_eq(entries, nullptr)) {
        return nullptr;
    }
    board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(entries[0]->trace);
    geometry::planar::TileShape* offset_shape = nullptr;
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    DropOffsetShapes drop_offsets{this->shape, nullptr, nullptr};
    if (search_tree->is_clearance_compensation_used()) {
        double curr_offset = java::fr_num((curr_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree)) + this->c_offset_add));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(shape->offset(curr_offset))));
        drop_offsets.first = offset_shape;
    } else {
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(shape->offset(curr_trace->get_half_width()))));
        drop_offsets.first = offset_shape;
        double cl_offset = java::fr_num((board->clearance_value(java::fr_num(curr_trace->clearance_class_no()), java::fr_num(this->cl_class), java::fr_num(this->layer)) + this->c_offset_add));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(offset_shape->offset(cl_offset))));
        drop_offsets.second = offset_shape;
    }
    int32_t edge_count = java::fr_num(shape->border_line_count());
    int32_t edge_diff = java::fr_num((entries[1]->edge_no - entries[0]->edge_no));
    java::Array<geometry::planar::Line*> piece_lines = java::Array<geometry::planar::Line*>((edge_diff + 3));
    (java::fr_assign(piece_lines[0], entries[0]->trace->polyline()->arr[entries[0]->trace_line_no]));
    (java::fr_assign(piece_lines[(piece_lines.length - 1)], entries[1]->trace->polyline()->arr[entries[1]->trace_line_no]));
    int32_t curr_edge_no = java::fr_num(java::fr_mod(entries[0]->edge_no, edge_count));
    // A piece owns its middle lines; only a simplex returns lines it keeps itself.
    bool copy_border_lines = offset_shape == this->shape && java::narrow<geometry::planar::Simplex*>(offset_shape) != nullptr;
    for (int32_t i = 1; (java::fr_cmp(i, (piece_lines.length - 1)) < 0); ++i) {
        geometry::planar::Line* border = offset_shape->border_line(java::fr_num(curr_edge_no));
        if (copy_border_lines) {
            geometry::planar::IntPoint* a = java::narrow<geometry::planar::IntPoint*>(border->a);
            geometry::planar::IntPoint* b = java::narrow<geometry::planar::IntPoint*>(border->b);
            border = new geometry::planar::Line(a->x, a->y, b->x, b->y);
        }
        (java::fr_assign(piece_lines[i], border));
        if (java::fr_eq(curr_edge_no, (edge_count - 1))) {
            (java::fr_assign(curr_edge_no, 0));
        } else {
            ++curr_edge_no;
        }
    }
    geometry::planar::Polyline* piece_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(piece_lines));
    release_unkept_simplex_lines(drop_offsets.first, this->shape, piece_polyline->arr);
    if (drop_offsets.second != drop_offsets.first)
        release_unkept_simplex_lines(drop_offsets.second, this->shape, piece_polyline->arr);
    if (piece_polyline->is_empty()) {
        geometry::planar::free_polyline_shell(piece_polyline);
        return java::narrow<board::PolylineTrace*>(this->next_substitute_trace_piece());
    }
    return java::narrow<board::PolylineTrace*>(new board::PolylineTrace(piece_polyline, this->layer, curr_trace->get_half_width(), curr_trace->net_no_arr, curr_trace->clearance_class_no(), 0, 0, board::FixedState::UNFIXED, this->board));
}

// For pieces that were only checked and never inserted. The polyline lines are
// shared with board traces, so only the containers and tree shapes are freed.
void ShapeTraceEntries::discard_substitute_trace_piece(board::PolylineTrace* p_piece) {
    if (p_piece == nullptr || p_piece->is_on_the_board()) {
        return;
    }
    if (board::ItemSearchTreesInfo* info = p_piece->search_trees_info) {
        for (auto* tree_info : java::iterate(info->tree_list)) {
            java::Array<geometry::planar::TileShape*> shapes = tree_info->precalculated_tree_shapes;
            for (int32_t i = 0; i < shapes.length; ++i) {
                geometry::planar::TileShape* shape = shapes[i];
                if (shape == nullptr || shape == geometry::planar::IntOctagon::EMPTY
                    || shape == geometry::planar::IntBox::EMPTY || shape == geometry::planar::Simplex::EMPTY) {
                    continue;
                }
                // Polyline::offset_shape builds every border line of a simplex and every box corner fresh.
                auto drop_simplex = [](geometry::planar::Simplex* s) {
                    for (int32_t j = 0; j < s->arr.length; ++j) {
                        delete s->arr[j]->a;
                        delete s->arr[j]->b;
                        delete s->arr[j]->dir;
                        delete s->arr[j];
                    }
                    s->delete_precalculated();
                };
                if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(shape)) {
                    geometry::planar::Simplex* s = oct->precalculated_to_simplex;
                    if (s != nullptr && s != geometry::planar::Simplex::EMPTY) {
                        oct->precalculated_to_simplex = nullptr;
                        drop_simplex(s);
                        delete s;
                    }
                } else if (geometry::planar::Simplex* s = java::narrow<geometry::planar::Simplex*>(shape)) {
                    drop_simplex(s);
                } else if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(shape)) {
                    delete box->ll;
                    delete box->ur;
                }
                delete shape;
            }
            delete tree_info;
        }
        delete info->tree_list;
        delete info;
        p_piece->search_trees_info = nullptr;
    }
    // The end lines belong to the cut trace, the middle lines were built for the piece.
    // Polyline may replace a middle line by an opposite() copy sharing its points.
    geometry::planar::Polyline* piece_lines = p_piece->lines;
    std::vector<geometry::planar::Line*> middle_lines;
    std::vector<geometry::planar::Point*> middle_points;
    auto add_unique = [](auto& p_vec, auto* p_obj) {
        if (std::find(p_vec.begin(), p_vec.end(), p_obj) == p_vec.end())
            p_vec.push_back(p_obj);
    };
    for (int32_t i = 1; i + 1 < piece_lines->arr.length; ++i) {
        geometry::planar::Line* curr = piece_lines->arr[i];
        if (std::find(middle_lines.begin(), middle_lines.end(), curr) != middle_lines.end())
            continue;
        middle_lines.push_back(curr);
        add_unique(middle_points, curr->a);
        add_unique(middle_points, curr->b);
    }
    for (geometry::planar::Point* curr : middle_points)
        delete curr;
    for (geometry::planar::Line* curr : middle_lines) {
        delete curr->dir;
        delete curr;
    }
    geometry::planar::free_polyline_shell(piece_lines);
    p_piece->lines = nullptr;
    delete p_piece;
}

int32_t ShapeTraceEntries::stack_depth() {
    return java::fr_num(this->max_stack_level);
}

int32_t ShapeTraceEntries::substitute_trace_count() {
    return java::fr_num(this->trace_piece_count);
}

bool ShapeTraceEntries::trace_tails_in_shape() {
    return java::fr_num(this->shape_contains_trace_tails);
}

void ShapeTraceEntries::cutout_traces(java::util::Collection<board::Item*>* p_item_list) {
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((java::narrow<board::PolylineTrace*>(curr_item) != nullptr) && !curr_item->shares_net_no(this->own_net_nos))) {
                this->cutout_trace(java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_item)), java::narrow<geometry::planar::ConvexShape*>(this->shape), java::fr_num(this->cl_class));
            }
        }
    delete it;
}

board::Item* ShapeTraceEntries::get_found_obstacle() {
    return java::narrow<board::Item*>(this->found_obstacle);
}

void ShapeTraceEntries::cutout_trace(board::PolylineTrace* p_trace, geometry::planar::ConvexShape* p_shape, int32_t p_cl_class) {
    if (!p_trace->is_on_the_board()) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x61\x63\x65\x45\x6e\x74\x72\x69\x65\x73\x2e\x63\x75\x74\x6f\x75\x74\x5f\x74\x72\x61\x63\x65\x20\x3a\x20\x74\x72\x61\x63\x65\x20\x69\x73\x20\x64\x65\x6c\x65\x74\x65\x64", 49));
        return;
    }
    geometry::planar::ConvexShape* offset_shape = nullptr;
    geometry::planar::ConvexShape* widened = nullptr;
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(p_trace->board);
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(board->search_tree_manager->get_default_tree());
    if (search_tree->is_clearance_compensation_used()) {
        double curr_offset = java::fr_num((p_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree)) + ShapeTraceEntries::c_offset_add));
        (java::fr_assign(offset_shape, p_shape->offset(java::fr_num(curr_offset))));
    } else {
        double cl_offset = java::fr_num((board->clearance_value(java::fr_num(p_trace->clearance_class_no()), java::fr_num(p_cl_class), java::fr_num(p_trace->get_layer())) + ShapeTraceEntries::c_offset_add));
        (java::fr_assign(widened, p_shape->offset(java::fr_num(p_trace->get_half_width()))));
        (java::fr_assign(offset_shape, widened->offset(java::fr_num(cl_offset))));
    }
    geometry::planar::Polyline* trace_lines = java::narrow<geometry::planar::Polyline*>(p_trace->polyline());
    java::Array<geometry::planar::Polyline*> pieces = offset_shape->cutout(trace_lines);
    if (widened != nullptr && widened != p_shape && widened != offset_shape)
        geometry::planar::free_offset_shape(java::narrow<geometry::planar::TileShape*>(widened));
    if ((java::fr_eq(pieces.length, 1) && java::fr_eq(pieces[0], trace_lines))) {
        if (offset_shape != p_shape)
            geometry::planar::free_offset_shape(java::narrow<geometry::planar::TileShape*>(offset_shape));
        return;
    }
    if (((java::fr_eq(pieces.length, 2) && offset_shape->is_outside(pieces[0]->first_corner())) && offset_shape->is_outside(pieces[1]->last_corner()))) {
        ShapeTraceEntries::fast_cutout_trace(java::narrow<board::PolylineTrace*>(p_trace), java::narrow<geometry::planar::Polyline*>(pieces[0]), java::narrow<geometry::planar::Polyline*>(pieces[1]));
    } else {
        board->remove_item(java::narrow<board::Item*>(p_trace));
        for (int32_t i = 0; (java::fr_cmp(i, pieces.length) < 0); ++i) {
            board->insert_trace_without_cleaning(java::narrow<geometry::planar::Polyline*>(pieces[i]), java::fr_num(p_trace->get_layer()), java::fr_num(p_trace->get_half_width()), p_trace->net_no_arr, java::fr_num(p_trace->clearance_class_no()), java::narrow<board::FixedState*>(board::FixedState::UNFIXED));
        }
    }
    // the pieces use the border lines of a simplex, those of a box or octagon are fresh
    if (offset_shape != p_shape && java::narrow<geometry::planar::RegularTileShape*>(offset_shape) != nullptr)
        geometry::planar::free_offset_shape(java::narrow<geometry::planar::TileShape*>(offset_shape));
}

void ShapeTraceEntries::fast_cutout_trace(board::PolylineTrace* p_trace, geometry::planar::Polyline* p_start_piece, geometry::planar::Polyline* p_end_piece) {
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(p_trace->board);
    board->additional_update_after_change(java::narrow<board::Item*>(p_trace));
    board->item_list->save_for_undo(java::narrow<datastructures::UndoableObjects_Storable*>(p_trace));
    board::PolylineTrace* start_piece = java::narrow<board::PolylineTrace*>(new board::PolylineTrace(p_start_piece, p_trace->get_layer(), p_trace->get_half_width(), p_trace->net_no_arr, p_trace->clearance_class_no(), 0, 0, board::FixedState::UNFIXED, board));
    (java::fr_assign(start_piece->board, board));
    board->item_list->insert(java::narrow<datastructures::UndoableObjects_Storable*>(start_piece));
    start_piece->set_on_the_board(java::fr_num(true));
    board::PolylineTrace* end_piece = java::narrow<board::PolylineTrace*>(new board::PolylineTrace(p_end_piece, p_trace->get_layer(), p_trace->get_half_width(), p_trace->net_no_arr, p_trace->clearance_class_no(), 0, 0, board::FixedState::UNFIXED, board));
    (java::fr_assign(end_piece->board, board));
    board->item_list->insert(java::narrow<datastructures::UndoableObjects_Storable*>(end_piece));
    end_piece->set_on_the_board(java::fr_num(true));
    board->search_tree_manager->reuse_entries_after_cutout(java::narrow<board::PolylineTrace*>(p_trace), java::narrow<board::PolylineTrace*>(start_piece), java::narrow<board::PolylineTrace*>(end_piece));
    board->remove_item(java::narrow<board::Item*>(p_trace));
    board->communication->observers->notify_new(start_piece);
    board->communication->observers->notify_new(end_piece);
}

bool ShapeTraceEntries::store_trace(board::PolylineTrace* p_trace) {
    board::ShapeSearchTree* search_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
    DropOffsetShapes drop_offsets{this->shape, nullptr, nullptr, true};
    geometry::planar::TileShape* offset_shape = nullptr;
    if (search_tree->is_clearance_compensation_used()) {
        double curr_offset = java::fr_num((p_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree)) + this->c_offset_add));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(shape->offset(curr_offset))));
        drop_offsets.first = offset_shape;
    } else {
        double cl_offset = java::fr_num((board->clearance_value(java::fr_num(p_trace->clearance_class_no()), java::fr_num(this->cl_class), java::fr_num(p_trace->get_layer())) + this->c_offset_add));
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(shape->offset(p_trace->get_half_width()))));
        drop_offsets.first = offset_shape;
        (java::fr_assign(offset_shape, java::narrow<geometry::planar::TileShape*>(offset_shape->offset(cl_offset))));
        drop_offsets.second = offset_shape;
    }
    bool owns_border_lines = java::narrow<geometry::planar::RegularTileShape*>(offset_shape) != nullptr;
    java::Array<java::Array<int32_t>> entries = offset_shape->entrance_points(java::narrow<geometry::planar::Polyline*>(p_trace->polyline()));
    for (int32_t i = 0; (java::fr_cmp(i, entries.length) < 0); ++i) {
        java::Array<int32_t> entry_tuple = entries[i];
        geometry::planar::Line* border_line = offset_shape->border_line(java::fr_num(entry_tuple[1]));
        geometry::planar::FloatPoint* entry_approx = java::narrow<geometry::planar::FloatPoint*>(p_trace->polyline()->arr[entry_tuple[0]]->intersection_approx(border_line));
        if (owns_border_lines) {
            delete border_line->a;
            delete border_line->b;
            delete border_line->dir;
            delete border_line;
        }
        this->insert_entry_point(java::narrow<board::PolylineTrace*>(p_trace), java::fr_num(entry_tuple[0]), java::fr_num(entry_tuple[1]), java::narrow<geometry::planar::FloatPoint*>(entry_approx));
    }
    if (!p_trace->shares_net_no(this->own_net_nos)) {
        if (!p_trace->nets_normal()) {
            return java::fr_num(false);
        }
        geometry::planar::Point* end_corner = java::narrow<geometry::planar::Point*>(p_trace->first_corner());
        java::util::Collection<board::Item*>* contact_list = nullptr;
        for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
            if (offset_shape->contains(end_corner)) {
                if (java::fr_eq(i, 0)) {
                    (java::fr_assign(contact_list, p_trace->get_start_contacts()));
                } else {
                    (java::fr_assign(contact_list, p_trace->get_end_contacts()));
                }
                int32_t contact_count = java::fr_num(0);
                bool store_end_corner = java::fr_num(true);
                java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contact_list->iterator());
                while (it->hasNext()) {
                        board::Item* contact_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                        if (!contact_item->is_route()) {
                            (java::fr_assign(this->found_obstacle, contact_item));
                            return java::fr_num(false);
                        }
                        if ((java::narrow<board::Trace*>(contact_item) != nullptr)) {
                            if (((contact_item->is_shove_fixed() || (!java::fr_eq(java::narrow<board::Trace*>(contact_item)->get_half_width(), p_trace->get_half_width()))) || (!java::fr_eq(contact_item->clearance_class_no(), p_trace->clearance_class_no())))) {
                                if (offset_shape->contains_inside(java::narrow<geometry::planar::Point*>(end_corner))) {
                                    (java::fr_assign(this->found_obstacle, contact_item));
                                    return java::fr_num(false);
                                }
                            }
                        } else                         if ((java::narrow<board::Via*>(contact_item) != nullptr)) {
                            geometry::planar::TileShape* via_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<board::Via*>(contact_item)->get_tile_shape_on_layer(java::fr_num(this->layer)));
                            double via_trace_diff = java::fr_num((via_shape->smallest_radius() - p_trace->get_compensated_half_width(java::narrow<board::ShapeSearchTree*>(search_tree))));
                            if (!search_tree->is_clearance_compensation_used()) {
                                int32_t via_clearance = java::fr_num(board->clearance_value(java::fr_num(contact_item->clearance_class_no()), java::fr_num(this->cl_class), java::fr_num(this->layer)));
                                int32_t trace_clearance = java::fr_num(board->clearance_value(java::fr_num(p_trace->clearance_class_no()), java::fr_num(this->cl_class), java::fr_num(this->layer)));
                                if ((java::fr_cmp(trace_clearance, via_clearance) > 0)) {
                                    (via_trace_diff += (via_clearance - trace_clearance));
                                }
                            }
                            if ((java::fr_cmp(via_trace_diff, 0) < 0)) {
                                (java::fr_assign(this->found_obstacle, contact_item));
                                return java::fr_num(false);
                            }
                            if ((java::fr_eq(via_trace_diff, 0) && !offset_shape->contains_inside(java::narrow<geometry::planar::Point*>(end_corner)))) {
                                (java::fr_assign(store_end_corner, false));
                            }
                        }
                        ++contact_count;
                    }
                if ((java::fr_eq(contact_count, 1) && store_end_corner)) {
                    geometry::planar::Point* projection = java::narrow<geometry::planar::Point*>(offset_shape->nearest_border_point(java::narrow<geometry::planar::Point*>(end_corner)));
{
                        int32_t projection_side = java::fr_num(offset_shape->contains_on_border_line_no(java::narrow<geometry::planar::Point*>(projection)));
                        int32_t trace_line_segment_no;
                        if (java::fr_eq(i, 0)) {
                            (java::fr_assign(trace_line_segment_no, 0));
                        } else {
                            (java::fr_assign(trace_line_segment_no, (p_trace->polyline()->arr.length - 1)));
                        }
                        if ((java::fr_cmp(projection_side, 0) >= 0)) {
                            this->insert_entry_point(java::narrow<board::PolylineTrace*>(p_trace), java::fr_num(trace_line_segment_no), java::fr_num(projection_side), java::narrow<geometry::planar::FloatPoint*>(projection->to_float()));
                        }
                    }
                } else                 if ((java::fr_eq(contact_count, 0) && offset_shape->contains_inside(java::narrow<geometry::planar::Point*>(end_corner)))) {
                    (java::fr_assign(this->shape_contains_trace_tails, true));
                }
            }
            (java::fr_assign(end_corner, p_trace->last_corner()));
        }
    }
    (java::fr_assign(this->found_obstacle, p_trace));
    return java::fr_num(true);
}

void ShapeTraceEntries::search_from_side() {
    if (((!java::fr_eq(this->from_side, nullptr)) && (java::fr_cmp(this->from_side->no, 0) >= 0))) {
        return;
    }
    board::ShapeTraceEntries_EntryPoint* curr_node = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    int32_t curr_fromside_no = java::fr_num(0);
    geometry::planar::FloatPoint* curr_entry_approx = nullptr;
    while ((!java::fr_eq(curr_node, nullptr))) {
            if (curr_node->trace->shares_net_no(this->own_net_nos)) {
                (java::fr_assign(curr_fromside_no, curr_node->edge_no));
                (java::fr_assign(curr_entry_approx, curr_node->entry_approx));
                break;
            }
            (java::fr_assign(curr_node, curr_node->next));
        }
    (java::fr_assign(this->from_side, new board::CalcFromSide(curr_fromside_no, curr_entry_approx)));
    own_from_sides.push_back(this->from_side);
}

void ShapeTraceEntries::resort() {
    int32_t edge_count = java::fr_num(this->shape->border_line_count());
    if (((java::fr_cmp(this->from_side->no, 0) < 0) || (java::fr_cmp(from_side->no, edge_count) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x61\x63\x65\x45\x6e\x74\x72\x69\x65\x73\x2e\x72\x65\x73\x6f\x72\x74\x3a\x20\x66\x72\x6f\x6d\x20\x73\x69\x64\x65\x20\x6e\x6f\x74\x20\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x64", 50));
        return;
    }
    // Simplex caches its corners and shares its border lines; the other tile shapes build them fresh.
    const bool fresh_parts = java::narrow<geometry::planar::Simplex*>(shape) == nullptr;
    auto projection_on_border = [this, fresh_parts](geometry::planar::FloatPoint* p_point) {
        geometry::planar::Line* border = shape->border_line(java::fr_num(from_side->no));
        geometry::planar::FloatPoint* result = p_point->projection_approx(border);
        if (fresh_parts) {
            delete border->a;
            delete border->b;
            delete border->dir;
            delete border;
        }
        return result;
    };
    geometry::planar::FloatPoint* compare_corner_1 = java::narrow<geometry::planar::FloatPoint*>(shape->corner_approx(this->from_side->no));
    geometry::planar::FloatPoint* compare_corner_2 = nullptr;
    if (java::fr_eq(from_side->no, (edge_count - 1))) {
        (java::fr_assign(compare_corner_2, shape->corner_approx(0)));
    } else {
        (java::fr_assign(compare_corner_2, shape->corner_approx((from_side->no + 1))));
    }
    struct DropResortPoints {
        bool fresh_corners;
        geometry::planar::FloatPoint* corner_1;
        geometry::planar::FloatPoint* corner_2;
        geometry::planar::FloatPoint* projection = nullptr;
        ~DropResortPoints() {
            if (fresh_corners) {
                delete corner_1;
                delete corner_2;
            }
            delete projection;
        }
    } drop_resort_points{ fresh_parts, compare_corner_1, compare_corner_2 };
    double from_point_dist = java::fr_num(0);
    geometry::planar::FloatPoint* from_point_projection = nullptr;
    if ((!java::fr_eq(from_side->border_intersection, nullptr))) {
        (java::fr_assign(from_point_projection, projection_on_border(this->from_side->border_intersection)));
        drop_resort_points.projection = from_point_projection;
        (java::fr_assign(from_point_dist, from_point_projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_1))));
        if ((java::fr_cmp(from_point_dist, compare_corner_1->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_2))) >= 0)) {
            (java::fr_assign(this->from_side, new board::CalcFromSide(from_side->no, nullptr)));
            own_from_sides.push_back(this->from_side);
        }
    }
    board::ShapeTraceEntries_EntryPoint* curr = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    board::ShapeTraceEntries_EntryPoint* prev = nullptr;
    while ((!java::fr_eq(curr, nullptr))) {
            if ((java::fr_cmp(curr->edge_no, this->from_side->no) > 0)) {
                break;
            }
            if (java::fr_eq(curr->edge_no, from_side->no)) {
                if ((!java::fr_eq(from_side->border_intersection, nullptr))) {
                    std::unique_ptr<geometry::planar::FloatPoint> curr_projection(projection_on_border(curr->entry_approx));
                    if (((java::fr_cmp(curr_projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_1)), from_point_dist) >= 0) && (java::fr_cmp(curr_projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(from_point_projection)), curr_projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_1))) <= 0))) {
                        break;
                    }
                } else {
                    if ((java::fr_cmp(curr->entry_approx->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_2)), curr->entry_approx->distance_square(java::narrow<geometry::planar::FloatPoint*>(compare_corner_1))) <= 0)) {
                        break;
                    }
                }
            }
            (java::fr_assign(prev, curr));
            (java::fr_assign(curr, prev->next));
        }
    if (((!java::fr_eq(curr, nullptr)) && (!java::fr_eq(curr, this->list_anchor)))) {
        board::ShapeTraceEntries_EntryPoint* new_anchor = java::narrow<board::ShapeTraceEntries_EntryPoint*>(curr);
        while ((!java::fr_eq(curr, nullptr))) {
                (java::fr_assign(prev, curr));
                (java::fr_assign(curr, prev->next));
            }
        (java::fr_assign(prev->next, this->list_anchor));
        (java::fr_assign(curr, this->list_anchor));
        while ((!java::fr_eq(curr, new_anchor))) {
                (curr->edge_no += edge_count);
                (java::fr_assign(prev, curr));
                (java::fr_assign(curr, prev->next));
            }
        (java::fr_assign(prev->next, nullptr));
        (java::fr_assign(this->list_anchor, new_anchor));
    }
    if (java::fr_eq(this->list_anchor, nullptr)) {
        return;
    }
    (java::fr_assign(prev, this->list_anchor));
    java::Array<int32_t> prev_net_nos = prev->trace->net_no_arr;
    (java::fr_assign(curr, list_anchor->next));
    java::Array<int32_t> curr_net_nos;
    board::ShapeTraceEntries_EntryPoint* next = nullptr;
    if ((!java::fr_eq(curr, nullptr))) {
        (java::fr_assign(curr_net_nos, curr->trace->net_no_arr));
        (java::fr_assign(next, curr->next));
    } else {
        (java::fr_assign(next, nullptr));
        (java::fr_assign(curr_net_nos, java::Array<int32_t>(0)));
    }
    board::ShapeTraceEntries_EntryPoint* before_prev = nullptr;
    while ((!java::fr_eq(next, nullptr))) {
            java::Array<int32_t> next_net_nos = next->trace->net_no_arr;
            if ((this->net_nos_equal(prev_net_nos, curr_net_nos) && this->net_nos_equal(curr_net_nos, next_net_nos))) {
                (java::fr_assign(prev->next, next));
            } else {
                (java::fr_assign(before_prev, prev));
                (java::fr_assign(prev, curr));
                (java::fr_assign(prev_net_nos, curr_net_nos));
            }
            (java::fr_assign(curr_net_nos, next_net_nos));
            (java::fr_assign(curr, next));
            (java::fr_assign(next, curr->next));
        }
    if (((!java::fr_eq(curr, nullptr)) && this->net_nos_equal(curr_net_nos, this->own_net_nos))) {
        (java::fr_assign(prev->next, nullptr));
        if (this->net_nos_equal(prev_net_nos, this->own_net_nos)) {
            if ((!java::fr_eq(before_prev, nullptr))) {
                (java::fr_assign(before_prev->next, nullptr));
            } else {
                (java::fr_assign(this->list_anchor, nullptr));
            }
        }
    }
    if (((!java::fr_eq(this->list_anchor, nullptr)) && this->list_anchor->trace->nets_equal(this->own_net_nos))) {
        (java::fr_assign(this->list_anchor, list_anchor->next));
        if (((!java::fr_eq(this->list_anchor, nullptr)) && this->list_anchor->trace->nets_equal(this->own_net_nos))) {
            (java::fr_assign(this->list_anchor, list_anchor->next));
        }
    }
}

bool ShapeTraceEntries::calculate_stack_levels() {
    if (java::fr_eq(this->list_anchor, nullptr)) {
        return java::fr_num(true);
    }
    board::ShapeTraceEntries_EntryPoint* curr_entry = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    java::Array<int32_t> curr_net_nos = curr_entry->trace->net_no_arr;
    int32_t curr_level;
    if (this->net_nos_equal(curr_net_nos, this->own_net_nos)) {
        (java::fr_assign(curr_level, 0));
    } else {
        (java::fr_assign(curr_level, 1));
    }
    while ((!java::fr_eq(curr_entry, nullptr))) {
            if ((java::fr_cmp(curr_entry->stack_level, 0) < 0)) {
                ++this->trace_piece_count;
                (java::fr_assign(curr_entry->stack_level, curr_level));
                if ((java::fr_cmp(curr_level, this->max_stack_level) > 0)) {
                    if ((java::fr_cmp(this->max_stack_level, 1) > 0)) {
                        (java::fr_assign(this->found_obstacle, curr_entry->trace));
                    }
                    (java::fr_assign(this->max_stack_level, curr_level));
                }
            }
            board::ShapeTraceEntries_EntryPoint* check_entry = java::narrow<board::ShapeTraceEntries_EntryPoint*>(curr_entry->next);
            int32_t index_of_next_foreign_set = java::fr_num(0);
            int32_t index_of_last_occurance_of_set = java::fr_num(0);
            int32_t next_index = java::fr_num(0);
            board::ShapeTraceEntries_EntryPoint* last_own_entry = nullptr;
            board::ShapeTraceEntries_EntryPoint* first_foreign_entry = nullptr;
            while ((!java::fr_eq(check_entry, nullptr))) {
                    ++next_index;
                    java::Array<int32_t> check_net_nos = check_entry->trace->net_no_arr;
                    if (this->net_nos_equal(check_net_nos, curr_net_nos)) {
                        (java::fr_assign(index_of_last_occurance_of_set, next_index));
                        (java::fr_assign(last_own_entry, check_entry));
                        (java::fr_assign(check_entry->stack_level, curr_entry->stack_level));
                    } else                     if (java::fr_eq(index_of_next_foreign_set, 0)) {
                        (java::fr_assign(index_of_next_foreign_set, next_index));
                        (java::fr_assign(first_foreign_entry, check_entry));
                    }
                    (java::fr_assign(check_entry, check_entry->next));
                }
            board::ShapeTraceEntries_EntryPoint* next_entry = nullptr;
            if ((!java::fr_eq(next_index, 0))) {
                if (((!java::fr_eq(index_of_next_foreign_set, 0)) && (java::fr_cmp(index_of_next_foreign_set, index_of_last_occurance_of_set) < 0))) {
                    (java::fr_assign(next_entry, first_foreign_entry));
                    if ((java::fr_cmp(next_entry->stack_level, 0) >= 0)) {
                        return java::fr_num(false);
                    }
                    ++curr_level;
                } else {
                    if ((!java::fr_eq(index_of_last_occurance_of_set, 0))) {
                        (java::fr_assign(next_entry, last_own_entry));
                    } else {
                        (java::fr_assign(next_entry, first_foreign_entry));
                        if ((java::fr_cmp(next_entry->stack_level, 0) >= 0)) {
                            --curr_level;
                            if ((!java::fr_eq(next_entry->stack_level, curr_level))) {
                                return java::fr_num(false);
                            }
                        }
                    }
                }
                (java::fr_assign(curr_net_nos, next_entry->trace->net_no_arr));
                (java::fr_assign(check_entry, curr_entry->next));
                while ((!java::fr_eq(check_entry, next_entry))) {
                        (java::fr_assign(check_entry, check_entry->next));
                    }
                (java::fr_assign(curr_entry->next, next_entry));
                (java::fr_assign(curr_entry, next_entry));
            } else {
                (java::fr_assign(curr_entry, nullptr));
            }
        }
    if ((!java::fr_eq(curr_level, 1))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x61\x63\x65\x45\x6e\x74\x72\x69\x65\x73\x2e\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x5f\x73\x74\x61\x63\x6b\x5f\x6c\x65\x76\x65\x6c\x73\x3a\x20\x63\x75\x72\x72\x5f\x6c\x65\x76\x65\x6c\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 65));
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

java::Array<board::ShapeTraceEntries_EntryPoint*> ShapeTraceEntries::pop_piece() {
    if (java::fr_eq(this->list_anchor, nullptr)) {
        if ((!java::fr_eq(this->trace_piece_count, 0))) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x61\x63\x65\x45\x6e\x74\x72\x69\x65\x73\x3a\x20\x74\x72\x61\x63\x65\x5f\x70\x69\x65\x63\x65\x5f\x63\x6f\x75\x6e\x74\x20\x69\x73\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 52));
        }
        return {};
    }
    board::ShapeTraceEntries_EntryPoint* first = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    board::ShapeTraceEntries_EntryPoint* prev_first = nullptr;
    while ((!java::fr_eq(first, nullptr))) {
            if (java::fr_eq(first->stack_level, this->max_stack_level)) {
                break;
            }
            (java::fr_assign(prev_first, first));
            (java::fr_assign(first, first->next));
        }
    if (java::fr_eq(first, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x68\x61\x70\x65\x54\x72\x61\x63\x65\x45\x6e\x74\x72\x69\x65\x73\x3a\x20\x6d\x61\x78\x5f\x73\x74\x61\x63\x6b\x5f\x6c\x65\x76\x65\x6c\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 44));
        return {};
    }
    java::Array<board::ShapeTraceEntries_EntryPoint*> result = java::Array<board::ShapeTraceEntries_EntryPoint*>(2);
    (java::fr_assign(result[0], first));
    board::ShapeTraceEntries_EntryPoint* last = java::narrow<board::ShapeTraceEntries_EntryPoint*>(first);
    board::ShapeTraceEntries_EntryPoint* after_last = java::narrow<board::ShapeTraceEntries_EntryPoint*>(first->next);
    while ((!java::fr_eq(after_last, nullptr))) {
            if (((!java::fr_eq(after_last->stack_level, this->max_stack_level)) || !after_last->trace->nets_equal(first->trace))) {
                break;
            }
            (java::fr_assign(last, after_last));
            (java::fr_assign(after_last, last->next));
        }
    (java::fr_assign(result[1], last));
    if ((!java::fr_eq(prev_first, nullptr))) {
        (java::fr_assign(prev_first->next, after_last));
    } else {
        (java::fr_assign(this->list_anchor, after_last));
    }
    (java::fr_assign(this->max_stack_level, 0));
    board::ShapeTraceEntries_EntryPoint* curr = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    while ((!java::fr_eq(curr, nullptr))) {
            if ((java::fr_cmp(curr->stack_level, this->max_stack_level) > 0)) {
                (java::fr_assign(this->max_stack_level, curr->stack_level));
            }
            (java::fr_assign(curr, curr->next));
        }
    --this->trace_piece_count;
    if (first->trace->nets_equal(this->own_net_nos)) {
        (java::fr_assign(result, this->pop_piece()));
    }
    return result;
}

void ShapeTraceEntries::insert_entry_point(board::PolylineTrace* p_trace, int32_t p_trace_line_no, int32_t p_edge_no, geometry::planar::FloatPoint* p_entry_approx) {
    board::ShapeTraceEntries_EntryPoint* new_entry = java::narrow<board::ShapeTraceEntries_EntryPoint*>(new board::ShapeTraceEntries_EntryPoint(p_trace, p_trace_line_no, p_edge_no, p_entry_approx));
    all_entries.push_back(new_entry);
    board::ShapeTraceEntries_EntryPoint* curr_prev = nullptr;
    board::ShapeTraceEntries_EntryPoint* curr_next = java::narrow<board::ShapeTraceEntries_EntryPoint*>(this->list_anchor);
    while ((!java::fr_eq(curr_next, nullptr))) {
            if ((java::fr_cmp(curr_next->edge_no, new_entry->edge_no) > 0)) {
                break;
            }
            if (java::fr_eq(curr_next->edge_no, new_entry->edge_no)) {
                geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(shape->corner_approx(p_edge_no));
                geometry::planar::FloatPoint* next_corner = nullptr;
                if (java::fr_eq(p_edge_no, (shape->border_line_count() - 1))) {
                    (java::fr_assign(next_corner, shape->corner_approx(0)));
                } else {
                    (java::fr_assign(next_corner, shape->corner_approx((new_entry->edge_no + 1))));
                }
                const bool before_next = java::fr_cmp(prev_corner->scalar_product(java::narrow<geometry::planar::FloatPoint*>(p_entry_approx), java::narrow<geometry::planar::FloatPoint*>(next_corner)), prev_corner->scalar_product(java::narrow<geometry::planar::FloatPoint*>(curr_next->entry_approx), java::narrow<geometry::planar::FloatPoint*>(next_corner))) <= 0;
                // a simplex caches its float corners, a box or octagon computes them fresh
                if (java::narrow<geometry::planar::RegularTileShape*>(shape) != nullptr) {
                    delete prev_corner;
                    delete next_corner;
                }
                if (before_next) {
                    break;
                }
            }
            (java::fr_assign(curr_prev, curr_next));
            (java::fr_assign(curr_next, curr_next->next));
        }
    (java::fr_assign(new_entry->next, curr_next));
    if ((!java::fr_eq(curr_prev, nullptr))) {
        (java::fr_assign(curr_prev->next, new_entry));
    } else {
        (java::fr_assign(this->list_anchor, new_entry));
    }
}

bool ShapeTraceEntries::net_nos_equal(java::Array<int32_t> p_net_nos_1, java::Array<int32_t> p_net_nos_2) {
    if ((!java::fr_eq(p_net_nos_1.length, p_net_nos_2.length))) {
        return java::fr_num(false);
    }
    for (auto fr_fe_curr_net_no_1 : java::iterate(p_net_nos_1)) {
        int32_t curr_net_no_1 = java::narrow<int32_t>(fr_fe_curr_net_no_1);
{
        bool net_no_found = java::fr_num(false);
        for (auto fr_fe_curr_net_no_2 : java::iterate(p_net_nos_2)) {
            int32_t curr_net_no_2 = java::narrow<int32_t>(fr_fe_curr_net_no_2);
{
            if (java::fr_eq(curr_net_no_1, curr_net_no_2)) {
                (java::fr_assign(net_no_found, true));
            }
        }
        }
        if (!net_no_found) {
            return java::fr_num(false);
        }
    }
    }
    return java::fr_num(true);
}

ShapeTraceEntries_EntryPoint::ShapeTraceEntries_EntryPoint(board::PolylineTrace* p_trace, int32_t p_trace_line_no, int32_t p_edge_no, geometry::planar::FloatPoint* p_entry_approx) {
    (java::fr_assign(this->trace, p_trace));
    (java::fr_assign(this->edge_no, p_edge_no));
    (java::fr_assign(this->trace_line_no, p_trace_line_no));
    (java::fr_assign(this->entry_approx, p_entry_approx));
    (java::fr_assign(this->stack_level, -1));
}
}
