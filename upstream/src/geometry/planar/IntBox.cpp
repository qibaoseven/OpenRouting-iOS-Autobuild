#include "geometry/planar/IntBox.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
void IntBox::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_ptr(mark, ll);
    debugMemoryLeak_trace_ptr(mark, ur);
}
const char* IntBox::type_name() const { return "IntBox"; }
geometry::planar::IntBox* IntBox::EMPTY = new geometry::planar::IntBox(geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT);

IntBox::IntBox(geometry::planar::IntPoint* p_ll, geometry::planar::IntPoint* p_ur) {
    (java::fr_assign(this->ll, p_ll));
    (java::fr_assign(this->ur, p_ur));
}

IntBox::IntBox(int32_t p_ll_x, int32_t p_ll_y, int32_t p_ur_x, int32_t p_ur_y) {
    (java::fr_assign(this->ll, new geometry::planar::IntPoint(p_ll_x, p_ll_y)));
    (java::fr_assign(this->ur, new geometry::planar::IntPoint(p_ur_x, p_ur_y)));
}

bool IntBox::is_IntOctagon() {
    return java::fr_num(true);
}

bool IntBox::is_empty() {
    return java::fr_num(((java::fr_cmp(ll->x, ur->x) > 0) || (java::fr_cmp(ll->y, ur->y) > 0)));
}

int32_t IntBox::border_line_count() {
    return java::fr_num(4);
}

int32_t IntBox::width() {
    return java::fr_num((ur->x - ll->x));
}

int32_t IntBox::height() {
    return java::fr_num((ur->y - ll->y));
}

double IntBox::max_width() {
    return java::fr_num(java::lang::Math::max((ur->x - ll->x), (ur->y - ll->y)));
}

double IntBox::min_width() {
    return java::fr_num(java::lang::Math::min((ur->x - ll->x), (ur->y - ll->y)));
}

double IntBox::area() {
    return java::fr_num((static_cast<double>((ur->x - ll->x)) * static_cast<double>((ur->y - ll->y))));
}

double IntBox::circumference() {
    return java::fr_num((2 * ((ur->x - ll->x) + (ur->y - ll->y))));
}

geometry::planar::Point* IntBox::corner(int32_t p_no) {
    if (java::fr_eq(p_no, 0)) {
        return java::narrow<geometry::planar::Point*>(this->ll);
    }
    if (java::fr_eq(p_no, 1)) {
        return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(ur->x, ll->y));
    }
    if (java::fr_eq(p_no, 2)) {
        return java::narrow<geometry::planar::Point*>(this->ur);
    }
    if (java::fr_eq(p_no, 3)) {
        return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(ll->x, ur->y));
    }
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x42\x6f\x78\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 32));
}

int32_t IntBox::dimension() {
    if (this->is_empty()) {
        return java::fr_num(-1);
    }
    if (ll->equals(this->ur)) {
        return java::fr_num(0);
    }
    if ((java::fr_eq(ur->x, ll->x) || java::fr_eq(ll->y, ur->y))) {
        return java::fr_num(1);
    }
    return java::fr_num(2);
}

bool IntBox::contains_inside(geometry::planar::IntPoint* p_point) {
    return java::fr_num(((((java::fr_cmp(p_point->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x) > 0) && (java::fr_cmp(p_point->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) < 0)) && (java::fr_cmp(p_point->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y) > 0)) && (java::fr_cmp(p_point->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) < 0)));
}

bool IntBox::is_IntBox() {
    return java::fr_num(true);
}

geometry::planar::TileShape* IntBox::simplify() {
    return java::narrow<geometry::planar::TileShape*>(this);
}

