#include "geometry/planar/LineSegment.h"
#include "geometry/planar/fr_package.h"
#include "datastructures/Signum.h"
#include "datastructures/Signum.h"
#include <vector>

namespace geometry { namespace planar {
LineSegment::LineSegment(geometry::planar::Line* p_start_line, geometry::planar::Line* p_middle_line, geometry::planar::Line* p_end_line) {
    this->precalculated_start_point = nullptr;
    this->precalculated_end_point = nullptr;
    (java::fr_assign(this->start, p_start_line));
    (java::fr_assign(this->middle, p_middle_line));
    (java::fr_assign(this->end, p_end_line));
}

LineSegment::LineSegment(geometry::planar::Polyline* p_polyline, int32_t p_no) {
    this->precalculated_start_point = nullptr;
    this->precalculated_end_point = nullptr;
    if (((java::fr_cmp(p_no, 0) <= 0) || (java::fr_cmp(p_no, (p_polyline->arr.length - 1)) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x53\x65\x67\x6d\x65\x6e\x74\x20\x66\x72\x6f\x6d\x20\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 44));
        (java::fr_assign(this->start, nullptr));
        (java::fr_assign(this->middle, nullptr));
        (java::fr_assign(this->end, nullptr));
        return;
    }
    (java::fr_assign(this->start, p_polyline->arr[(p_no - 1)]));
    (java::fr_assign(this->middle, p_polyline->arr[p_no]));
    (java::fr_assign(this->end, p_polyline->arr[(p_no + 1)]));
}

LineSegment::LineSegment(geometry::planar::PolylineShape* p_shape, int32_t p_no) {
    this->precalculated_start_point = nullptr;
    this->precalculated_end_point = nullptr;
    int32_t line_count = java::fr_num(p_shape->border_line_count());
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, line_count) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x53\x65\x67\x6d\x65\x6e\x74\x20\x66\x72\x6f\x6d\x20\x54\x69\x6c\x65\x53\x68\x61\x70\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 45));
        (java::fr_assign(this->start, nullptr));
        (java::fr_assign(this->middle, nullptr));
        (java::fr_assign(this->end, nullptr));
        return;
    }
    if (java::fr_eq(p_no, 0)) {
        (java::fr_assign(this->start, p_shape->border_line(java::fr_num((line_count - 1)))));
    } else {
        (java::fr_assign(this->start, p_shape->border_line(java::fr_num((p_no - 1)))));
    }
    (java::fr_assign(this->middle, p_shape->border_line(java::fr_num(p_no))));
    if (java::fr_eq(p_no, (line_count - 1))) {
        (java::fr_assign(this->end, p_shape->border_line(java::fr_num(0))));
    } else {
        (java::fr_assign(this->end, p_shape->border_line(java::fr_num((p_no + 1)))));
    }
}

LineSegment::LineSegment() {
    this->precalculated_start_point = nullptr;
    this->precalculated_end_point = nullptr;
}

geometry::planar::Point* LineSegment::start_point() {
    if (java::fr_eq(this->precalculated_start_point, nullptr)) {
        (java::fr_assign(this->precalculated_start_point, middle->intersection(java::narrow<geometry::planar::Line*>(this->start))));
    }
    return java::narrow<geometry::planar::Point*>(this->precalculated_start_point);
}

geometry::planar::Point* LineSegment::end_point() {
    if (java::fr_eq(this->precalculated_end_point, nullptr)) {
        (java::fr_assign(this->precalculated_end_point, middle->intersection(java::narrow<geometry::planar::Line*>(this->end))));
    }
    return java::narrow<geometry::planar::Point*>(this->precalculated_end_point);
}

