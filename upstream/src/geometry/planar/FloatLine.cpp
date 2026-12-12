#include "geometry/planar/FloatLine.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
void FloatLine::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_ptr(mark, a);
    debugMemoryLeak_trace_ptr(mark, b);
}
const char* FloatLine::type_name() const { return "FloatLine"; }
FloatLine::FloatLine(geometry::planar::FloatPoint* p_a, geometry::planar::FloatPoint* p_b) {
    (java::fr_assign(this->a, p_a));
    (java::fr_assign(this->b, p_b));
}

geometry::planar::FloatLine* FloatLine::opposite() {
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(this->b, this->a));
}

geometry::planar::FloatLine* FloatLine::adjust_direction(geometry::planar::FloatLine* p_other) {
    if (java::fr_eq(this->b->side_of(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(p_other->a)), p_other->b->side_of(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(p_other->a)))) {
        return java::narrow<geometry::planar::FloatLine*>(this);
    }
    return java::narrow<geometry::planar::FloatLine*>(this->opposite());
}

geometry::planar::FloatPoint* FloatLine::intersection(geometry::planar::FloatLine* p_other) {
    double d1x = java::fr_num((this->b->x - this->a->x));
    double d1y = java::fr_num((this->b->y - this->a->y));
    double d2x = java::fr_num((p_other->b->x - p_other->a->x));
    double d2y = java::fr_num((p_other->b->y - p_other->a->y));
    double det_1 = java::fr_num(((this->a->x * this->b->y) - (this->a->y * this->b->x)));
    double det_2 = java::fr_num(((p_other->a->x * p_other->b->y) - (p_other->a->y * p_other->b->x)));
    double det = java::fr_num(((d2x * d1y) - (d2y * d1x)));
    double is_x;
    double is_y;
    if (java::fr_eq(det, 0)) {
        return nullptr;
    }
    (java::fr_assign(is_x, (((d2x * det_1) - (d1x * det_2)) / det)));
    (java::fr_assign(is_y, (((d2y * det_1) - (d1y * det_2)) / det)));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(is_x, is_y));
}

geometry::planar::FloatLine* FloatLine::translate(double p_dist) {
    double dx = java::fr_num((b->x - a->x));
    double dy = java::fr_num((b->y - a->y));
    double dxdx = java::fr_num((dx * dx));
    double dydy = java::fr_num((dy * dy));
    double lenght = java::fr_num(java::lang::Math::sqrt((dxdx + dydy)));
    geometry::planar::FloatPoint* new_a = nullptr;
    if ((java::fr_cmp(dxdx, dydy) <= 0)) {
        double rel_x = java::fr_num(((p_dist * lenght) / dy));
        (java::fr_assign(new_a, new geometry::planar::FloatPoint((this->a->x - rel_x), this->a->y)));
    } else {
        double rel_y = java::fr_num(((p_dist * lenght) / dx));
        (java::fr_assign(new_a, new geometry::planar::FloatPoint(this->a->x, (this->a->y + rel_y))));
    }
    geometry::planar::FloatPoint* new_b = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((new_a->x + dx), (new_a->y + dy)));
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(new_a, new_b));
}

double FloatLine::signed_distance(geometry::planar::FloatPoint* p_point) {
    double dx = java::fr_num((this->b->x - this->a->x));
    double dy = java::fr_num((this->b->y - this->a->y));
    double det = java::fr_num(((dy * (p_point->x - this->a->x)) - (dx * (p_point->y - this->a->y))));
    double length = java::fr_num(java::lang::Math::sqrt(((dx * dx) + (dy * dy))));
    return java::fr_num((det / length));
}

geometry::planar::FloatPoint* FloatLine::perpendicular_projection(geometry::planar::FloatPoint* p_point) {
    double dx = java::fr_num((b->x - a->x));
    double dy = java::fr_num((b->y - a->y));
    if ((java::fr_eq(dx, 0) && java::fr_eq(dy, 0))) {
        return java::narrow<geometry::planar::FloatPoint*>(this->a);
    }
    double dxdx = java::fr_num((dx * dx));
    double dydy = java::fr_num((dy * dy));
    double dxdy = java::fr_num((dx * dy));
    double denominator = java::fr_num((dxdx + dydy));
    double det = java::fr_num(((a->x * b->y) - (b->x * a->y)));
    double x = java::fr_num(((((p_point->x * dxdx) + (p_point->y * dxdy)) + (det * dy)) / denominator));
    double y = java::fr_num(((((p_point->x * dxdy) + (p_point->y * dydy)) - (det * dx)) / denominator));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

double FloatLine::segment_distance(geometry::planar::FloatPoint* p_point) {
    geometry::planar::FloatPoint* projection = java::narrow<geometry::planar::FloatPoint*>(this->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(p_point)));
    double result;
    if (projection->is_contained_in_box(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(this->b), java::fr_num(0.01))) {
        (java::fr_assign(result, p_point->distance(java::narrow<geometry::planar::FloatPoint*>(projection))));
    } else {
        (java::fr_assign(result, java::lang::Math::min(p_point->distance(java::narrow<geometry::planar::FloatPoint*>(this->a)), p_point->distance(java::narrow<geometry::planar::FloatPoint*>(this->b)))));
    }
    if (projection != this->a && projection != this->b)
        delete projection;
    return java::fr_num(result);
}