geometry::planar::FloatPoint* IntBox::nearest_point(geometry::planar::FloatPoint* p_from_point) {
    double x;
    if ((java::fr_cmp(p_from_point->x, ll->x) <= 0))     (java::fr_assign(x, ll->x)); else     if ((java::fr_cmp(p_from_point->x, ur->x) >= 0))     (java::fr_assign(x, ur->x)); else     (java::fr_assign(x, p_from_point->x));
    double y;
    if ((java::fr_cmp(p_from_point->y, ll->y) <= 0))     (java::fr_assign(y, ll->y)); else     if ((java::fr_cmp(p_from_point->y, ur->y) >= 0))     (java::fr_assign(y, ur->y)); else     (java::fr_assign(y, p_from_point->y));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

java::Array<geometry::planar::IntPoint*> IntBox::nearest_border_projections(geometry::planar::IntPoint* p_point, int32_t p_max_result_points) {
    if ((java::fr_cmp(p_max_result_points, 0) <= 0)) {
        return java::Array<geometry::planar::IntPoint*>(0);
    }
    (java::fr_assign(p_max_result_points, java::lang::Math::min(p_max_result_points, 2)));
    java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(p_max_result_points);
    int32_t lower_x_diff = java::fr_num((p_point->x - ll->x));
    int32_t upper_x_diff = java::fr_num((ur->x - p_point->x));
    int32_t lower_y_diff = java::fr_num((p_point->y - ll->y));
    int32_t upper_y_diff = java::fr_num((ur->y - p_point->y));
    int32_t min_diff;
    int32_t second_min_diff;
    int32_t nearest_projection_x = java::fr_num(p_point->x);
    int32_t nearest_projection_y = java::fr_num(p_point->y);
    int32_t second_nearest_projection_x = java::fr_num(p_point->x);
    int32_t second_nearest_projection_y = java::fr_num(p_point->y);
    if ((java::fr_cmp(lower_x_diff, upper_x_diff) <= 0)) {
        (java::fr_assign(min_diff, lower_x_diff));
        (java::fr_assign(second_min_diff, upper_x_diff));
        (java::fr_assign(nearest_projection_x, ll->x));
        (java::fr_assign(second_nearest_projection_x, ur->x));
    } else {
        (java::fr_assign(min_diff, upper_x_diff));
        (java::fr_assign(second_min_diff, lower_x_diff));
        (java::fr_assign(nearest_projection_x, ur->x));
        (java::fr_assign(second_nearest_projection_x, ll->x));
    }
    if ((java::fr_cmp(lower_y_diff, min_diff) < 0)) {
        (java::fr_assign(second_min_diff, min_diff));
        (java::fr_assign(min_diff, lower_y_diff));
        (java::fr_assign(second_nearest_projection_x, nearest_projection_x));
        (java::fr_assign(second_nearest_projection_y, nearest_projection_y));
        (java::fr_assign(nearest_projection_x, p_point->x));
        (java::fr_assign(nearest_projection_y, ll->y));
    } else     if ((java::fr_cmp(lower_y_diff, second_min_diff) < 0)) {
        (java::fr_assign(second_min_diff, lower_y_diff));
        (java::fr_assign(second_nearest_projection_x, p_point->x));
        (java::fr_assign(second_nearest_projection_y, ll->y));
    }
    if ((java::fr_cmp(upper_y_diff, min_diff) < 0)) {
        (java::fr_assign(second_min_diff, min_diff));
        (java::fr_assign(min_diff, upper_y_diff));
        (java::fr_assign(second_nearest_projection_x, nearest_projection_x));
        (java::fr_assign(second_nearest_projection_y, nearest_projection_y));
        (java::fr_assign(nearest_projection_x, p_point->x));
        (java::fr_assign(nearest_projection_y, ur->y));
    } else     if ((java::fr_cmp(upper_y_diff, second_min_diff) < 0)) {
        (java::fr_assign(second_min_diff, upper_y_diff));
        (java::fr_assign(second_nearest_projection_x, p_point->x));
        (java::fr_assign(second_nearest_projection_y, ur->y));
    }
    (java::fr_assign(result[0], new geometry::planar::IntPoint(nearest_projection_x, nearest_projection_y)));
    if ((java::fr_cmp(result.length, 1) > 0)) {
        (java::fr_assign(result[1], new geometry::planar::IntPoint(second_nearest_projection_x, second_nearest_projection_y)));
    }
    return result;
}

double IntBox::distance(geometry::planar::FloatPoint* p_from_point) {
    return java::fr_num(p_from_point->distance(java::narrow<geometry::planar::FloatPoint*>(this->nearest_point(p_from_point))));
}

double IntBox::weighted_distance(geometry::planar::IntBox* p_other, double p_horizontal_weight, double p_vertical_weight) {
    double result;
    double max_ll_x = java::fr_num(java::lang::Math::max(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x, p_other->ll->x));
    double max_ll_y = java::fr_num(java::lang::Math::max(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y, p_other->ll->y));
    double min_ur_x = java::fr_num(java::lang::Math::min(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x, p_other->ur->x));
    double min_ur_y = java::fr_num(java::lang::Math::min(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y, p_other->ur->y));
    if ((java::fr_cmp(min_ur_x, max_ll_x) >= 0)) {
        (java::fr_assign(result, java::lang::Math::max((p_vertical_weight * (max_ll_y - min_ur_y)), 0)));
    } else     if ((java::fr_cmp(min_ur_y, max_ll_y) >= 0)) {
        (java::fr_assign(result, java::lang::Math::max((p_horizontal_weight * (max_ll_x - min_ur_x)), 0)));
    } else {
        double delta_x = java::fr_num((max_ll_x - min_ur_x));
        double delta_y = java::fr_num((max_ll_y - min_ur_y));
        (delta_x *= p_horizontal_weight);
        (delta_y *= p_vertical_weight);
        (java::fr_assign(result, java::lang::Math::sqrt(((delta_x * delta_x) + (delta_y * delta_y)))));
    }
    return java::fr_num(result);
}

geometry::planar::IntBox* IntBox::bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(this);
}