geometry::planar::FloatPoint* LineSegment::start_point_approx() {
    geometry::planar::FloatPoint* result = nullptr;
    if ((!java::fr_eq(this->precalculated_start_point, nullptr))) {
        (java::fr_assign(result, precalculated_start_point->to_float()));
    } else {
        (java::fr_assign(result, this->start->intersection_approx(java::narrow<geometry::planar::Line*>(this->middle))));
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

geometry::planar::FloatPoint* LineSegment::end_point_approx() {
    geometry::planar::FloatPoint* result = nullptr;
    if ((!java::fr_eq(this->precalculated_end_point, nullptr))) {
        (java::fr_assign(result, precalculated_end_point->to_float()));
    } else {
        (java::fr_assign(result, this->end->intersection_approx(java::narrow<geometry::planar::Line*>(this->middle))));
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

geometry::planar::Line* LineSegment::get_line() {
    return java::narrow<geometry::planar::Line*>(this->middle);
}

geometry::planar::Line* LineSegment::get_start_closing_line() {
    return java::narrow<geometry::planar::Line*>(this->start);
}

geometry::planar::Line* LineSegment::get_end_closing_line() {
    return java::narrow<geometry::planar::Line*>(this->end);
}

geometry::planar::LineSegment* LineSegment::opposite() {
    return java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(end->opposite(), middle->opposite(), start->opposite()));
}

geometry::planar::Polyline* LineSegment::to_polyline() {
    java::Array<geometry::planar::Line*> lines = java::Array<geometry::planar::Line*>(3);
    (java::fr_assign(lines[0], this->start));
    (java::fr_assign(lines[1], this->middle));
    (java::fr_assign(lines[2], this->end));
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(lines));
}

geometry::planar::Simplex* LineSegment::to_simplex() {
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(4);
    if (java::fr_eq(this->end_point()->side_of(java::narrow<geometry::planar::Line*>(this->start)), geometry::planar::Side::ON_THE_RIGHT)) {
        (java::fr_assign(line_arr[0], this->start->opposite()));
    } else {
        (java::fr_assign(line_arr[0], this->start));
    }
    (java::fr_assign(line_arr[1], this->middle));
    (java::fr_assign(line_arr[2], this->middle->opposite()));
    if (java::fr_eq(this->start_point()->side_of(java::narrow<geometry::planar::Line*>(this->end)), geometry::planar::Side::ON_THE_RIGHT)) {
        (java::fr_assign(line_arr[3], this->end->opposite()));
    } else {
        (java::fr_assign(line_arr[3], this->end));
    }
    geometry::planar::Simplex* result = java::narrow<geometry::planar::Simplex*>(geometry::planar::Simplex::get_instance(line_arr));
    return java::narrow<geometry::planar::Simplex*>(result);
}

bool LineSegment::contains(geometry::planar::Point* p_point) {
    if (!(java::narrow<geometry::planar::IntPoint*>(p_point) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x53\x65\x67\x6d\x65\x6e\x74\x73\x2e\x63\x6f\x6e\x74\x61\x69\x6e\x73\x20\x63\x75\x72\x72\x65\x6e\x74\x6c\x79\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x74\x20\x66\x6f\x72\x20\x49\x6e\x74\x50\x6f\x69\x6e\x74\x73", 62));
        return java::fr_num(false);
    }
    if ((!java::fr_eq(middle->side_of(p_point), geometry::planar::Side::COLLINEAR))) {
        return java::fr_num(false);
    }
    geometry::planar::Direction* perpendicular_direction = java::narrow<geometry::planar::Direction*>(middle->direction()->turn_45_degree(java::fr_num(2)));
    geometry::planar::Line* perpendicular_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_point, perpendicular_direction));
    geometry::planar::Side* start_point_side = java::narrow<geometry::planar::Side*>(perpendicular_line->side_of(this->start_point()));
    geometry::planar::Side* end_point_side = java::narrow<geometry::planar::Side*>(perpendicular_line->side_of(this->end_point()));
    delete perpendicular_line->b;
    delete perpendicular_line;
    if (perpendicular_direction != middle->direction())
        delete perpendicular_direction;
    if ((((!java::fr_eq(start_point_side, geometry::planar::Side::COLLINEAR)) && (!java::fr_eq(end_point_side, geometry::planar::Side::COLLINEAR))) && java::fr_eq(start_point_side, end_point_side))) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::IntBox* LineSegment::bounding_box() {
    geometry::planar::FloatPoint* start_corner = java::narrow<geometry::planar::FloatPoint*>(middle->intersection_approx(java::narrow<geometry::planar::Line*>(this->start)));
    geometry::planar::FloatPoint* end_corner = java::narrow<geometry::planar::FloatPoint*>(middle->intersection_approx(java::narrow<geometry::planar::Line*>(this->end)));
    double llx = java::fr_num(java::lang::Math::min(start_corner->x, end_corner->x));
    double lly = java::fr_num(java::lang::Math::min(start_corner->y, end_corner->y));
    double urx = java::fr_num(java::lang::Math::max(start_corner->x, end_corner->x));
    double ury = java::fr_num(java::lang::Math::max(start_corner->y, end_corner->y));
    delete start_corner;
    delete end_corner;
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::floor(lly))));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::ceil(urx)), static_cast<int32_t>(java::lang::Math::ceil(ury))));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(lower_left, upper_right));
}