geometry::planar::FloatLine* FloatLine::segment_projection(geometry::planar::FloatLine* p_line_segment) {
    if ((java::fr_cmp(this->b->scalar_product(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a)), 0) < 0)) {
        return nullptr;
    }
    if ((java::fr_cmp(this->a->scalar_product(java::narrow<geometry::planar::FloatPoint*>(this->b), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b)), 0) < 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* projected_a = nullptr;
    if ((java::fr_cmp(this->a->scalar_product(java::narrow<geometry::planar::FloatPoint*>(this->b), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a)), 0) < 0)) {
        (java::fr_assign(projected_a, this->a));
    } else {
        (java::fr_assign(projected_a, this->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a))));
        if (((java::fr_cmp(java::lang::Math::abs(projected_a->x), geometry::planar::Limits::CRIT_INT) >= 0) || (java::fr_cmp(java::lang::Math::abs(projected_a->y), geometry::planar::Limits::CRIT_INT) >= 0))) {
            if (projected_a != this->a)
                delete projected_a;
            return nullptr;
        }
    }
    geometry::planar::FloatPoint* projected_b = nullptr;
    if ((java::fr_cmp(this->b->scalar_product(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b)), 0) < 0)) {
        (java::fr_assign(projected_b, this->b));
    } else {
        (java::fr_assign(projected_b, this->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b))));
    }
    if (((java::fr_cmp(java::lang::Math::abs(projected_b->x), geometry::planar::Limits::CRIT_INT) >= 0) || (java::fr_cmp(java::lang::Math::abs(projected_b->y), geometry::planar::Limits::CRIT_INT) >= 0))) {
        if (projected_b != this->a && projected_b != this->b)
            delete projected_b;
        if (projected_a != this->a && projected_a != this->b)
            delete projected_a;
        return nullptr;
    }
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(projected_a, projected_b));
}

geometry::planar::FloatLine* FloatLine::segment_projection_2(geometry::planar::FloatLine* p_line_segment) {
    if ((java::fr_cmp(p_line_segment->a->scalar_product(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b), java::narrow<geometry::planar::FloatPoint*>(this->b)), 0) <= 0)) {
        return nullptr;
    }
    if ((java::fr_cmp(p_line_segment->b->scalar_product(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a), java::narrow<geometry::planar::FloatPoint*>(this->a)), 0) <= 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* projected_a = nullptr;
    if ((java::fr_cmp(p_line_segment->a->scalar_product(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b), java::narrow<geometry::planar::FloatPoint*>(this->a)), 0) < 0)) {
        geometry::planar::FloatLine* curr_perpendicular_line = java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(p_line_segment->a, p_line_segment->b->turn_90_degree(java::fr_num(1), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a))));
        (java::fr_assign(projected_a, curr_perpendicular_line->intersection(java::narrow<geometry::planar::FloatLine*>(this))));
        delete curr_perpendicular_line->b;
        delete curr_perpendicular_line;
        if (((java::fr_eq(projected_a, nullptr) || (java::fr_cmp(java::lang::Math::abs(projected_a->x), geometry::planar::Limits::CRIT_INT) >= 0)) || (java::fr_cmp(java::lang::Math::abs(projected_a->y), geometry::planar::Limits::CRIT_INT) >= 0))) {
            delete projected_a;
            return nullptr;
        }
    } else {
        (java::fr_assign(projected_a, this->a));
    }
    geometry::planar::FloatPoint* projected_b = nullptr;
    if ((java::fr_cmp(p_line_segment->b->scalar_product(java::narrow<geometry::planar::FloatPoint*>(p_line_segment->a), java::narrow<geometry::planar::FloatPoint*>(this->b)), 0) < 0)) {
        geometry::planar::FloatLine* curr_perpendicular_line = java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(p_line_segment->b, p_line_segment->a->turn_90_degree(java::fr_num(1), java::narrow<geometry::planar::FloatPoint*>(p_line_segment->b))));
        (java::fr_assign(projected_b, curr_perpendicular_line->intersection(java::narrow<geometry::planar::FloatLine*>(this))));
        delete curr_perpendicular_line->b;
        delete curr_perpendicular_line;
        if (((java::fr_eq(projected_b, nullptr) || (java::fr_cmp(java::lang::Math::abs(projected_b->x), geometry::planar::Limits::CRIT_INT) >= 0)) || (java::fr_cmp(java::lang::Math::abs(projected_b->y), geometry::planar::Limits::CRIT_INT) >= 0))) {
            delete projected_b;
            if (projected_a != this->a)
                delete projected_a;
            return nullptr;
        }
    } else {
        (java::fr_assign(projected_b, this->b));
    }
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(projected_a, projected_b));
}