geometry::planar::IntOctagon* IntBox::bounding_octagon() {
    return java::narrow<geometry::planar::IntOctagon*>(this->to_IntOctagon());
}

bool IntBox::is_bounded() {
    return java::fr_num(true);
}

geometry::planar::TileShape* IntBox::bounding_tile() {
    return java::narrow<geometry::planar::TileShape*>(this);
}

bool IntBox::corner_is_bounded(int32_t p_no) {
    return java::fr_num(true);
}

geometry::planar::RegularTileShape* IntBox::union_(geometry::planar::RegularTileShape* p_other) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_other->union_(this));
}

geometry::planar::RegularTileShape* IntBox::union_(geometry::planar::IntBox* p_other) {
    int32_t llx = java::fr_num(java::lang::Math::min(ll->x, p_other->ll->x));
    int32_t lly = java::fr_num(java::lang::Math::min(ll->y, p_other->ll->y));
    int32_t urx = java::fr_num(java::lang::Math::max(ur->x, p_other->ur->x));
    int32_t ury = java::fr_num(java::lang::Math::max(ur->y, p_other->ur->y));
    return java::narrow<geometry::planar::RegularTileShape*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

geometry::planar::TileShape* IntBox::intersection(geometry::planar::IntBox* p_other) {
    if ((java::fr_cmp(p_other->ll->x, ur->x) > 0)) {
        return java::narrow<geometry::planar::TileShape*>(this->EMPTY);
    }
    if ((java::fr_cmp(p_other->ll->y, ur->y) > 0)) {
        return java::narrow<geometry::planar::TileShape*>(this->EMPTY);
    }
    if ((java::fr_cmp(ll->x, p_other->ur->x) > 0)) {
        return java::narrow<geometry::planar::TileShape*>(this->EMPTY);
    }
    if ((java::fr_cmp(ll->y, p_other->ur->y) > 0)) {
        return java::narrow<geometry::planar::TileShape*>(this->EMPTY);
    }
    int32_t llx = java::fr_num(java::lang::Math::max(ll->x, p_other->ll->x));
    int32_t urx = java::fr_num(java::lang::Math::min(ur->x, p_other->ur->x));
    int32_t lly = java::fr_num(java::lang::Math::max(ll->y, p_other->ll->y));
    int32_t ury = java::fr_num(java::lang::Math::min(ur->y, p_other->ur->y));
    return java::narrow<geometry::planar::TileShape*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

geometry::planar::TileShape* IntBox::intersection(geometry::planar::TileShape* p_other) {
    return java::narrow<geometry::planar::TileShape*>(p_other->intersection(this));
}

geometry::planar::TileShape* IntBox::intersection(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon* oct = this->to_IntOctagon();
    geometry::planar::TileShape* result = p_other->intersection(oct);
    delete oct;
    return result;
}

geometry::planar::TileShape* IntBox::intersection(geometry::planar::Simplex* p_other) {
    return java::narrow<geometry::planar::TileShape*>(p_other->intersection(this->to_Simplex()));
}

bool IntBox::intersects(geometry::planar::Shape* p_other) {
    return java::fr_num(p_other->intersects(this));
}

bool IntBox::intersects(geometry::planar::IntBox* p_other) {
    if ((java::fr_cmp(p_other->ll->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) > 0))     return java::fr_num(false);
    if ((java::fr_cmp(p_other->ll->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) > 0))     return java::fr_num(false);
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x, p_other->ur->x) > 0))     return java::fr_num(false);
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y, p_other->ur->y) > 0))     return java::fr_num(false);
    return java::fr_num(true);
}