geometry::planar::IntOctagon* LineSegment::bounding_octagon() {
    geometry::planar::FloatPoint* start_corner = java::narrow<geometry::planar::FloatPoint*>(middle->intersection_approx(java::narrow<geometry::planar::Line*>(this->start)));
    geometry::planar::FloatPoint* end_corner = java::narrow<geometry::planar::FloatPoint*>(middle->intersection_approx(java::narrow<geometry::planar::Line*>(this->end)));
    double lx = java::fr_num(java::lang::Math::floor(java::lang::Math::min(start_corner->x, end_corner->x)));
    double ly = java::fr_num(java::lang::Math::floor(java::lang::Math::min(start_corner->y, end_corner->y)));
    double rx = java::fr_num(java::lang::Math::ceil(java::lang::Math::max(start_corner->x, end_corner->x)));
    double uy = java::fr_num(java::lang::Math::ceil(java::lang::Math::max(start_corner->y, end_corner->y)));
    double start_x_minus_y = java::fr_num((start_corner->x - start_corner->y));
    double end_x_minus_y = java::fr_num((end_corner->x - end_corner->y));
    double ulx = java::fr_num(java::lang::Math::floor(java::lang::Math::min(start_x_minus_y, end_x_minus_y)));
    double lrx = java::fr_num(java::lang::Math::ceil(java::lang::Math::max(start_x_minus_y, end_x_minus_y)));
    double start_x_plus_y = java::fr_num((start_corner->x + start_corner->y));
    double end_x_plus_y = java::fr_num((end_corner->x + end_corner->y));
    double llx = java::fr_num(java::lang::Math::floor(java::lang::Math::min(start_x_plus_y, end_x_plus_y)));
    double urx = java::fr_num(java::lang::Math::ceil(java::lang::Math::max(start_x_plus_y, end_x_plus_y)));
    delete start_corner;
    delete end_corner;
    geometry::planar::IntOctagon result(static_cast<int32_t>(lx), static_cast<int32_t>(ly), static_cast<int32_t>(rx), static_cast<int32_t>(uy), static_cast<int32_t>(ulx), static_cast<int32_t>(lrx), static_cast<int32_t>(llx), static_cast<int32_t>(urx));
    return result.normalize();
}

geometry::planar::LineSegment* LineSegment::change_length_approx(double p_new_length) {
    geometry::planar::FloatPoint* start_point = this->start_point_approx();
    geometry::planar::FloatPoint* end_point = this->end_point_approx();
    geometry::planar::FloatPoint* new_end_point = java::narrow<geometry::planar::FloatPoint*>(start_point->change_length(java::narrow<geometry::planar::FloatPoint*>(end_point), java::fr_num(p_new_length)));
    geometry::planar::Direction* perpendicular_direction = java::narrow<geometry::planar::Direction*>(this->middle->direction()->turn_45_degree(java::fr_num(2)));
    geometry::planar::Line* new_end_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(new_end_point->round(), perpendicular_direction));
    if (new_end_point != end_point)
        delete new_end_point;
    delete start_point;
    delete end_point;
    geometry::planar::LineSegment* result = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this->start, this->middle, new_end_line));
    return java::narrow<geometry::planar::LineSegment*>(result);
}

java::Array<geometry::planar::Line*> LineSegment::intersection(geometry::planar::LineSegment* p_other) {
    geometry::planar::IntBox* this_box = this->bounding_box();
    geometry::planar::IntBox* other_box = p_other->bounding_box();
    bool boxes_meet = this_box->intersects(other_box);
    for (geometry::planar::IntBox* box : {this_box, other_box}) {
        delete box->ll;
        delete box->ur;
        delete box;
    }
    if (!boxes_meet) {
        return java::Array<geometry::planar::Line*>(0);
    }
    geometry::planar::Side* start_point_side = java::narrow<geometry::planar::Side*>(this->start_point()->side_of(java::narrow<geometry::planar::Line*>(p_other->middle)));
    geometry::planar::Side* end_point_side = java::narrow<geometry::planar::Side*>(this->end_point()->side_of(java::narrow<geometry::planar::Line*>(p_other->middle)));
    if ((java::fr_eq(start_point_side, geometry::planar::Side::COLLINEAR) && java::fr_eq(end_point_side, geometry::planar::Side::COLLINEAR))) {
        geometry::planar::LineSegment* this_sorted = java::narrow<geometry::planar::LineSegment*>(this->sort_endpoints_in_x_y());
        geometry::planar::LineSegment* other_sorted = java::narrow<geometry::planar::LineSegment*>(p_other->sort_endpoints_in_x_y());
        geometry::planar::LineSegment* left_line = nullptr;
        geometry::planar::LineSegment* right_line = nullptr;
        if ((java::fr_cmp(this_sorted->start_point()->compare_x_y(java::narrow<geometry::planar::Point*>(other_sorted->start_point())), 0) <= 0)) {
            (java::fr_assign(left_line, this_sorted));
            (java::fr_assign(right_line, other_sorted));
        } else {
            (java::fr_assign(left_line, other_sorted));
            (java::fr_assign(right_line, this_sorted));
        }
        int32_t cmp = java::fr_num(left_line->end_point()->compare_x_y(java::narrow<geometry::planar::Point*>(right_line->start_point())));
        if ((java::fr_cmp(cmp, 0) < 0)) {
            return java::Array<geometry::planar::Line*>(0);
        }
        if (java::fr_eq(cmp, 0)) {
            java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(1);
            (java::fr_assign(result[0], left_line->end));
            return result;
        }
        java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(2);
        (java::fr_assign(result[0], right_line->start));
        if ((java::fr_cmp(right_line->end_point()->compare_x_y(java::narrow<geometry::planar::Point*>(left_line->end_point())), 0) >= 0)) {
            (java::fr_assign(result[1], left_line->end));
        } else {
            (java::fr_assign(result[1], right_line->end));
        }
        return result;
    }
    if ((java::fr_eq(start_point_side, end_point_side) || java::fr_eq(p_other->start_point()->side_of(java::narrow<geometry::planar::Line*>(this->middle)), p_other->end_point()->side_of(java::narrow<geometry::planar::Line*>(this->middle))))) {
        return java::Array<geometry::planar::Line*>(0);
    }
    java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(1);
    (java::fr_assign(result[0], p_other->middle));
    return result;
}