geometry::planar::FloatLine* FloatLine::shrink_segment(double p_offset) {
    double dx = java::fr_num((b->x - a->x));
    double dy = java::fr_num((b->y - a->y));
    if ((java::fr_eq(dx, 0) && java::fr_eq(dy, 0))) {
        return java::narrow<geometry::planar::FloatLine*>(this);
    }
    double length = java::fr_num(java::lang::Math::sqrt(((dx * dx) + (dy * dy))));
    double offset = java::fr_num(java::lang::Math::min(p_offset, (length / 2)));
    geometry::planar::FloatPoint* new_a = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((a->x + ((dx * offset) / length)), (a->y + ((dy * offset) / length))));
    double new_length = java::fr_num((length - offset));
    geometry::planar::FloatPoint* new_b = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((a->x + ((dx * new_length) / length)), (a->y + ((dy * new_length) / length))));
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(new_a, new_b));
}

geometry::planar::FloatPoint* FloatLine::nearest_segment_point(geometry::planar::FloatPoint* p_from_point) {
    geometry::planar::FloatPoint* projection = java::narrow<geometry::planar::FloatPoint*>(this->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
    if (projection->is_contained_in_box(java::narrow<geometry::planar::FloatPoint*>(this->a), java::narrow<geometry::planar::FloatPoint*>(this->b), java::fr_num(0.01))) {
        return java::narrow<geometry::planar::FloatPoint*>(projection);
    }
    if (projection != this->a && projection != this->b)
        delete projection;
    geometry::planar::FloatPoint* result = nullptr;
    if ((java::fr_cmp(p_from_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(this->a)), p_from_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(this->b))) <= 0)) {
        (java::fr_assign(result, this->a));
    } else {
        (java::fr_assign(result, this->b));
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

java::Array<geometry::planar::FloatLine*> FloatLine::divide_segment_into_sections(int32_t p_count) {
    if (java::fr_eq(p_count, 0)) {
        return java::Array<geometry::planar::FloatLine*>(0);
    }
    if (java::fr_eq(p_count, 1)) {
        java::Array<geometry::planar::FloatLine*> result = java::Array<geometry::planar::FloatLine*>(1);
        (java::fr_assign(result[0], this));
        return result;
    }
    double line_length = java::fr_num(this->b->distance(java::narrow<geometry::planar::FloatPoint*>(this->a)));
    java::Array<geometry::planar::FloatLine*> result = java::Array<geometry::planar::FloatLine*>(p_count);
    double section_length = java::fr_num((line_length / p_count));
    double dx = java::fr_num((b->x - a->x));
    double dy = java::fr_num((b->y - a->y));
    geometry::planar::FloatPoint* curr_a = java::narrow<geometry::planar::FloatPoint*>(this->a);
    for (int32_t i = 0; (java::fr_cmp(i, p_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_b = nullptr;
        if (java::fr_eq(i, (p_count - 1))) {
            (java::fr_assign(curr_b, this->b));
        } else {
            double curr_b_dist = java::fr_num(((i + 1) * section_length));
            double curr_b_x = java::fr_num((a->x + ((dx * curr_b_dist) / line_length)));
            double curr_b_y = java::fr_num((a->y + ((dy * curr_b_dist) / line_length)));
            (java::fr_assign(curr_b, new geometry::planar::FloatPoint(curr_b_x, curr_b_y)));
        }
        (java::fr_assign(result[i], new geometry::planar::FloatLine(curr_a, curr_b)));
        (java::fr_assign(curr_a, curr_b));
    }
    return result;
}
}}