bool IntBox::overlaps(geometry::planar::IntBox* p_other) {
    if ((java::fr_cmp(p_other->ll->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) >= 0))     return java::fr_num(false);
    if ((java::fr_cmp(p_other->ll->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) >= 0))     return java::fr_num(false);
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x, p_other->ur->x) >= 0))     return java::fr_num(false);
    if ((java::fr_cmp(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y, p_other->ur->y) >= 0))     return java::fr_num(false);
    return java::fr_num(true);
}

bool IntBox::contains(geometry::planar::RegularTileShape* p_other) {
    return java::fr_num(p_other->is_contained_in(this));
}

geometry::planar::RegularTileShape* IntBox::bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_dirs->bounds(this));
}

geometry::planar::Shape* IntBox::enlarge(double p_offset) {
    geometry::planar::IntOctagon* oct = this->to_IntOctagon();
    geometry::planar::ConvexShape* result = oct->offset(java::fr_num(p_offset));
    if (result != oct)
        delete oct;
    return java::narrow<geometry::planar::Shape*>(result);
}

geometry::planar::PolylineShape* IntBox::translate_by(geometry::planar::Vector* p_rel_coor) {
    if (p_rel_coor->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::PolylineShape*>(this);
    }
    geometry::planar::IntPoint* new_ll = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(ll->translate_by(p_rel_coor)));
    geometry::planar::IntPoint* new_ur = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(ur->translate_by(p_rel_coor)));
    return java::narrow<geometry::planar::PolylineShape*>(new geometry::planar::IntBox(new_ll, new_ur));
}

geometry::planar::PolylineShape* IntBox::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    geometry::planar::IntPoint* p1 = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(ll->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    geometry::planar::IntPoint* p2 = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(ur->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    int32_t llx = java::fr_num(java::lang::Math::min(p1->x, p2->x));
    int32_t lly = java::fr_num(java::lang::Math::min(p1->y, p2->y));
    int32_t urx = java::fr_num(java::lang::Math::max(p1->x, p2->x));
    int32_t ury = java::fr_num(java::lang::Math::max(p1->y, p2->y));
    return java::narrow<geometry::planar::PolylineShape*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

geometry::planar::Line* IntBox::border_line(int32_t p_no) {
    int32_t a_x;
    int32_t a_y;
    int32_t b_x;
    int32_t b_y;
    {
      auto __fr_sw = (p_no);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(a_x, 0));
    (java::fr_assign(a_y, ll->y));
    (java::fr_assign(b_x, 1));
    (java::fr_assign(b_y, ll->y));
            }
        break;
      case 1: {
    (java::fr_assign(a_x, ur->x));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, ur->x));
    (java::fr_assign(b_y, 1));
            }
        break;
      case 2: {
    (java::fr_assign(a_x, 0));
    (java::fr_assign(a_y, ur->y));
    (java::fr_assign(b_x, -1));
    (java::fr_assign(b_y, ur->y));
            }
        break;
      case 3: {
    (java::fr_assign(a_x, ll->x));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, ll->x));
    (java::fr_assign(b_y, -1));
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x42\x6f\x78\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 35));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(a_x, a_y, b_x, b_y));
}

