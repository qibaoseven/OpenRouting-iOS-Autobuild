#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
java::Array<geometry::planar::Point*> PolylineShape::bounded_corners() {
    int32_t corner_count = java::fr_num(this->border_line_count());
    java::util::Collection<geometry::planar::Point*>* result_list = java::narrow<java::util::Collection<geometry::planar::Point*>*>(new java::util::LinkedList<geometry::planar::Point*>());
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        if (this->corner_is_bounded(java::fr_num(i))) {
            result_list->add(this->corner(java::fr_num(i)));
        }
    }
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(result_list->size());
    java::util::Iterator<geometry::planar::Point*>* it = java::narrow<java::util::Iterator<geometry::planar::Point*>*>(result_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::Point*>(it->next())));
    }
    return result;
}

geometry::planar::FloatPoint* PolylineShape::corner_approx(int32_t p_no) {
    geometry::planar::Point* curr_corner = this->corner(java::fr_num(p_no));
    geometry::planar::FloatPoint* result = curr_corner->to_float();
    if (java::narrow<geometry::planar::IntOctagon*>(this) != nullptr) {
        delete curr_corner;
    } else if (auto* box = java::narrow<geometry::planar::IntBox*>(this)) {
        if (curr_corner != box->ll && curr_corner != box->ur)
            delete curr_corner;
    }
    return result;
}

java::Array<geometry::planar::FloatPoint*> PolylineShape::corner_approx_arr() {
    int32_t corner_count = java::fr_num(this->border_line_count());
    java::Array<geometry::planar::FloatPoint*> result = java::Array<geometry::planar::FloatPoint*>(corner_count);
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        (java::fr_assign(result[i], this->corner_approx(java::fr_num(i))));
    }
    return result;
}

int32_t PolylineShape::equals_corner(geometry::planar::Point* p_point) {
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        if (p_point->equals(this->corner(java::fr_num(i)))) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

double PolylineShape::circumference() {
    if (!this->is_bounded()) {
        return java::fr_num(java::lang::Integer::MAX_VALUE);
    }
    int32_t corner_count = java::fr_num(this->border_line_count());
    double result = java::fr_num(0);
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((corner_count - 1))));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        (result += curr_corner->distance(java::narrow<geometry::planar::FloatPoint*>(prev_corner)));
        (java::fr_assign(prev_corner, curr_corner));
    }
    return java::fr_num(result);
}

geometry::planar::FloatPoint* PolylineShape::centre_of_gravity() {
    int32_t corner_count = java::fr_num(this->border_line_count());
    double x = java::fr_num(0);
    double y = java::fr_num(0);
    const bool corners_are_temporary = java::narrow<geometry::planar::RegularTileShape*>(this) != nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_point = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        (x += curr_point->x);
        (y += curr_point->y);
        if (corners_are_temporary)
            delete curr_point;
    }
    (x /= corner_count);
    (y /= corner_count);
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

bool PolylineShape::is_contained_in(geometry::planar::IntBox* p_box) {
    return java::fr_num(p_box->contains(this->bounding_box()));
}

int32_t PolylineShape::index_of_left_most_corner(geometry::planar::FloatPoint* p_from_point) {
    geometry::planar::FloatPoint* left_most_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(0)));
    int32_t corner_count = java::fr_num(this->border_line_count());
    int32_t result = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::FloatPoint*>(p_from_point), java::narrow<geometry::planar::FloatPoint*>(left_most_corner)), geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(left_most_corner, curr_corner));
            (java::fr_assign(result, i));
        }
    }
    return java::fr_num(result);
}

int32_t PolylineShape::index_of_right_most_corner(geometry::planar::FloatPoint* p_from_point) {
    geometry::planar::FloatPoint* right_most_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(0)));
    int32_t corner_count = java::fr_num(this->border_line_count());
    int32_t result = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::FloatPoint*>(p_from_point), java::narrow<geometry::planar::FloatPoint*>(right_most_corner)), geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(right_most_corner, curr_corner));
            (java::fr_assign(result, i));
        }
    }
    return java::fr_num(result);
}