bool LineSegment::intersects(geometry::planar::LineSegment* p_other) {
    java::Array<geometry::planar::Line*> intersections = this->intersection(java::narrow<geometry::planar::LineSegment*>(p_other));
    return java::fr_num((java::fr_cmp(intersections.length, 0) > 0));
}

bool LineSegment::overlaps(geometry::planar::LineSegment* p_other) {
    java::Array<geometry::planar::Line*> intersections = this->intersection(java::narrow<geometry::planar::LineSegment*>(p_other));
    return java::fr_num((java::fr_cmp(intersections.length, 1) > 0));
}

java::Array<geometry::planar::IntPoint*> LineSegment::stair_approximation(double p_width, bool p_to_the_right) {
    geometry::planar::IntPoint* start_point = java::narrow<geometry::planar::IntPoint*>(this->start_point()->to_float()->round());
    geometry::planar::IntPoint* end_point = java::narrow<geometry::planar::IntPoint*>(this->end_point()->to_float()->round());
    if (start_point->equals(end_point)) {
        return java::Array<geometry::planar::IntPoint*>(0);
    }
    if ((java::fr_eq(start_point->x, end_point->x) || java::fr_eq(start_point->y, end_point->y))) {
        java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(2);
        (java::fr_assign(result[0], start_point));
        (java::fr_assign(result[1], end_point));
        return result;
    }
    int32_t dx = java::fr_num((end_point->x - start_point->x));
    int32_t dy = java::fr_num((end_point->y - start_point->y));
    int32_t abs_dx = java::fr_num(java::lang::Math::abs(dx));
    int32_t abs_dy = java::fr_num(java::lang::Math::abs(dy));
    bool function_of_x = java::fr_num((java::fr_cmp(abs_dx, abs_dy) >= 0));
    int32_t stair_width;
    int32_t stair_count;
    if (function_of_x) {
        (java::fr_assign(stair_width, static_cast<int32_t>(java::lang::Math::round(((p_width * static_cast<double>(abs_dx)) / static_cast<double>(abs_dy))))));
        (java::fr_assign(stair_count, (((abs_dx - 1) / stair_width) + 1)));
        if ((java::fr_cmp(end_point->x, start_point->x) < 0)) {
            (java::fr_assign(stair_width, -stair_width));
        }
    } else {
        (java::fr_assign(stair_width, static_cast<int32_t>(java::lang::Math::round(((p_width * static_cast<double>(abs_dy)) / static_cast<double>(abs_dx))))));
        (java::fr_assign(stair_count, (((abs_dy - 1) / stair_width) + 1)));
        if ((java::fr_cmp(end_point->y, start_point->y) < 0)) {
            (java::fr_assign(stair_width, -stair_width));
        }
    }
    java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(((2 * stair_count) + 1));
    (java::fr_assign(result[0], start_point));
    double det = java::fr_num((static_cast<double>(dx) * static_cast<double>(dy)));
    bool change_x_first = java::fr_num(((p_to_the_right && (java::fr_cmp(det, 0) > 0)) || (!p_to_the_right && (java::fr_cmp(det, 0) < 0))));
    int32_t curr_index = java::fr_num(0);
    int32_t prev_line_point_x = java::fr_num(start_point->x);
    int32_t prev_line_point_y = java::fr_num(start_point->y);
    for (int32_t i = 1; (java::fr_cmp(i, stair_count) < 0); ++i) {
        int32_t curr_line_point_x;
        int32_t curr_line_point_y;
        if (function_of_x) {
            (java::fr_assign(curr_line_point_x, (start_point->x + (i * stair_width))));
            (java::fr_assign(curr_line_point_y, static_cast<int32_t>(java::lang::Math::round(this->get_line()->function_value_approx(java::fr_num(curr_line_point_x))))));
        } else {
            (java::fr_assign(curr_line_point_y, (start_point->y + (i * stair_width))));
            (java::fr_assign(curr_line_point_x, static_cast<int32_t>(java::lang::Math::round(this->get_line()->function_in_y_value_approx(java::fr_num(curr_line_point_y))))));
        }
        ++curr_index;
        if (change_x_first) {
            (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(curr_line_point_x, prev_line_point_y)));
        } else {
            (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(prev_line_point_x, curr_line_point_y)));
        }
        ++curr_index;
        (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(curr_line_point_x, curr_line_point_y)));
        (java::fr_assign(prev_line_point_x, curr_line_point_x));
        (java::fr_assign(prev_line_point_y, curr_line_point_y));
    }
    ++curr_index;
    if (change_x_first) {
        (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(end_point->x, prev_line_point_y)));
    } else {
        (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(prev_line_point_x, end_point->y)));
    }
    ++curr_index;
    (java::fr_assign(result[curr_index], end_point));
    return result;
}