int32_t IntBox::border_line_index(geometry::planar::Line* p_line) {
    java::lang::System::out.println(QString::fromUtf8("\x65\x64\x67\x65\x5f\x69\x6e\x64\x65\x78\x5f\x6f\x66\x5f\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x49\x6e\x74\x42\x6f\x78\x65\x73", 51));
    return java::fr_num(-1);
}

geometry::planar::ConvexShape* IntBox::offset(double p_dist) {
    if ((java::fr_eq(p_dist, 0) || this->is_empty())) {
        return java::narrow<geometry::planar::ConvexShape*>(this);
    }
    int32_t dist = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_dist)));
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint((ll->x - dist), (ll->y - dist)));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint((ur->x + dist), (ur->y + dist)));
    return java::narrow<geometry::planar::ConvexShape*>(new geometry::planar::IntBox(lower_left, upper_right));
}

geometry::planar::IntBox* IntBox::horizontal_offset(double p_dist) {
    if ((java::fr_eq(p_dist, 0) || this->is_empty())) {
        return java::narrow<geometry::planar::IntBox*>(this);
    }
    int32_t dist = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_dist)));
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint((ll->x - dist), ll->y));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint((ur->x + dist), ur->y));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(lower_left, upper_right));
}

geometry::planar::IntBox* IntBox::vertical_offset(double p_dist) {
    if ((java::fr_eq(p_dist, 0) || this->is_empty())) {
        return java::narrow<geometry::planar::IntBox*>(this);
    }
    int32_t dist = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_dist)));
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(ll->x, (ll->y - dist)));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(ur->x, (ur->y + dist)));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(lower_left, upper_right));
}

geometry::planar::IntBox* IntBox::shrink(int32_t p_width) {
    int32_t ll_x;
    int32_t ur_x;
    if ((java::fr_cmp((2 * p_width), (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x)) <= 0)) {
        (java::fr_assign(ll_x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x + p_width)));
        (java::fr_assign(ur_x, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x - p_width)));
    } else {
        (java::fr_assign(ll_x, ((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x + java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) / 2)));
        (java::fr_assign(ur_x, ll_x));
    }
    int32_t ll_y;
    int32_t ur_y;
    if ((java::fr_cmp((2 * p_width), (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y)) <= 0)) {
        (java::fr_assign(ll_y, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y + p_width)));
        (java::fr_assign(ur_y, (java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y - p_width)));
    } else {
        (java::fr_assign(ll_y, ((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y + java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) / 2)));
        (java::fr_assign(ur_y, ll_y));
    }
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(ll_x, ll_y, ur_x, ur_y));
}

geometry::planar::Side* IntBox::compare(geometry::planar::RegularTileShape* p_other, int32_t p_edge_no) {
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(p_other->compare(this, java::fr_num(p_edge_no)));
    return java::narrow<geometry::planar::Side*>(result->negate());
}

