#pragma once

#include <unordered_set>

#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/TileShape.h"

namespace geometry { namespace planar {

inline void free_owned_line(Line* p_line)
{
    delete p_line->a;
    delete p_line->b;
    delete p_line->dir;
    delete p_line;
}

// IntBox::bounding_octagon / to_IntOctagon always allocate a new octagon.
inline void free_fresh_box_octagon(IntOctagon* p_oct)
{
    if (p_oct != nullptr && p_oct != IntOctagon::EMPTY)
        delete p_oct;
}

inline bool is_fresh_box_octagon(TileShape* p_src, IntOctagon* p_oct)
{
    return p_oct != nullptr && p_oct != IntOctagon::EMPTY
        && java::narrow<IntBox*>(p_src) != nullptr && p_oct != p_src;
}

// Polyline::offset_shape returns a fresh shape: simplex lines and box corners are its own.
inline void free_offset_shape(TileShape* p_shape)
{
    if (p_shape == nullptr || p_shape == IntOctagon::EMPTY || p_shape == IntBox::EMPTY || p_shape == Simplex::EMPTY)
        return;
    if (IntOctagon* oct = java::narrow<IntOctagon*>(p_shape)) {
        Simplex* cached = oct->precalculated_to_simplex;
        if (cached != nullptr && cached != Simplex::EMPTY) {
            oct->precalculated_to_simplex = nullptr;
            for (int32_t i = 0; i < cached->arr.length; ++i)
                free_owned_line(cached->arr[i]);
            cached->delete_precalculated();
            delete cached;
        }
    } else if (IntBox* box = java::narrow<IntBox*>(p_shape)) {
        delete box->ll;
        delete box->ur;
    } else if (Simplex* simplex = java::narrow<Simplex*>(p_shape)) {
        for (int32_t i = 0; i < simplex->arr.length; ++i)
            free_owned_line(simplex->arr[i]);
        simplex->delete_precalculated();
    }
    delete p_shape;
}

// Frees the corner caches and the polyline object; the lines are left alone.
inline void free_polyline_shell(Polyline* p_polyline)
{
    for (int32_t i = 0; i < p_polyline->precalculated_float_corners.length; ++i)
        delete p_polyline->precalculated_float_corners[i];
    for (int32_t i = 0; i < p_polyline->precalculated_corners.length; ++i)
        delete p_polyline->precalculated_corners[i];
    if (p_polyline->precalculated_bounding_box != nullptr) {
        delete p_polyline->precalculated_bounding_box->ll;
        delete p_polyline->precalculated_bounding_box->ur;
        delete p_polyline->precalculated_bounding_box;
    }
    p_polyline->precalculated_float_corners = nullptr;
    p_polyline->precalculated_corners = nullptr;
    p_polyline->precalculated_bounding_box = nullptr;
    delete p_polyline;
}

// LineSegment::to_polyline keeps the segment lines or replaces them by opposite() copies sharing a and b.
inline void free_segment_polyline(Polyline* p_polyline, LineSegment* p_segment)
{
    for (int32_t i = 0; i < p_polyline->arr.length; ++i) {
        Line* curr = p_polyline->arr[i];
        if (curr != p_segment->start && curr != p_segment->middle && curr != p_segment->end) {
            delete curr->dir;
            delete curr;
        }
    }
    free_polyline_shell(p_polyline);
}

// A LineSegment on the lines of a polyline owns only its cached end points.
inline void free_polyline_segment(LineSegment* p_segment)
{
    delete p_segment->precalculated_start_point;
    delete p_segment->precalculated_end_point;
    delete p_segment;
}

// For a polyline built from caller-owned corner points: the lines are fresh,
// only the b point of the two end lines is their own.
inline void free_point_polyline(Polyline* p_polyline)
{
    const int32_t n = p_polyline->arr.length;
    for (int32_t i = 0; i < n; ++i) {
        Line* curr = p_polyline->arr[i];
        if (i == 0 || i == n - 1)
            delete curr->b;
        delete curr->dir;
        delete curr;
    }
    free_polyline_shell(p_polyline);
}

// Drop a discarded polyline. Lines that also sit in a kept polyline stay.
// opposite() copies share a and b; those points stay when a kept line still uses them.
// opposite() shares a and b with the source line, so only dir and the Line object go.
// p_freed stops a second discarded polyline from deleting the same line.
inline void free_unkept_polyline(Polyline* p_drop, Polyline* p_keep_a, Polyline* p_keep_b,
    Polyline* p_keep_c = nullptr, std::unordered_set<Line*>* p_freed = nullptr)
{
    if (p_drop == nullptr || p_drop == p_keep_a || p_drop == p_keep_b || p_drop == p_keep_c)
        return;
    std::unordered_set<Line*> kept_lines;
    auto note = [&](Polyline* p_keep) {
        if (p_keep == nullptr)
            return;
        for (int32_t i = 0; i < p_keep->arr.length; ++i) {
            if (p_keep->arr[i] != nullptr)
                kept_lines.insert(p_keep->arr[i]);
        }
    };
    note(p_keep_a);
    note(p_keep_b);
    note(p_keep_c);
    for (int32_t i = 0; i < p_drop->arr.length; ++i) {
        Line* line = p_drop->arr[i];
        if (line == nullptr || kept_lines.count(line) != 0)
            continue;
        if (p_freed != nullptr && !p_freed->insert(line).second)
            continue;
        delete line->dir;
        delete line;
        p_drop->arr[i] = nullptr;
    }
    free_polyline_shell(p_drop);
}

}}