java::Array<geometry::planar::IntPoint*> LineSegment::stair_approximation_45(double p_width, bool p_to_the_right) {
    geometry::planar::IntPoint* start_point = java::narrow<geometry::planar::IntPoint*>(this->start_point()->to_float()->round());
    geometry::planar::IntPoint* end_point = java::narrow<geometry::planar::IntPoint*>(this->end_point()->to_float()->round());
    if (start_point->equals(end_point)) {
        return java::Array<geometry::planar::IntPoint*>(0);
    }
    geometry::planar::IntVector* delta = java::narrow<geometry::planar::IntVector*>(end_point->difference_by(start_point));
    if (delta->is_multiple_of_45_degree()) {
        java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(2);
        (java::fr_assign(result[0], start_point));
        (java::fr_assign(result[1], end_point));
        return result;
    }
    geometry::planar::IntVector* abs_delta = java::narrow<geometry::planar::IntVector*>(new geometry::planar::IntVector(java::lang::Math::abs(delta->x), java::lang::Math::abs(delta->y)));
    bool function_of_x = java::fr_num((java::fr_cmp(abs_delta->x, abs_delta->y) >= 0));
    double det = java::fr_num((static_cast<double>(delta->x) * static_cast<double>(delta->y)));
    int32_t stair_width;
    int32_t stair_count;
    if (function_of_x) {
        (java::fr_assign(stair_width, static_cast<int32_t>(java::lang::Math::round(((p_width * static_cast<double>(abs_delta->x)) / static_cast<double>(abs_delta->y))))));
        (java::fr_assign(stair_count, (((abs_delta->x - 1) / stair_width) + 1)));
        if ((java::fr_cmp(end_point->x, start_point->x) < 0)) {
            (java::fr_assign(stair_width, -stair_width));
        }
    } else {
        (java::fr_assign(stair_width, static_cast<int32_t>(java::lang::Math::round(((p_width * static_cast<double>(abs_delta->y)) / static_cast<double>(abs_delta->x))))));
        (java::fr_assign(stair_count, (((abs_delta->y - 1) / stair_width) + 1)));
        if ((java::fr_cmp(end_point->y, start_point->y) < 0)) {
            (java::fr_assign(stair_width, -stair_width));
        }
    }
    java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(((2 * stair_count) + 1));
    (java::fr_assign(result[0], start_point));
    geometry::planar::IntPoint* prev_line_point = java::narrow<geometry::planar::IntPoint*>(start_point);
    int32_t curr_index = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, stair_count) <= 0); ++i) {
        geometry::planar::IntPoint* curr_line_point = nullptr;
        int32_t curr_x;
        int32_t curr_y;
        if (java::fr_eq(i, stair_count)) {
            (java::fr_assign(curr_line_point, end_point));
        } else {
            if (function_of_x) {
                (java::fr_assign(curr_x, (start_point->x + (i * stair_width))));
                (java::fr_assign(curr_y, static_cast<int32_t>(java::lang::Math::round(this->get_line()->function_value_approx(java::fr_num(curr_x))))));
            } else {
                (java::fr_assign(curr_y, (start_point->y + (i * stair_width))));
                (java::fr_assign(curr_x, static_cast<int32_t>(java::lang::Math::round(this->get_line()->function_value_approx(java::fr_num(curr_y))))));
            }
            (java::fr_assign(curr_line_point, new geometry::planar::IntPoint(curr_x, curr_y)));
        }
        if (function_of_x) {
            bool diagonal_first = java::fr_num(((p_to_the_right && (java::fr_cmp(det, 0) < 0)) || (!p_to_the_right && (java::fr_cmp(det, 0) > 0))));
            if (diagonal_first) {
                (java::fr_assign(curr_x, (prev_line_point->x + (datastructures::Signum::as_int(java::fr_num(stair_width)) * java::lang::Math::abs((curr_line_point->y - prev_line_point->y))))));
                (java::fr_assign(curr_y, curr_line_point->y));
            } else {
                (java::fr_assign(curr_x, (curr_line_point->x - (datastructures::Signum::as_int(java::fr_num(stair_width)) * java::lang::Math::abs((curr_line_point->y - prev_line_point->y))))));
                (java::fr_assign(curr_y, prev_line_point->y));
            }
        } else {
            bool diagonal_first = java::fr_num(((p_to_the_right && (java::fr_cmp(det, 0) > 0)) || (!p_to_the_right && (java::fr_cmp(det, 0) < 0))));
            if (diagonal_first) {
                (java::fr_assign(curr_x, curr_line_point->x));
                (java::fr_assign(curr_y, (prev_line_point->y + (datastructures::Signum::as_int(java::fr_num(stair_width)) * java::lang::Math::abs((curr_line_point->x - prev_line_point->x))))));
            } else {
                (java::fr_assign(curr_x, prev_line_point->x));
                (java::fr_assign(curr_y, (curr_line_point->y - (datastructures::Signum::as_int(java::fr_num(stair_width)) * java::lang::Math::abs((curr_line_point->x - prev_line_point->x))))));
            }
        }
        ++curr_index;
        (java::fr_assign(result[curr_index], new geometry::planar::IntPoint(curr_x, curr_y)));
        ++curr_index;
        (java::fr_assign(result[curr_index], curr_line_point));
        (java::fr_assign(prev_line_point, curr_line_point));
    }
    return result;
}