geometry::planar::Side* IntBox::compare(geometry::planar::IntBox* p_other, int32_t p_edge_no) {
    geometry::planar::Side* result = nullptr;
    {
      auto __fr_sw = (p_edge_no);
      switch (__fr_sw) {
      case 0: {
    if ((java::fr_cmp(ll->y, p_other->ll->y) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(ll->y, p_other->ll->y) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 1: {
    if ((java::fr_cmp(ur->x, p_other->ur->x) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(ur->x, p_other->ur->x) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 2: {
    if ((java::fr_cmp(ur->y, p_other->ur->y) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(ur->y, p_other->ur->y) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 3: {
    if ((java::fr_cmp(ll->x, p_other->ll->x) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(ll->x, p_other->ll->x) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x42\x6f\x78\x2e\x63\x6f\x6d\x70\x61\x72\x65\x3a\x20\x70\x5f\x65\x64\x67\x65\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::IntOctagon* IntBox::to_IntOctagon() {
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(ll->x, ll->y, ur->x, ur->y, (ll->x - ur->y), (ur->x - ll->y), (ll->x + ll->y), (ur->x + ur->y)));
}

geometry::planar::Simplex* IntBox::to_Simplex() {
    java::Array<geometry::planar::Line*> line_arr;
    if (this->is_empty()) {
        (java::fr_assign(line_arr, java::Array<geometry::planar::Line*>(0)));
    } else {
        (java::fr_assign(line_arr, java::Array<geometry::planar::Line*>(4)));
        (java::fr_assign(line_arr[0], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(this->ll), java::narrow<geometry::planar::Direction*>(geometry::planar::IntDirection::RIGHT))));
        (java::fr_assign(line_arr[1], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(this->ur), java::narrow<geometry::planar::Direction*>(geometry::planar::IntDirection::UP))));
        (java::fr_assign(line_arr[2], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(this->ur), java::narrow<geometry::planar::Direction*>(geometry::planar::IntDirection::LEFT))));
        (java::fr_assign(line_arr[3], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(this->ll), java::narrow<geometry::planar::Direction*>(geometry::planar::IntDirection::DOWN))));
    }
    return java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(line_arr));
}

bool IntBox::is_contained_in(geometry::planar::IntBox* p_other) {
    if ((this->is_empty() || java::fr_eq(this, p_other))) {
        return java::fr_num(true);
    }
    if (((((java::fr_cmp(ll->x, p_other->ll->x) < 0) || (java::fr_cmp(ll->y, p_other->ll->y) < 0)) || (java::fr_cmp(ur->x, p_other->ur->x) > 0)) || (java::fr_cmp(ur->y, p_other->ur->y) > 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool IntBox::contains_in_interiour(geometry::planar::IntBox* p_other) {
    if (p_other->is_empty()) {
        return java::fr_num(true);
    }
    if (((((java::fr_cmp(p_other->ll->x, ll->x) <= 0) || (java::fr_cmp(p_other->ll->y, ll->y) <= 0)) || (java::fr_cmp(p_other->ur->x, ur->x) >= 0)) || (java::fr_cmp(p_other->ur->y, ur->y) >= 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::IntBox* IntBox::nearest_part(geometry::planar::IntBox* p_from_box) {
    int32_t ll_x;
    if ((java::fr_cmp(p_from_box->ll->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x) >= 0)) {
        (java::fr_assign(ll_x, p_from_box->ll->x));
    } else     if ((java::fr_cmp(p_from_box->ur->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x) >= 0)) {
        (java::fr_assign(ll_x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x));
    } else {
        (java::fr_assign(ll_x, p_from_box->ur->x));
    }
    int32_t ur_x;
    if ((java::fr_cmp(p_from_box->ur->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) <= 0)) {
        (java::fr_assign(ur_x, p_from_box->ur->x));
    } else     if ((java::fr_cmp(p_from_box->ll->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x) <= 0)) {
        (java::fr_assign(ur_x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x));
    } else {
        (java::fr_assign(ur_x, p_from_box->ll->x));
    }
    int32_t ll_y;
    if ((java::fr_cmp(p_from_box->ll->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y) >= 0)) {
        (java::fr_assign(ll_y, p_from_box->ll->y));
    } else     if ((java::fr_cmp(p_from_box->ur->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y) >= 0)) {
        (java::fr_assign(ll_y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y));
    } else {
        (java::fr_assign(ll_y, p_from_box->ur->y));
    }
    int32_t ur_y;
    if ((java::fr_cmp(p_from_box->ur->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) <= 0)) {
        (java::fr_assign(ur_y, p_from_box->ur->y));
    } else     if ((java::fr_cmp(p_from_box->ll->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y) <= 0)) {
        (java::fr_assign(ur_y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y));
    } else {
        (java::fr_assign(ur_y, p_from_box->ll->y));
    }
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(ll_x, ll_y, ur_x, ur_y));
}

bool IntBox::is_contained_in(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(this->to_IntOctagon());
    bool result = java::fr_num(p_other->contains(oct));
    delete oct;
    return result;
}

bool IntBox::intersects(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(this->to_IntOctagon());
    bool result = java::fr_num(p_other->intersects(oct));
    delete oct;
    return result;
}

bool IntBox::intersects(geometry::planar::Simplex* p_other) {
    return java::fr_num(p_other->intersects(this->to_Simplex()));
}

bool IntBox::intersects(geometry::planar::Circle* p_other) {
    return java::fr_num(p_other->intersects(this));
}

geometry::planar::RegularTileShape* IntBox::union_(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(this->to_IntOctagon());
    geometry::planar::RegularTileShape* result = java::narrow<geometry::planar::RegularTileShape*>(p_other->union_(oct));
    delete oct;
    return result;
}

geometry::planar::Side* IntBox::compare(geometry::planar::IntOctagon* p_other, int32_t p_edge_no) {
    return java::narrow<geometry::planar::Side*>(this->to_IntOctagon()->compare(p_other, java::fr_num(p_edge_no)));
}

java::Array<geometry::planar::TileShape*> IntBox::divide_into_sections(double p_max_section_width) {
    if ((java::fr_cmp(p_max_section_width, 0) <= 0)) {
        return java::Array<geometry::planar::IntBox*>(0);
    }
    double length = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x));
    double height = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y - java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y));
    int32_t x_count = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((length / p_max_section_width))));
    int32_t y_count = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((height / p_max_section_width))));
    int32_t section_length_x = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((length / x_count))));
    int32_t section_length_y = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((height / y_count))));
    java::Array<geometry::planar::IntBox*> result = java::Array<geometry::planar::IntBox*>((x_count * y_count));
    int32_t curr_index = java::fr_num(0);
    for (int32_t j = 0; (java::fr_cmp(j, y_count) < 0); ++j) {
        int32_t curr_lly = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->y + (j * section_length_y)));
        int32_t curr_ury;
        if (java::fr_eq(j, (y_count - 1))) {
            (java::fr_assign(curr_ury, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->y));
        } else {
            (java::fr_assign(curr_ury, (curr_lly + section_length_y)));
        }
        for (int32_t i = 0; (java::fr_cmp(i, x_count) < 0); ++i) {
            int32_t curr_llx = java::fr_num((java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ll))->x + (i * section_length_x)));
            int32_t curr_urx;
            if (java::fr_eq(i, (x_count - 1))) {
                (java::fr_assign(curr_urx, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(this->ur))->x));
            } else {
                (java::fr_assign(curr_urx, (curr_llx + section_length_x)));
            }
            (java::fr_assign(result[curr_index], new geometry::planar::IntBox(curr_llx, curr_lly, curr_urx, curr_ury)));
            ++curr_index;
        }
    }
    return result;
}