geometry::planar::FloatLine* PolylineShape::polar_line_segment(geometry::planar::FloatPoint* p_from_point) {
    if (this->is_empty()) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x53\x68\x61\x70\x65\x2e\x70\x6f\x6c\x61\x72\x5f\x6c\x69\x6e\x65\x5f\x73\x65\x67\x6d\x65\x6e\x74\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 48));
        return nullptr;
    }
    // Simplex::corner_approx returns cached points, the others allocate; the result always owns its end points.
    const bool fresh_corners = java::narrow<geometry::planar::Simplex*>(this) == nullptr;
    geometry::planar::FloatPoint* left_most_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(0)));
    geometry::planar::FloatPoint* right_most_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(0)));
    auto replace_corner = [fresh_corners](geometry::planar::FloatPoint*& p_slot, geometry::planar::FloatPoint* p_other_slot, geometry::planar::FloatPoint* p_corner) {
        geometry::planar::FloatPoint* old_corner = p_slot;
        p_slot = p_corner;
        if (fresh_corners && old_corner != p_other_slot && old_corner != p_corner)
            delete old_corner;
    };
    int32_t corner_count = java::fr_num(this->border_line_count());
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::FloatPoint*>(p_from_point), java::narrow<geometry::planar::FloatPoint*>(right_most_corner)), geometry::planar::Side::ON_THE_RIGHT)) {
            replace_corner(right_most_corner, left_most_corner, curr_corner);
        }
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::FloatPoint*>(p_from_point), java::narrow<geometry::planar::FloatPoint*>(left_most_corner)), geometry::planar::Side::ON_THE_LEFT)) {
            replace_corner(left_most_corner, right_most_corner, curr_corner);
        }
        if (fresh_corners && curr_corner != left_most_corner && curr_corner != right_most_corner)
            delete curr_corner;
    }
    if (!fresh_corners) {
        left_most_corner = new geometry::planar::FloatPoint(left_most_corner->x, left_most_corner->y);
        right_most_corner = new geometry::planar::FloatPoint(right_most_corner->x, right_most_corner->y);
    }
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(left_most_corner, right_most_corner));
}

int32_t PolylineShape::prev_no(int32_t p_no) {
    int32_t result;
    if (java::fr_eq(p_no, 0)) {
        (java::fr_assign(result, (this->border_line_count() - 1)));
    } else {
        (java::fr_assign(result, (p_no - 1)));
    }
    return java::fr_num(result);
}

int32_t PolylineShape::next_no(int32_t p_no) {
    int32_t result;
    if (java::fr_eq(p_no, (this->border_line_count() - 1))) {
        (java::fr_assign(result, 0));
    } else {
        (java::fr_assign(result, (p_no + 1)));
    }
    return java::fr_num(result);
}

geometry::planar::Shape* PolylineShape::get_border() {
    return java::narrow<geometry::planar::Shape*>(this);
}

java::Array<geometry::planar::Shape*> PolylineShape::get_holes() {
    return java::Array<geometry::planar::Shape*>(0);
}

bool PolylineShape::intersects(geometry::planar::Line* p_line) {
    geometry::planar::Side* side_of_first_corner = java::narrow<geometry::planar::Side*>(p_line->side_of(this->corner(java::fr_num(0))));
    if (java::fr_eq(side_of_first_corner, geometry::planar::Side::COLLINEAR)) {
        return java::fr_num(true);
    }
    for (int32_t i = 1; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        if ((!java::fr_eq(p_line->side_of(this->corner(java::fr_num(i))), side_of_first_corner))) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

geometry::planar::Point* PolylineShape::left_most_corner(geometry::planar::Point* p_from_point) {
    if (this->is_empty()) {
        return java::narrow<geometry::planar::Point*>(p_from_point);
    }
    geometry::planar::Point* result = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(0)));
    int32_t corner_count = java::fr_num(this->border_line_count());
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::Point*>(p_from_point), java::narrow<geometry::planar::Point*>(result)), geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(result, curr_corner));
        }
    }
    return java::narrow<geometry::planar::Point*>(result);
}

geometry::planar::Point* PolylineShape::right_most_corner(geometry::planar::Point* p_from_point) {
    if (this->is_empty()) {
        return java::narrow<geometry::planar::Point*>(p_from_point);
    }
    geometry::planar::Point* result = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(0)));
    int32_t corner_count = java::fr_num(this->border_line_count());
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::Point*>(p_from_point), java::narrow<geometry::planar::Point*>(result)), geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(result, curr_corner));
        }
    }
    return java::narrow<geometry::planar::Point*>(result);
}
}}
