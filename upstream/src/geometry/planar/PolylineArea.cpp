#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Stoppable.h"
#include <memory>
#include <unordered_set>

namespace {
// Cut pieces are built from coordinates, so an IntBox owns its corners.
// Simplex lines may be shared and stay.
void drop_piece(geometry::planar::TileShape* p_piece) {
    if (p_piece == geometry::planar::IntBox::EMPTY || p_piece == geometry::planar::IntOctagon::EMPTY || p_piece == geometry::planar::Simplex::EMPTY)
        return;
    if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_piece)) {
        delete box->ll;
        delete box->ur;
    }
    delete p_piece;
}

void collect_pieces(java::util::Collection<geometry::planar::TileShape*>* p_list, std::unordered_set<geometry::planar::TileShape*>& p_set) {
    std::unique_ptr<java::util::Iterator<geometry::planar::TileShape*>> it(p_list->iterator());
    while (it->hasNext())
        p_set.insert(it->next());
}
}

namespace geometry { namespace planar {
PolylineArea::PolylineArea(geometry::planar::PolylineShape* p_border_shape, java::Array<geometry::planar::PolylineShape*> p_hole_arr) {
    this->precalculated_convex_pieces = nullptr;
    (java::fr_assign(this->border_shape, p_border_shape));
    (java::fr_assign(this->hole_arr, p_hole_arr));
}

PolylineArea::PolylineArea() {
    this->precalculated_convex_pieces = nullptr;
}

int32_t PolylineArea::dimension() {
    return java::fr_num(border_shape->dimension());
}

bool PolylineArea::is_bounded() {
    return java::fr_num(border_shape->is_bounded());
}

bool PolylineArea::is_empty() {
    return java::fr_num(border_shape->is_empty());
}

bool PolylineArea::is_contained_in(geometry::planar::IntBox* p_box) {
    return java::fr_num(border_shape->is_contained_in(java::narrow<geometry::planar::IntBox*>(p_box)));
}

geometry::planar::Shape* PolylineArea::get_border() {
    return java::narrow<geometry::planar::Shape*>(this->border_shape);
}

java::Array<geometry::planar::Shape*> PolylineArea::get_holes() {
    return this->hole_arr;
}

geometry::planar::IntBox* PolylineArea::bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(border_shape->bounding_box());
}

geometry::planar::IntOctagon* PolylineArea::bounding_octagon() {
    return java::narrow<geometry::planar::IntOctagon*>(border_shape->bounding_octagon());
}

bool PolylineArea::contains(geometry::planar::FloatPoint* p_point) {
    if (!border_shape->contains(p_point)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
        if (this->hole_arr[i]->contains(p_point)) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool PolylineArea::contains(geometry::planar::Point* p_point) {
    if (!border_shape->contains(p_point)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
        if (this->hole_arr[i]->contains_inside(java::narrow<geometry::planar::Point*>(p_point))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

geometry::planar::FloatPoint* PolylineArea::nearest_point_approx(geometry::planar::FloatPoint* p_from_point) {
    double min_dist = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* result = nullptr;
    java::Array<geometry::planar::TileShape*> convex_shapes = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_shapes.length) < 0); ++i) {
        geometry::planar::FloatPoint* curr_nearest_point = java::narrow<geometry::planar::FloatPoint*>(convex_shapes[i]->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
        double curr_dist = java::fr_num(curr_nearest_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
        if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
            (java::fr_assign(min_dist, curr_dist));
            (java::fr_assign(result, curr_nearest_point));
        }
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

geometry::planar::Area* PolylineArea::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Area*>(this);
    }
    geometry::planar::PolylineShape* translated_border = java::narrow<geometry::planar::PolylineShape*>(border_shape->translate_by(java::narrow<geometry::planar::Vector*>(p_vector)));
    java::Array<geometry::planar::PolylineShape*> translated_holes = java::Array<geometry::planar::PolylineShape*>(hole_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
        (java::fr_assign(translated_holes[i], this->hole_arr[i]->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolylineArea(translated_border, translated_holes));
}

java::Array<geometry::planar::FloatPoint*> PolylineArea::corner_approx_arr() {
    int32_t corner_count = java::fr_num(border_shape->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
        (corner_count += this->hole_arr[i]->border_line_count());
    }
    java::Array<geometry::planar::FloatPoint*> result = java::Array<geometry::planar::FloatPoint*>(corner_count);
    java::Array<geometry::planar::FloatPoint*> curr_corner_arr = border_shape->corner_approx_arr();
    java::arraycopy(curr_corner_arr, 0, result, 0, curr_corner_arr.length);
    int32_t dest_pos = java::fr_num(curr_corner_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
        (java::fr_assign(curr_corner_arr, this->hole_arr[i]->corner_approx_arr()));
        java::arraycopy(curr_corner_arr, 0, result, dest_pos, curr_corner_arr.length);
        (dest_pos += curr_corner_arr.length);
    }
    return result;
}

java::Array<geometry::planar::TileShape*> PolylineArea::split_to_convex() {
    return this->split_to_convex(java::narrow<datastructures::Stoppable*>(nullptr));
}

java::Array<geometry::planar::TileShape*> PolylineArea::split_to_convex(datastructures::Stoppable* p_stoppable_thread) {
    if (java::fr_eq(this->precalculated_convex_pieces, nullptr)) {
        java::Array<geometry::planar::TileShape*> convex_border_pieces = border_shape->split_to_convex();
        if (java::fr_eq(convex_border_pieces, nullptr)) {
            return {};
        }
        java::util::Collection<geometry::planar::TileShape*>* curr_piece_list = java::narrow<java::util::Collection<geometry::planar::TileShape*>*>(new java::util::LinkedList<geometry::planar::TileShape*>());
        std::unordered_set<geometry::planar::TileShape*> border_pieces;
        for (int32_t i = 0; (java::fr_cmp(i, convex_border_pieces.length) < 0); ++i) {
            curr_piece_list->add(convex_border_pieces[i]);
            border_pieces.insert(convex_border_pieces[i]);
        }
        // The border pieces belong to border_shape; everything cut from them is owned here.
        auto drop_lists = [&](java::util::Collection<geometry::planar::TileShape*>* p_old_list, java::util::Collection<geometry::planar::TileShape*>* p_kept_list) {
            std::unordered_set<geometry::planar::TileShape*> kept;
            if (p_kept_list != nullptr)
                collect_pieces(p_kept_list, kept);
            for (geometry::planar::TileShape* piece : border_pieces) {
                if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(piece))
                    kept.insert(oct->precalculated_to_simplex);
            }
            std::unordered_set<geometry::planar::TileShape*> old_pieces;
            collect_pieces(p_old_list, old_pieces);
            std::unordered_set<geometry::planar::TileShape*> dropped;
            for (geometry::planar::TileShape* piece : old_pieces) {
                if (kept.count(piece) != 0 || border_pieces.count(piece) != 0)
                    continue;
                dropped.insert(piece);
                geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(piece);
                if (oct != nullptr && oct != geometry::planar::IntOctagon::EMPTY && oct->precalculated_to_simplex != nullptr && kept.count(oct->precalculated_to_simplex) == 0) {
                    dropped.insert(oct->precalculated_to_simplex);
                    oct->precalculated_to_simplex = nullptr;
                }
            }
            for (geometry::planar::TileShape* piece : dropped)
                drop_piece(piece);
            delete p_old_list;
        };
        for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
            if ((java::fr_cmp(this->hole_arr[i]->dimension(), 2) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x41\x72\x65\x61\x2e\x20\x73\x70\x6c\x69\x74\x5f\x74\x6f\x5f\x63\x6f\x6e\x76\x65\x78\x3a\x20\x64\x69\x6d\x65\x6e\x6e\x73\x69\x6f\x6e\x20\x32\x20\x66\x6f\x72\x20\x68\x6f\x6c\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 61));
                continue;
            }
            java::Array<geometry::planar::TileShape*> convex_hole_pieces = this->hole_arr[i]->split_to_convex();
            if (java::fr_eq(convex_hole_pieces, nullptr)) {
                drop_lists(curr_piece_list, nullptr);
                return {};
            }
            for (int32_t j = 0; (java::fr_cmp(j, convex_hole_pieces.length) < 0); ++j) {
                geometry::planar::TileShape* curr_hole_piece = java::narrow<geometry::planar::TileShape*>(convex_hole_pieces[j]);
                java::util::Collection<geometry::planar::TileShape*>* new_piece_list = java::narrow<java::util::Collection<geometry::planar::TileShape*>*>(new java::util::LinkedList<geometry::planar::TileShape*>());
                std::unique_ptr<java::util::Iterator<geometry::planar::TileShape*>> it(curr_piece_list->iterator());
                while (it->hasNext()) {
                        if (((!java::fr_eq(p_stoppable_thread, nullptr)) && p_stoppable_thread->is_stop_requested())) {
                            it.reset();
                            drop_lists(curr_piece_list, new_piece_list);
                            drop_lists(new_piece_list, nullptr);
                            return {};
                        }
                        geometry::planar::TileShape* curr_divide_piece = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(it->next()));
                        this->cutout_hole_piece(java::narrow<geometry::planar::TileShape*>(curr_divide_piece), java::narrow<geometry::planar::TileShape*>(curr_hole_piece), new_piece_list);
                    }
                it.reset();
                drop_lists(curr_piece_list, new_piece_list);
                (java::fr_assign(curr_piece_list, new_piece_list));
            }
        }
        (java::fr_assign(this->precalculated_convex_pieces, java::Array<geometry::planar::TileShape*>(curr_piece_list->size())));
        std::unique_ptr<java::util::Iterator<geometry::planar::TileShape*>> it(curr_piece_list->iterator());
        for (int32_t i = 0; (java::fr_cmp(i, precalculated_convex_pieces.length) < 0); ++i) {
            (java::fr_assign(this->precalculated_convex_pieces[i], java::narrow<geometry::planar::TileShape*>(it->next())));
        }
        it.reset();
        delete curr_piece_list;
    }
    return this->precalculated_convex_pieces;
}

geometry::planar::Area* PolylineArea::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    geometry::planar::PolylineShape* new_border = java::narrow<geometry::planar::PolylineShape*>(border_shape->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole)));
    java::Array<geometry::planar::PolylineShape*> new_hole_arr = java::Array<geometry::planar::PolylineShape*>(hole_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_hole_arr.length) < 0); ++i) {
        (java::fr_assign(new_hole_arr[i], this->hole_arr[i]->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolylineArea(new_border, new_hole_arr));
}

geometry::planar::Area* PolylineArea::rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) {
    geometry::planar::PolylineShape* new_border = java::narrow<geometry::planar::PolylineShape*>(border_shape->rotate_approx(java::fr_num(p_angle), java::narrow<geometry::planar::FloatPoint*>(p_pole)));
    java::Array<geometry::planar::PolylineShape*> new_hole_arr = java::Array<geometry::planar::PolylineShape*>(hole_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_hole_arr.length) < 0); ++i) {
        (java::fr_assign(new_hole_arr[i], this->hole_arr[i]->rotate_approx(java::fr_num(p_angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolylineArea(new_border, new_hole_arr));
}

geometry::planar::Area* PolylineArea::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    geometry::planar::PolylineShape* new_border = java::narrow<geometry::planar::PolylineShape*>(border_shape->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole)));
    java::Array<geometry::planar::PolylineShape*> new_hole_arr = java::Array<geometry::planar::PolylineShape*>(hole_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_hole_arr.length) < 0); ++i) {
        (java::fr_assign(new_hole_arr[i], this->hole_arr[i]->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolylineArea(new_border, new_hole_arr));
}

geometry::planar::Area* PolylineArea::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    geometry::planar::PolylineShape* new_border = java::narrow<geometry::planar::PolylineShape*>(border_shape->mirror_horizontal(java::narrow<geometry::planar::IntPoint*>(p_pole)));
    java::Array<geometry::planar::PolylineShape*> new_hole_arr = java::Array<geometry::planar::PolylineShape*>(hole_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_hole_arr.length) < 0); ++i) {
        (java::fr_assign(new_hole_arr[i], this->hole_arr[i]->mirror_horizontal(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolylineArea(new_border, new_hole_arr));
}

void PolylineArea::cutout_hole_piece(geometry::planar::TileShape* p_divide_piece, geometry::planar::TileShape* p_hole_piece, java::util::Collection<geometry::planar::TileShape*>* p_result_pieces) {
    java::Array<geometry::planar::TileShape*> result_pieces = p_divide_piece->cutout(p_hole_piece);
    for (int32_t i = 0; (java::fr_cmp(i, result_pieces.length) < 0); ++i) {
        geometry::planar::TileShape* curr_piece = java::narrow<geometry::planar::TileShape*>(result_pieces[i]);
        if (java::fr_eq(curr_piece->dimension(), 2)) {
            p_result_pieces->add(curr_piece);
        } else if (curr_piece != p_divide_piece) {
            drop_piece(curr_piece);
        }
    }
}
}}