java::Array<geometry::planar::TileShape*> IntBox::cutout(geometry::planar::TileShape* p_shape) {
    java::Array<geometry::planar::TileShape*> tmp_result = p_shape->cutout_from(this);
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(tmp_result.length);
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], tmp_result[i]->simplify()));
        geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(tmp_result[i]);
        if (oct != nullptr && oct != geometry::planar::IntOctagon::EMPTY && result[i] != tmp_result[i])
            delete oct;
    }
    return result;
}

java::Array<geometry::planar::TileShape*> IntBox::cutout_from(geometry::planar::IntBox* p_d) {
    auto drop_fresh = [](geometry::planar::IntBox* box) {
        if (box == nullptr || box == geometry::planar::IntBox::EMPTY)
            return;
        delete box->ll;
        delete box->ur;
        delete box;
    };
    geometry::planar::IntBox* c = java::narrow<geometry::planar::IntBox*>(this->intersection(p_d));
    if ((this->is_empty() || (java::fr_cmp(c->dimension(), this->dimension()) < 0))) {
        if (c != this && c != p_d)
            drop_fresh(c);
        java::Array<geometry::planar::IntBox*> result = java::Array<geometry::planar::IntBox*>(1);
        (java::fr_assign(result[0], p_d));
        return result;
    }
    java::Array<geometry::planar::IntBox*> result = java::Array<geometry::planar::IntBox*>(4);
    (java::fr_assign(result[0], new geometry::planar::IntBox(p_d->ll->x, p_d->ll->y, c->ur->x, c->ll->y)));
    (java::fr_assign(result[1], new geometry::planar::IntBox(p_d->ll->x, c->ll->y, c->ll->x, p_d->ur->y)));
    (java::fr_assign(result[2], new geometry::planar::IntBox(c->ur->x, p_d->ll->y, p_d->ur->x, c->ur->y)));
    (java::fr_assign(result[3], new geometry::planar::IntBox(c->ll->x, c->ur->y, p_d->ur->x, p_d->ur->y)));
    geometry::planar::IntBox* b = nullptr;
    if ((java::fr_cmp((c->ll->x - p_d->ll->x), (c->ll->y - p_d->ll->y)) > 0)) {
        (java::fr_assign(b, result[0]));
        (java::fr_assign(result[0], new geometry::planar::IntBox(c->ll->x, b->ll->y, b->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
        (java::fr_assign(b, result[1]));
        (java::fr_assign(result[1], new geometry::planar::IntBox(b->ll->x, p_d->ll->y, b->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
    }
    if ((java::fr_cmp((p_d->ur->y - c->ur->y), (c->ll->x - p_d->ll->x)) > 0)) {
        (java::fr_assign(b, result[1]));
        (java::fr_assign(result[1], new geometry::planar::IntBox(b->ll->x, b->ll->y, b->ur->x, c->ur->y)));
        if (b != p_d)
            drop_fresh(b);
        (java::fr_assign(b, result[3]));
        (java::fr_assign(result[3], new geometry::planar::IntBox(p_d->ll->x, b->ll->y, b->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
    }
    if ((java::fr_cmp((p_d->ur->x - c->ur->x), (p_d->ur->y - c->ur->y)) > 0)) {
        (java::fr_assign(b, result[2]));
        (java::fr_assign(result[2], new geometry::planar::IntBox(b->ll->x, b->ll->y, b->ur->x, p_d->ur->y)));
        if (b != p_d)
            drop_fresh(b);
        (java::fr_assign(b, result[3]));
        (java::fr_assign(result[3], new geometry::planar::IntBox(b->ll->x, b->ll->y, c->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
    }
    if ((java::fr_cmp((c->ll->y - p_d->ll->y), (p_d->ur->x - c->ur->x)) > 0)) {
        (java::fr_assign(b, result[0]));
        (java::fr_assign(result[0], new geometry::planar::IntBox(b->ll->x, b->ll->y, p_d->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
        (java::fr_assign(b, result[2]));
        (java::fr_assign(result[2], new geometry::planar::IntBox(b->ll->x, c->ll->y, b->ur->x, b->ur->y)));
        if (b != p_d)
            drop_fresh(b);
    }
    if (c != this && c != p_d)
        drop_fresh(c);
    return result;
}

java::Array<geometry::planar::TileShape*> IntBox::cutout_from(geometry::planar::Simplex* p_simplex) {
    return this->to_Simplex()->cutout_from(p_simplex);
}

java::Array<geometry::planar::TileShape*> IntBox::cutout_from(geometry::planar::IntOctagon* p_oct) {
    return this->to_IntOctagon()->cutout_from(p_oct);
}
}}