java::Array<int32_t> LineSegment::border_intersections(geometry::planar::TileShape* p_shape) {
    java::Array<int32_t> empty_result = java::Array<int32_t>(0);
    {
        geometry::planar::IntBox* segment_box = this->bounding_box();
        geometry::planar::IntBox* shape_box = p_shape->bounding_box();
        bool disjoint = !segment_box->intersects(shape_box);
        delete segment_box->ll;
        delete segment_box->ur;
        delete segment_box;
        if (java::narrow<geometry::planar::IntOctagon*>(p_shape) != nullptr) {
            delete shape_box->ll;
            delete shape_box->ur;
            delete shape_box;
        }
        if (disjoint) {
            return empty_result;
        }
    }
    // IntBox and IntOctagon return fresh border lines; Line::intersection
    // always returns a fresh point.
    struct Scratch {
        bool owns_lines;
        std::vector<geometry::planar::Line*> lines;
        std::vector<geometry::planar::Point*> points;
        ~Scratch()
        {
            for (geometry::planar::Point* p : points)
                delete p;
            if (owns_lines) {
                for (geometry::planar::Line* l : lines) {
                    delete l->a;
                    delete l->b;
                    delete l->dir;
                    delete l;
                }
            }
        }
    } scratch{java::narrow<geometry::planar::RegularTileShape*>(p_shape) != nullptr, {}, {}};
    auto border_line = [&](int32_t p_no) {
        geometry::planar::Line* line = p_shape->border_line(p_no);
        scratch.lines.push_back(line);
        return line;
    };
    geometry::planar::IntBox* shape_as_box = java::narrow<geometry::planar::IntBox*>(p_shape);
    auto shape_corner = [&](int32_t p_no) {
        geometry::planar::Point* corner = p_shape->corner(p_no);
        if (scratch.owns_lines && (shape_as_box == nullptr || (corner != shape_as_box->ll && corner != shape_as_box->ur)))
            scratch.points.push_back(corner);
        return corner;
    };
    int32_t edge_count = java::fr_num(p_shape->border_line_count());
    geometry::planar::Line* prev_line = java::narrow<geometry::planar::Line*>(border_line(java::fr_num((edge_count - 1))));
    geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(border_line(java::fr_num(0)));
    java::Array<int32_t> result = java::Array<int32_t>(2);
    java::Array<geometry::planar::Point*> intersection = java::Array<geometry::planar::Point*>(2);
    int32_t intersection_count = java::fr_num(0);
    geometry::planar::Point* line_start = java::narrow<geometry::planar::Point*>(this->start_point());
    geometry::planar::Point* line_end = java::narrow<geometry::planar::Point*>(this->end_point());
    for (int32_t edge_line_no = 0; (java::fr_cmp(edge_line_no, edge_count) < 0); ++edge_line_no) {
        geometry::planar::Line* next_line = nullptr;
        if (java::fr_eq(edge_line_no, (edge_count - 1))) {
            (java::fr_assign(next_line, border_line(java::fr_num(0))));
        } else {
            (java::fr_assign(next_line, border_line(java::fr_num((edge_line_no + 1)))));
        }
        geometry::planar::Side* start_point_side = java::narrow<geometry::planar::Side*>(curr_line->side_of(line_start));
        geometry::planar::Side* end_point_side = java::narrow<geometry::planar::Side*>(curr_line->side_of(line_end));
        if ((java::fr_eq(start_point_side, geometry::planar::Side::ON_THE_LEFT) && java::fr_eq(end_point_side, geometry::planar::Side::ON_THE_LEFT))) {
            return empty_result;
        }
        if (java::fr_eq(start_point_side, geometry::planar::Side::COLLINEAR)) {
            if ((!java::fr_eq(end_point_side, geometry::planar::Side::ON_THE_RIGHT))) {
                return empty_result;
            }
        }
        if (java::fr_eq(end_point_side, geometry::planar::Side::COLLINEAR)) {
            if ((!java::fr_eq(start_point_side, geometry::planar::Side::ON_THE_RIGHT))) {
                return empty_result;
            }
        }
        if (((!java::fr_eq(start_point_side, geometry::planar::Side::ON_THE_RIGHT)) || (!java::fr_eq(end_point_side, geometry::planar::Side::ON_THE_RIGHT)))) {
            geometry::planar::Point* is = java::narrow<geometry::planar::Point*>(this->middle->intersection(java::narrow<geometry::planar::Line*>(curr_line)));
            scratch.points.push_back(is);
            geometry::planar::Side* prev_line_side_of_is = java::narrow<geometry::planar::Side*>(prev_line->side_of(is));
            geometry::planar::Side* next_line_side_of_is = java::narrow<geometry::planar::Side*>(next_line->side_of(is));
            if (((!java::fr_eq(prev_line_side_of_is, geometry::planar::Side::ON_THE_LEFT)) && (!java::fr_eq(next_line_side_of_is, geometry::planar::Side::ON_THE_LEFT)))) {
                if (java::fr_eq(prev_line_side_of_is, geometry::planar::Side::COLLINEAR)) {
                    geometry::planar::Point* prev_prev_corner = nullptr;
                    if (java::fr_eq(edge_line_no, 0)) {
                        (java::fr_assign(prev_prev_corner, shape_corner(java::fr_num((edge_count - 1)))));
                    } else {
                        (java::fr_assign(prev_prev_corner, shape_corner(java::fr_num((edge_line_no - 1)))));
                    }
                    geometry::planar::Point* next_corner = nullptr;
                    if (java::fr_eq(edge_line_no, (edge_count - 1))) {
                        (java::fr_assign(next_corner, shape_corner(java::fr_num(0))));
                    } else {
                        (java::fr_assign(next_corner, shape_corner(java::fr_num((edge_line_no + 1)))));
                    }
                    geometry::planar::Side* prev_prev_corner_side = java::narrow<geometry::planar::Side*>(this->middle->side_of(prev_prev_corner));
                    geometry::planar::Side* next_corner_side = java::narrow<geometry::planar::Side*>(this->middle->side_of(next_corner));
                    if (((java::fr_eq(prev_prev_corner_side, geometry::planar::Side::COLLINEAR) || java::fr_eq(next_corner_side, geometry::planar::Side::COLLINEAR)) || java::fr_eq(prev_prev_corner_side, next_corner_side))) {
                        return empty_result;
                    }
                }
                if (java::fr_eq(next_line_side_of_is, geometry::planar::Side::COLLINEAR)) {
                    geometry::planar::Point* prev_corner = java::narrow<geometry::planar::Point*>(shape_corner(java::fr_num(edge_line_no)));
                    geometry::planar::Point* next_next_corner = nullptr;
                    if (java::fr_eq(edge_line_no, (edge_count - 2))) {
                        (java::fr_assign(next_next_corner, shape_corner(java::fr_num(0))));
                    } else                     if (java::fr_eq(edge_line_no, (edge_count - 1))) {
                        (java::fr_assign(next_next_corner, shape_corner(java::fr_num(1))));
                    } else {
                        (java::fr_assign(next_next_corner, shape_corner(java::fr_num((edge_line_no + 2)))));
                    }
                    geometry::planar::Side* prev_corner_side = java::narrow<geometry::planar::Side*>(this->middle->side_of(prev_corner));
                    geometry::planar::Side* next_next_corner_side = java::narrow<geometry::planar::Side*>(this->middle->side_of(next_next_corner));
                    if (((java::fr_eq(prev_corner_side, geometry::planar::Side::COLLINEAR) || java::fr_eq(next_next_corner_side, geometry::planar::Side::COLLINEAR)) || java::fr_eq(prev_corner_side, next_next_corner_side))) {
                        return empty_result;
                    }
                }
                bool intersection_already_handeled = java::fr_num(false);
                for (int32_t i = 0; (java::fr_cmp(i, intersection_count) < 0); ++i) {
                    if (is->equals(intersection[i])) {
                        (java::fr_assign(intersection_already_handeled, true));
                        break;
                    }
                }
                if (!intersection_already_handeled) {
                    if ((java::fr_cmp(intersection_count, result.length) < 0)) {
                        (java::fr_assign(result[intersection_count], edge_line_no));
                        (java::fr_assign(intersection[intersection_count], is));
                        ++intersection_count;
                    } else {
                        java::lang::System::out.println(QString::fromUtf8("\x62\x6f\x72\x64\x65\x72\x5f\x69\x6e\x74\x65\x72\x73\x65\x63\x74\x69\x6f\x6e\x73\x3a\x20\x69\x6e\x74\x65\x72\x73\x65\x63\x74\x69\x6f\x6e\x5f\x63\x6f\x75\x6e\x74\x20\x74\x6f\x20\x62\x69\x67\x21", 48));
                    }
                }
            }
        }
        (java::fr_assign(prev_line, curr_line));
        (java::fr_assign(curr_line, next_line));
    }
    if (java::fr_eq(intersection_count, 0)) {
        return empty_result;
    }
    if (java::fr_eq(intersection_count, 2)) {
        geometry::planar::FloatPoint* is0 = java::narrow<geometry::planar::FloatPoint*>(intersection[0]->to_float());
        geometry::planar::FloatPoint* is1 = java::narrow<geometry::planar::FloatPoint*>(intersection[1]->to_float());
        geometry::planar::FloatPoint* curr_start = java::narrow<geometry::planar::FloatPoint*>(line_start->to_float());
        if ((java::fr_cmp(curr_start->distance_square(java::narrow<geometry::planar::FloatPoint*>(is1)), curr_start->distance_square(java::narrow<geometry::planar::FloatPoint*>(is0))) < 0)) {
            int32_t tmp = java::fr_num(result[0]);
            (java::fr_assign(result[0], result[1]));
            (java::fr_assign(result[1], tmp));
        }
        delete is0;
        delete is1;
        delete curr_start;
        return result;
    }
    if ((!java::fr_eq(intersection_count, 1))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x69\x6e\x65\x53\x65\x67\x6d\x65\x6e\x74\x2e\x62\x6f\x72\x64\x65\x72\x5f\x69\x6e\x74\x65\x72\x73\x65\x63\x74\x69\x6f\x6e\x73\x3a\x20\x69\x6e\x74\x65\x72\x73\x65\x63\x74\x69\x6f\x6e\x5f\x63\x6f\x75\x6e\x74\x20\x31\x20\x65\x78\x70\x65\x63\x74\x65\x64", 63));
    }
    java::Array<int32_t> normalised_result = java::Array<int32_t>(1);
    (java::fr_assign(normalised_result[0], result[0]));
    return normalised_result;
}

geometry::planar::LineSegment* LineSegment::sort_endpoints_in_x_y() {
    bool swap_endlines = java::fr_num((java::fr_cmp(this->start_point()->compare_x_y(java::narrow<geometry::planar::Point*>(this->end_point())), 0) > 0));
    geometry::planar::LineSegment* result = nullptr;
    if (swap_endlines) {
        (java::fr_assign(result, new geometry::planar::LineSegment(this->end, this->middle, this->start)));
        (java::fr_assign(result->precalculated_start_point, this->precalculated_end_point));
        (java::fr_assign(result->precalculated_end_point, this->precalculated_start_point));
    } else {
        (java::fr_assign(result, this));
    }
    return java::narrow<geometry::planar::LineSegment*>(result);
}
}}
