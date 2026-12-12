#include "geometry/planar/TileShape.h"
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/RegularTileShape.h"
#include "geometry/planar/fr_package.h"
#include <memory>

namespace geometry { namespace planar {
namespace {
// IntBox and IntOctagon build a new Line with new end points on every
// border_line() call; Simplex and PolygonShape return stored lines or share
// their corners. Only for lines that do not escape the calling function.
class TmpBorderLine {
public:
    TmpBorderLine(geometry::planar::TileShape* p_shape, int32_t p_no)
        : line(p_shape->border_line(p_no)),
          owned(java::narrow<geometry::planar::RegularTileShape*>(p_shape) != nullptr) {}
    ~TmpBorderLine()
    {
        if (owned && line != nullptr) {
            delete line->a;
            delete line->b;
            delete line->dir;
            delete line;
        }
    }
    TmpBorderLine(const TmpBorderLine&) = delete;
    TmpBorderLine& operator=(const TmpBorderLine&) = delete;
    geometry::planar::Line* operator->() const { return line; }
    geometry::planar::Line* get() const { return line; }
private:
    geometry::planar::Line* line;
    bool owned;
};

// IntOctagon builds every corner and IntBox all but ll/ur on each corner()
// call; Simplex and PolygonShape return stored points.
class TmpCorner {
public:
    TmpCorner(geometry::planar::TileShape* p_shape, int32_t p_no)
        : point(p_shape->corner(p_no))
    {
        if (java::narrow<geometry::planar::IntOctagon*>(p_shape) != nullptr)
            owned = true;
        else if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_shape))
            owned = point != box->ll && point != box->ur;
    }
    ~TmpCorner()
    {
        if (owned)
            delete point;
    }
    TmpCorner(const TmpCorner&) = delete;
    TmpCorner& operator=(const TmpCorner&) = delete;
    geometry::planar::Point* get() const { return point; }
private:
    geometry::planar::Point* point;
    bool owned = false;
};
}

geometry::planar::TileShape* TileShape::get_instance(java::Array<geometry::planar::Line*> p_line_arr) {
    geometry::planar::Simplex* result = java::narrow<geometry::planar::Simplex*>(geometry::planar::Simplex::get_instance(p_line_arr));
    geometry::planar::TileShape* simplified = result->simplify();
    if (simplified != result && result != geometry::planar::Simplex::EMPTY)
        delete result;
    return simplified;
}

geometry::planar::TileShape* TileShape::get_instance(java::Array<geometry::planar::Point*> p_convex_polygon) {
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(p_convex_polygon.length);
    for (int32_t j = 0; (java::fr_cmp(j, (line_arr.length - 1)) < 0); ++j) {
        (java::fr_assign(line_arr[j], new geometry::planar::Line(p_convex_polygon[j], p_convex_polygon[(j + 1)])));
    }
    (java::fr_assign(line_arr[(line_arr.length - 1)], new geometry::planar::Line(p_convex_polygon[(line_arr.length - 1)], p_convex_polygon[0])));
    return java::narrow<geometry::planar::TileShape*>(TileShape::get_instance(line_arr));
}

geometry::planar::TileShape* TileShape::get_instance(geometry::planar::Line* p_line) {
    java::Array<geometry::planar::Line*> lines = java::Array<geometry::planar::Line*>(1);
    (java::fr_assign(lines[0], p_line));
    return java::narrow<geometry::planar::TileShape*>(geometry::planar::Simplex::get_instance(lines));
}

geometry::planar::IntOctagon* TileShape::get_instance(int32_t p_lx, int32_t p_ly, int32_t p_rx, int32_t p_uy, int32_t p_ulx, int32_t p_lrx, int32_t p_llx, int32_t p_urx) {
    geometry::planar::IntOctagon oct(p_lx, p_ly, p_rx, p_uy, p_ulx, p_lrx, p_llx, p_urx);
    return oct.normalize();
}

geometry::planar::IntOctagon* TileShape::get_instance(int32_t p_lower_left_x, int32_t p_lower_left_y, int32_t p_upper_right_x, int32_t p_upper_right_y) {
    geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(p_lower_left_x, p_lower_left_y, p_upper_right_x, p_upper_right_y));
    return java::narrow<geometry::planar::IntOctagon*>(box->to_IntOctagon());
}

geometry::planar::IntBox* TileShape::get_instance(geometry::planar::Point* p_point) {
    return java::narrow<geometry::planar::IntBox*>(p_point->surrounding_box());
}

geometry::planar::TileShape* TileShape::intersection_with_simplify(geometry::planar::TileShape* p_other) {
    geometry::planar::TileShape* result = java::narrow<geometry::planar::TileShape*>(this->intersection(p_other));
    return java::narrow<geometry::planar::TileShape*>(result->simplify());
}

double TileShape::area() {
    if (!this->is_bounded()) {
        return java::fr_num(java::lang::Double::MAX_VALUE);
    }
    if ((java::fr_cmp(this->dimension(), 2) < 0)) {
        return java::fr_num(0);
    }
    double result = java::fr_num(0);
    int32_t corner_count = java::fr_num(this->border_line_count());
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((corner_count - 2))));
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((corner_count - 1))));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        (result += (curr_corner->x * (next_corner->y - prev_corner->y)));
        (java::fr_assign(prev_corner, curr_corner));
        (java::fr_assign(curr_corner, next_corner));
    }
    (java::fr_assign(result, (0.5 * java::lang::Math::abs(result))));
    return java::fr_num(result);
}

bool TileShape::is_outside(geometry::planar::Point* p_point) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return java::fr_num(true);
    }
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        TmpBorderLine line(this, i);
        if (java::fr_eq(line->side_of(p_point), geometry::planar::Side::ON_THE_LEFT)) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool TileShape::contains(geometry::planar::Point* p_point) {
    return java::fr_num(!this->is_outside(java::narrow<geometry::planar::Point*>(p_point)));
}

bool TileShape::contains_inside(geometry::planar::Point* p_point) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        TmpBorderLine line(this, i);
        if ((!java::fr_eq(line->side_of(p_point), geometry::planar::Side::ON_THE_RIGHT))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool TileShape::contains(geometry::planar::FloatPoint* p_point) {
    return java::fr_num(this->contains(java::narrow<geometry::planar::FloatPoint*>(p_point), java::fr_num(0)));
}

bool TileShape::contains(geometry::planar::FloatPoint* p_point, double p_tolerance) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        TmpBorderLine line(this, i);
        if ((!java::fr_eq(line->side_of(java::narrow<geometry::planar::FloatPoint*>(p_point), java::fr_num(p_tolerance)), geometry::planar::Side::ON_THE_RIGHT))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

geometry::planar::Side* TileShape::side_of_border(geometry::planar::FloatPoint* p_point, double p_tolerance) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return java::narrow<geometry::planar::Side*>(geometry::planar::Side::COLLINEAR);
    }
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(geometry::planar::Side::ON_THE_RIGHT);
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        TmpBorderLine line(this, i);
        geometry::planar::Side* curr_side = java::narrow<geometry::planar::Side*>(line->side_of(java::narrow<geometry::planar::FloatPoint*>(p_point), java::fr_num(p_tolerance)));
        if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_LEFT)) {
            return java::narrow<geometry::planar::Side*>(geometry::planar::Side::ON_THE_LEFT);
        } else         if (java::fr_eq(curr_side, geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(result, curr_side));
        }
    }
    return java::narrow<geometry::planar::Side*>(result);
}

int32_t TileShape::contains_on_border_line_no(geometry::planar::Point* p_point) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return java::fr_num(-1);
    }
    int32_t containing_line_no = java::fr_num(-1);
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        TmpBorderLine line(this, i);
        geometry::planar::Side* side_of = java::narrow<geometry::planar::Side*>(line->side_of(p_point));
        if (java::fr_eq(side_of, geometry::planar::Side::ON_THE_LEFT)) {
            return java::fr_num(-1);
        }
        if (java::fr_eq(side_of, geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(containing_line_no, i));
        }
    }
    return java::fr_num(containing_line_no);
}

bool TileShape::contains_on_border(geometry::planar::Point* p_point) {
    return java::fr_num((java::fr_cmp(this->contains_on_border_line_no(java::narrow<geometry::planar::Point*>(p_point)), 0) >= 0));
}

bool TileShape::contains_approx(geometry::planar::TileShape* p_other) {
    java::Array<geometry::planar::FloatPoint*> corners = p_other->corner_approx_arr();
    for (auto* fr_fe_curr_corner : java::iterate(corners)) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(fr_fe_curr_corner);
{
        if (!this->contains(curr_corner)) {
            return java::fr_num(false);
        }
    }
    }
    return java::fr_num(true);
}

bool TileShape::contains(geometry::planar::TileShape* p_other) {
    for (int32_t i = 0; (java::fr_cmp(i, p_other->border_line_count()) < 0); ++i) {
        TmpCorner corner(p_other, i);
        if (!this->contains(corner.get())) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

double TileShape::distance(geometry::planar::FloatPoint* p_point) {
    geometry::planar::FloatPoint* nearest_point = java::narrow<geometry::planar::FloatPoint*>(this->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_point)));
    return java::fr_num(nearest_point->distance(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}

double TileShape::border_distance(geometry::planar::FloatPoint* p_point) {
    geometry::planar::FloatPoint* nearest_point = java::narrow<geometry::planar::FloatPoint*>(this->nearest_border_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_point)));
    return java::fr_num(nearest_point->distance(java::narrow<geometry::planar::FloatPoint*>(p_point)));
}

double TileShape::smallest_radius() {
    return java::fr_num(this->border_distance(java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity())));
}

geometry::planar::Point* TileShape::nearest_point(geometry::planar::Point* p_from_point) {
    if (!this->is_outside(java::narrow<geometry::planar::Point*>(p_from_point))) {
        return java::narrow<geometry::planar::Point*>(p_from_point);
    }
    return java::narrow<geometry::planar::Point*>(this->nearest_border_point(java::narrow<geometry::planar::Point*>(p_from_point)));
}

geometry::planar::FloatPoint* TileShape::nearest_point_approx(geometry::planar::FloatPoint* p_from_point) {
    if (this->contains(p_from_point)) {
        return java::narrow<geometry::planar::FloatPoint*>(p_from_point);
    }
    return java::narrow<geometry::planar::FloatPoint*>(this->nearest_border_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
}

geometry::planar::Point* TileShape::nearest_border_point(geometry::planar::Point* p_from_point) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if (java::fr_eq(line_count, 0)) {
        return nullptr;
    }
    if (java::fr_eq(line_count, 1)) {
        TmpBorderLine line(this, 0);
        return java::narrow<geometry::planar::Point*>(line->perpendicular_projection(java::narrow<geometry::planar::Point*>(p_from_point)));
    }
    geometry::planar::FloatPoint* from_point_f = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float());
    // Simplex caches its float corners, the other tile shapes build new ones.
    bool corner_approx_owned = java::narrow<geometry::planar::Simplex*>(this) == nullptr;
    geometry::planar::Point* nearest_point = nullptr;
    double min_dist = java::fr_num(java::lang::Double::MAX_VALUE);
    int32_t min_dist_ind = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner_f = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        double curr_dist = java::fr_num(curr_corner_f->distance_square(java::narrow<geometry::planar::FloatPoint*>(from_point_f)));
        if (corner_approx_owned)
            delete curr_corner_f;
        if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
            (java::fr_assign(min_dist, curr_dist));
            (java::fr_assign(min_dist_ind, i));
        }
    }
    (java::fr_assign(nearest_point, this->corner(java::fr_num(min_dist_ind))));
    bool nearest_point_owned = false;
    if (java::narrow<geometry::planar::IntOctagon*>(this) != nullptr)
        nearest_point_owned = true;
    else if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(this))
        nearest_point_owned = nearest_point != box->ll && nearest_point != box->ur;
    int32_t prev_ind = java::fr_num((line_count - 2));
    int32_t curr_ind = java::fr_num((line_count - 1));
    for (int32_t next_ind = 0; (java::fr_cmp(next_ind, line_count) < 0); ++next_ind) {
        geometry::planar::Point* projection = nullptr;
        {
            TmpBorderLine curr_line(this, curr_ind);
            projection = curr_line->perpendicular_projection(p_from_point);
        }
        auto on_the_right_of = [&](int32_t p_ind) {
            TmpBorderLine line(this, p_ind);
            return java::fr_eq(line->side_of(projection), geometry::planar::Side::ON_THE_RIGHT);
        };
        bool projection_taken = false;
        if (((!this->corner_is_bounded(java::fr_num(curr_ind)) || on_the_right_of(prev_ind)) && (!this->corner_is_bounded(java::fr_num(next_ind)) || on_the_right_of(next_ind)))) {
            geometry::planar::FloatPoint* projection_f = java::narrow<geometry::planar::FloatPoint*>(projection->to_float());
            double curr_dist = java::fr_num(projection_f->distance_square(java::narrow<geometry::planar::FloatPoint*>(from_point_f)));
            delete projection_f;
            if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
                (java::fr_assign(min_dist, curr_dist));
                if (nearest_point_owned)
                    delete nearest_point;
                (java::fr_assign(nearest_point, projection));
                nearest_point_owned = true;
                projection_taken = true;
            }
        }
        if (!projection_taken)
            delete projection;
        (java::fr_assign(prev_ind, curr_ind));
        (java::fr_assign(curr_ind, next_ind));
    }
    delete from_point_f;
    return java::narrow<geometry::planar::Point*>(nearest_point);
}

geometry::planar::FloatPoint* TileShape::nearest_border_point_approx(geometry::planar::FloatPoint* p_from_point) {
    java::Array<geometry::planar::FloatPoint*> nearest_points = this->nearest_border_points_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point), java::fr_num(1));
    if ((java::fr_cmp(nearest_points.length, 0) <= 0)) {
        return nullptr;
    }
    return java::narrow<geometry::planar::FloatPoint*>(nearest_points[0]);
}

java::Array<geometry::planar::FloatPoint*> TileShape::nearest_border_points_approx(geometry::planar::FloatPoint* p_from_point, int32_t p_count) {
    if ((java::fr_cmp(p_count, 0) <= 0)) {
        return java::Array<geometry::planar::FloatPoint*>(0);
    }
    int32_t line_count = java::fr_num(this->border_line_count());
    int32_t result_count = java::fr_num(java::lang::Math::min(p_count, line_count));
    if (java::fr_eq(line_count, 0)) {
        return java::Array<geometry::planar::FloatPoint*>(0);
    }
    if (java::fr_eq(line_count, 1)) {
        java::Array<geometry::planar::FloatPoint*> result = java::Array<geometry::planar::FloatPoint*>(1);
        TmpBorderLine line(this, 0);
        (java::fr_assign(result[0], p_from_point->projection_approx(line.get())));
        return result;
    }
    if (java::fr_eq(this->dimension(), 0)) {
        java::Array<geometry::planar::FloatPoint*> result = java::Array<geometry::planar::FloatPoint*>(1);
        (java::fr_assign(result[0], this->corner_approx(java::fr_num(0))));
        return result;
    }
    java::Array<geometry::planar::FloatPoint*> nearest_points = java::Array<geometry::planar::FloatPoint*>(result_count);
    java::Array<double> min_dists = java::Array<double>(result_count);
    for (int32_t i = 0; (java::fr_cmp(i, result_count) < 0); ++i) {
        (java::fr_assign(min_dists[i], java::lang::Double::MAX_VALUE));
    }
    const bool corners_are_temporary = java::narrow<geometry::planar::RegularTileShape*>(this) != nullptr;
    std::vector<geometry::planar::FloatPoint*> temp_points;
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        if (this->corner_is_bounded(java::fr_num(i))) {
            geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
            if (corners_are_temporary)
                temp_points.push_back(curr_corner);
            double curr_dist = java::fr_num(curr_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
            for (int32_t j = 0; (java::fr_cmp(j, result_count) < 0); ++j) {
                if ((java::fr_cmp(curr_dist, min_dists[j]) < 0)) {
                    for (int32_t k = (j + 1); (java::fr_cmp(k, result_count) < 0); ++k) {
                        (java::fr_assign(min_dists[k], min_dists[(k - 1)]));
                        (java::fr_assign(nearest_points[k], nearest_points[(k - 1)]));
                    }
                    (java::fr_assign(min_dists[j], curr_dist));
                    (java::fr_assign(nearest_points[j], curr_corner));
                    break;
                }
            }
        }
    }
    int32_t prev_ind = java::fr_num((line_count - 2));
    int32_t curr_ind = java::fr_num((line_count - 1));
    for (int32_t next_ind = 0; (java::fr_cmp(next_ind, line_count) < 0); ++next_ind) {
        geometry::planar::FloatPoint* projection = nullptr;
        {
            TmpBorderLine curr_line(this, curr_ind);
            projection = p_from_point->projection_approx(curr_line.get());
        }
        temp_points.push_back(projection);
        bool projection_inside = !this->corner_is_bounded(java::fr_num(curr_ind));
        if (!projection_inside) {
            TmpBorderLine prev_line(this, prev_ind);
            projection_inside = java::fr_eq(prev_line->side_of(projection), geometry::planar::Side::ON_THE_RIGHT);
        }
        if (projection_inside && this->corner_is_bounded(java::fr_num(next_ind))) {
            TmpBorderLine next_line(this, next_ind);
            projection_inside = java::fr_eq(next_line->side_of(projection), geometry::planar::Side::ON_THE_RIGHT);
        }
        if (projection_inside) {
            double curr_dist = java::fr_num(projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
            for (int32_t j = 0; (java::fr_cmp(j, result_count) < 0); ++j) {
                if ((java::fr_cmp(curr_dist, min_dists[j]) < 0)) {
                    for (int32_t k = (j + 1); (java::fr_cmp(k, result_count) < 0); ++k) {
                        (java::fr_assign(min_dists[k], min_dists[(k - 1)]));
                        (java::fr_assign(nearest_points[k], nearest_points[(k - 1)]));
                    }
                    (java::fr_assign(min_dists[j], curr_dist));
                    (java::fr_assign(nearest_points[j], projection));
                    break;
                }
            }
        }
        (java::fr_assign(prev_ind, curr_ind));
        (java::fr_assign(curr_ind, next_ind));
    }
    for (geometry::planar::FloatPoint* p : temp_points) {
        if (std::find(nearest_points.begin(), nearest_points.end(), p) == nearest_points.end())
            delete p;
    }
    return nearest_points;
}

int32_t TileShape::index_of_nearest_corner(geometry::planar::Point* p_from_point) {
    geometry::planar::FloatPoint* from_point_f = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float());
    int32_t result = java::fr_num(0);
    int32_t corner_count = java::fr_num(this->border_line_count());
    double min_dist = java::fr_num(java::lang::Double::MIN_VALUE);
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        double curr_dist = java::fr_num(this->corner_approx(java::fr_num(i))->distance(from_point_f));
        if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
            (java::fr_assign(min_dist, curr_dist));
            (java::fr_assign(result, i));
        }
    }
    return java::fr_num(result);
}

geometry::planar::FloatLine* TileShape::diagonal_corner_segment() {
    if (this->is_empty()) {
        return nullptr;
    }
    geometry::planar::FloatPoint* first_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(0)));
    geometry::planar::FloatPoint* last_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((this->border_line_count() / 2))));
    return java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(first_corner, last_corner));
}

java::Array<geometry::planar::FloatPoint*> TileShape::nearest_relative_outside_locations(geometry::planar::TileShape* p_shape, int32_t p_count) {
    int32_t line_count = java::fr_num(this->border_line_count());
    if ((((java::fr_cmp(p_count, 0) <= 0) || (java::fr_cmp(line_count, 3) < 0)) || !this->intersects(p_shape))) {
        return java::Array<geometry::planar::FloatPoint*>(0);
    }
    int32_t result_count = java::fr_num(java::lang::Math::min(p_count, line_count));
    java::Array<geometry::planar::FloatPoint*> translate_coors = java::Array<geometry::planar::FloatPoint*>(result_count);
    java::Array<double> min_dists = java::Array<double>(result_count);
    for (int32_t i = 0; (java::fr_cmp(i, result_count) < 0); ++i) {
        (java::fr_assign(min_dists[i], java::lang::Double::MAX_VALUE));
    }
    int32_t curr_ind = java::fr_num((line_count - 1));
    int32_t other_line_count = java::fr_num(p_shape->border_line_count());
    for (int32_t next_ind = 0; (java::fr_cmp(next_ind, line_count) < 0); ++next_ind) {
        double curr_max_dist = java::fr_num(0);
        geometry::planar::FloatPoint* curr_translate_coor = java::narrow<geometry::planar::FloatPoint*>(geometry::planar::FloatPoint::ZERO);
        for (int32_t corner_no = 0; (java::fr_cmp(corner_no, other_line_count) < 0); ++corner_no) {
            geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(p_shape->corner_approx(java::fr_num(corner_no)));
            if (java::fr_eq(this->border_line(java::fr_num(curr_ind))->side_of(curr_corner), geometry::planar::Side::ON_THE_RIGHT)) {
                geometry::planar::FloatPoint* projection = java::narrow<geometry::planar::FloatPoint*>(curr_corner->projection_approx(java::narrow<geometry::planar::Line*>(this->border_line(java::fr_num(curr_ind)))));
                double curr_dist = java::fr_num(projection->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_corner)));
                if ((java::fr_cmp(curr_dist, curr_max_dist) > 0)) {
                    (java::fr_assign(curr_max_dist, curr_dist));
                    (java::fr_assign(curr_translate_coor, projection->substract(java::narrow<geometry::planar::FloatPoint*>(curr_corner))));
                }
            }
        }
        for (int32_t j = 0; (java::fr_cmp(j, result_count) < 0); ++j) {
            if ((java::fr_cmp(curr_max_dist, min_dists[j]) < 0)) {
                for (int32_t k = (j + 1); (java::fr_cmp(k, result_count) < 0); ++k) {
                    (java::fr_assign(min_dists[k], min_dists[(k - 1)]));
                    (java::fr_assign(translate_coors[k], translate_coors[(k - 1)]));
                }
                (java::fr_assign(min_dists[j], curr_max_dist));
                (java::fr_assign(translate_coors[j], curr_translate_coor));
                break;
            }
        }
        (java::fr_assign(curr_ind, next_ind));
    }
    return translate_coors;
}

geometry::planar::ConvexShape* TileShape::shrink(double p_offset) {
    geometry::planar::ConvexShape* result = java::narrow<geometry::planar::ConvexShape*>(this->offset(java::fr_num(-p_offset)));
    if (result->is_empty()) {
        if (result != this && result != geometry::planar::IntOctagon::EMPTY && result != geometry::planar::IntBox::EMPTY
                && result != geometry::planar::Simplex::EMPTY) {
            if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(result)) {
                delete box->ll;
                delete box->ur;
            }
            delete result;
        }
        geometry::planar::FloatPoint* gravity_point = java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity());
        geometry::planar::IntBox* centre_box = java::narrow<geometry::planar::IntBox*>(gravity_point->bounding_box());
        delete gravity_point;
        (java::fr_assign(result, this->intersection(centre_box)));
        if (result != centre_box) {
            delete centre_box->ll;
            delete centre_box->ur;
            delete centre_box;
        }
    }
    return java::narrow<geometry::planar::ConvexShape*>(result);
}

double TileShape::length() {
    if (!this->is_bounded()) {
        return java::fr_num(java::lang::Integer::MAX_VALUE);
    }
    int32_t dimension = java::fr_num(this->dimension());
    if ((java::fr_cmp(dimension, 0) <= 0)) {
        return java::fr_num(0);
    }
    if (java::fr_eq(dimension, 1)) {
        return java::fr_num((this->circumference() / 2));
    }
    double max_distance = java::fr_num(-1);
    double max_distance_2 = java::fr_num(-1);
    geometry::planar::FloatPoint* gravity_point = java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity());
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        double curr_distance = java::fr_num(java::lang::Math::abs(this->border_line(java::fr_num(i))->signed_distance(java::narrow<geometry::planar::FloatPoint*>(gravity_point))));
        if ((java::fr_cmp(curr_distance, max_distance) > 0)) {
            (java::fr_assign(max_distance_2, max_distance));
            (java::fr_assign(max_distance, curr_distance));
        } else         if ((java::fr_cmp(curr_distance, max_distance_2) > 0)) {
            (java::fr_assign(max_distance_2, curr_distance));
        }
    }
    return java::fr_num((max_distance + max_distance_2));
}

java::Array<int32_t> TileShape::touching_sides(geometry::planar::TileShape* p_other) {
    int32_t side_no_2 = java::fr_num(-1);
    geometry::planar::Direction* dir2 = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, p_other->border_line_count()) < 0); ++i) {
        geometry::planar::Direction* curr_dir = java::narrow<geometry::planar::Direction*>(p_other->border_line(java::fr_num(i))->direction());
        if ((java::fr_cmp(curr_dir->compareTo(geometry::planar::Direction::LEFT), 0) >= 0)) {
            (java::fr_assign(side_no_2, i));
            (java::fr_assign(dir2, curr_dir->opposite()));
            break;
        }
    }
    if (java::fr_eq(dir2, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x74\x6f\x75\x63\x68\x69\x6e\x67\x5f\x73\x69\x64\x65\x20\x3a\x20\x64\x69\x72\x32\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 30));
        return java::Array<int32_t>(0);
    }
    int32_t side_no_1 = java::fr_num(0);
    geometry::planar::Direction* dir1 = java::narrow<geometry::planar::Direction*>(this->border_line(java::fr_num(0))->direction());
    int32_t max_ind = java::fr_num((this->border_line_count() + p_other->border_line_count()));
    for (int32_t i = 0; (java::fr_cmp(i, max_ind) < 0); ++i) {
        int32_t compare = java::fr_num(dir2->compareTo(dir1));
        if (java::fr_eq(compare, 0)) {
            if (this->border_line(java::fr_num(side_no_1))->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(p_other->border_line(java::fr_num(side_no_2))))) {
                java::Array<int32_t> result = java::Array<int32_t>(2);
                (java::fr_assign(result[0], side_no_1));
                (java::fr_assign(result[1], side_no_2));
                return result;
            }
        }
        if ((java::fr_cmp(compare, 0) >= 0)) {
            (java::fr_assign(side_no_1, java::fr_mod((side_no_1 + 1), this->border_line_count())));
            (java::fr_assign(dir1, this->border_line(java::fr_num(side_no_1))->direction()));
        } else {
            (java::fr_assign(side_no_2, java::fr_mod((side_no_2 + 1), p_other->border_line_count())));
            (java::fr_assign(dir2, p_other->border_line(java::fr_num(side_no_2))->direction()->opposite()));
        }
    }
    return java::Array<int32_t>(0);
}

double TileShape::distance_to_the_left(geometry::planar::Line* p_line) {
    double result = java::fr_num(java::lang::Integer::MAX_VALUE);
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        geometry::planar::Side* line_side = java::narrow<geometry::planar::Side*>(p_line->side_of(java::narrow<geometry::planar::FloatPoint*>(curr_corner), java::fr_num(1)));
        if (java::fr_eq(line_side, geometry::planar::Side::COLLINEAR)) {
            TmpCorner corner(this, i);
            (java::fr_assign(line_side, p_line->side_of(corner.get())));
        }
        if (java::fr_eq(line_side, geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(result, -1));
            break;
        }
        (java::fr_assign(result, java::lang::Math::min(result, p_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(curr_corner)))));
    }
    return java::fr_num(result);
}

geometry::planar::Side* TileShape::side_of(geometry::planar::Line* p_line) {
    bool on_the_left = java::fr_num(false);
    bool on_the_right = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        TmpCorner corner(this, i);
        geometry::planar::Side* curr_side = java::narrow<geometry::planar::Side*>(p_line->side_of(corner.get()));
        if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(on_the_right, true));
        } else         if (java::fr_eq(curr_side, geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(on_the_left, true));
        }
        if ((on_the_left && on_the_right)) {
            return java::narrow<geometry::planar::Side*>(geometry::planar::Side::COLLINEAR);
        }
    }
    geometry::planar::Side* result = nullptr;
    if (on_the_left) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::PolylineShape* TileShape::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(this->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
        (java::fr_assign(new_lines[i], this->border_line(java::fr_num(i))->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::PolylineShape*>(this->get_instance(new_lines));
}

geometry::planar::PolylineShape* TileShape::rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) {
    if (java::fr_eq(p_angle, 0)) {
        return java::narrow<geometry::planar::PolylineShape*>(this);
    }
    java::Array<geometry::planar::IntPoint*> new_corners = java::Array<geometry::planar::IntPoint*>(this->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, new_corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corner_approx(java::fr_num(i))->rotate(p_angle, p_pole)->round()));
    }
    geometry::planar::Polygon* corner_polygon = java::narrow<geometry::planar::Polygon*>(new geometry::planar::Polygon(new_corners));
    java::Array<geometry::planar::Point*> polygon_corners = corner_polygon->corner_array();
    geometry::planar::TileShape* result = nullptr;
    if ((java::fr_cmp(polygon_corners.length, 3) >= 0)) {
        (java::fr_assign(result, this->get_instance(polygon_corners)));
    } else     if (java::fr_eq(polygon_corners.length, 2)) {
        geometry::planar::Polyline* curr_polyline = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(polygon_corners));
        geometry::planar::LineSegment* curr_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(curr_polyline, 0));
        (java::fr_assign(result, curr_segment->to_simplex()));
    } else     if (java::fr_eq(polygon_corners.length, 1)) {
        (java::fr_assign(result, this->get_instance(polygon_corners[0])));
    } else {
        (java::fr_assign(result, geometry::planar::Simplex::EMPTY));
    }
    return java::narrow<geometry::planar::PolylineShape*>(result);
}

geometry::planar::PolylineShape* TileShape::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(this->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
        (java::fr_assign(new_lines[i], this->border_line(java::fr_num(i))->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::PolylineShape*>(this->get_instance(new_lines));
}

geometry::planar::PolylineShape* TileShape::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(this->border_line_count());
    for (int32_t i = 0; (java::fr_cmp(i, new_lines.length) < 0); ++i) {
        (java::fr_assign(new_lines[i], this->border_line(java::fr_num(i))->mirror_horizontal(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::PolylineShape*>(this->get_instance(new_lines));
}

int32_t TileShape::intersecting_border_line_no(geometry::planar::Point* p_from_point, geometry::planar::Direction* p_direction) {
    if (!this->contains(p_from_point)) {
        return java::fr_num(-1);
    }
    geometry::planar::FloatPoint* from_point = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float());
    geometry::planar::Line* intersection_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_from_point, p_direction));
    geometry::planar::FloatPoint* second_line_point = java::narrow<geometry::planar::FloatPoint*>(intersection_line->b->to_float());
    int32_t result = java::fr_num(-1);
    double min_distance = java::fr_num(java::lang::Float::MAX_VALUE);
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        TmpBorderLine curr_border_line(this, i);
        std::unique_ptr<geometry::planar::FloatPoint> curr_intersection(curr_border_line->intersection_approx(java::narrow<geometry::planar::Line*>(intersection_line)));
        if ((java::fr_cmp(curr_intersection->x, java::lang::Integer::MAX_VALUE) >= 0)) {
            continue;
        }
        double curr_distence = java::fr_num(curr_intersection->distance_square(java::narrow<geometry::planar::FloatPoint*>(from_point)));
        if ((java::fr_cmp(curr_distence, min_distance) < 0)) {
            bool direction_ok = java::fr_num((java::fr_eq(curr_border_line->side_of(second_line_point), geometry::planar::Side::ON_THE_LEFT) || (java::fr_cmp(second_line_point->distance_square(curr_intersection.get()), curr_distence) < 0)));
            if (direction_ok) {
                (java::fr_assign(result, i));
                (java::fr_assign(min_distance, curr_distence));
            }
        }
    }
    delete second_line_point;
    delete intersection_line->b;
    delete intersection_line;
    delete from_point;
    return java::fr_num(result);
}

java::Array<java::Array<int32_t>> TileShape::entrance_points(geometry::planar::Polyline* p_polyline) {
    java::Array<java::Array<int32_t>> result = java::nested_array<int32_t>((2 * p_polyline->arr.length), 2);
    int32_t intersection_count = java::fr_num(0);
    int32_t prev_intersection_line_no = java::fr_num(-1);
    int32_t prev_intersection_edge_no = java::fr_num(-1);
    for (int32_t line_no = 1; (java::fr_cmp(line_no, (p_polyline->arr.length - 1)) < 0); ++line_no) {
        geometry::planar::LineSegment* curr_line_seg = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(p_polyline, line_no));
        java::Array<int32_t> curr_intersections = curr_line_seg->border_intersections(java::narrow<geometry::planar::TileShape*>(this));
        delete curr_line_seg->precalculated_start_point;
        delete curr_line_seg->precalculated_end_point;
        delete curr_line_seg;
        for (int32_t i = 0; (java::fr_cmp(i, curr_intersections.length) < 0); ++i) {
            int32_t edge_no = java::fr_num(curr_intersections[i]);
            if (((!java::fr_eq(line_no, prev_intersection_line_no)) || (!java::fr_eq(edge_no, prev_intersection_edge_no)))) {
                (java::fr_assign(result[intersection_count][0], line_no));
                (java::fr_assign(result[intersection_count][1], edge_no));
                ++intersection_count;
                (java::fr_assign(prev_intersection_line_no, line_no));
                (java::fr_assign(prev_intersection_edge_no, edge_no));
            }
        }
    }
    java::Array<java::Array<int32_t>> normalized_result = java::nested_array<int32_t>(intersection_count, 2);
    for (int32_t j = 0; (java::fr_cmp(j, intersection_count) < 0); ++j) {
        for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
            (java::fr_assign(normalized_result[j][i], result[j][i]));
        }
    }
    return normalized_result;
}

java::Array<geometry::planar::Polyline*> TileShape::cutout(geometry::planar::Polyline* p_polyline) {
    java::Array<java::Array<int32_t>> intersection_no = this->entrance_points(java::narrow<geometry::planar::Polyline*>(p_polyline));
    geometry::planar::Point* first_corner = java::narrow<geometry::planar::Point*>(p_polyline->first_corner());
    bool first_corner_is_inside = java::fr_num(this->contains_inside(java::narrow<geometry::planar::Point*>(first_corner)));
    if (java::fr_eq(intersection_no.length, 0)) {
        if (first_corner_is_inside) {
            return java::Array<geometry::planar::Polyline*>(0);
        }
        java::Array<geometry::planar::Polyline*> result = java::Array<geometry::planar::Polyline*>(1);
        (java::fr_assign(result[0], p_polyline));
        return result;
    }
    java::util::Collection<geometry::planar::Polyline*>* pieces = java::narrow<java::util::Collection<geometry::planar::Polyline*>*>(new java::util::LinkedList<geometry::planar::Polyline*>());
    int32_t curr_intersection_no = java::fr_num(0);
    java::Array<int32_t> curr_intersection_tuple = intersection_no[curr_intersection_no];
    geometry::planar::Line* first_border = this->border_line(java::fr_num(curr_intersection_tuple[1]));
    geometry::planar::Point* first_intersection = java::narrow<geometry::planar::Point*>(p_polyline->arr[curr_intersection_tuple[0]]->intersection(first_border));
    // a simplex returns its own border lines, a box or octagon builds new ones
    if (java::narrow<geometry::planar::RegularTileShape*>(this) != nullptr)
        free_owned_line(first_border);
    const bool starts_before_intersection = !first_corner->equals(first_intersection);
    delete first_intersection;
    if (!first_corner_is_inside) {
        if (starts_before_intersection) {
            int32_t curr_polyline_intersection_no = java::fr_num(curr_intersection_tuple[0]);
            java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>((curr_polyline_intersection_no + 2));
            java::arraycopy(p_polyline->arr, 0, curr_lines, 0, (curr_polyline_intersection_no + 1));
            (java::fr_assign(curr_lines[(curr_polyline_intersection_no + 1)], this->border_line(java::fr_num(curr_intersection_tuple[1]))));
            geometry::planar::Polyline* curr_piece = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
            if (!curr_piece->is_empty()) {
                pieces->add(curr_piece);
            }
        }
        ++curr_intersection_no;
    }
    while ((java::fr_cmp(curr_intersection_no, (intersection_no.length - 1)) < 0)) {
            (java::fr_assign(curr_intersection_tuple, intersection_no[curr_intersection_no]));
            java::Array<int32_t> next_intersection_tuple = intersection_no[(curr_intersection_no + 1)];
            int32_t curr_intersection_no_of_polyline = java::fr_num(curr_intersection_tuple[0]);
            int32_t next_intersection_no_of_polyline = java::fr_num(next_intersection_tuple[0]);
            bool insert_piece = java::fr_num(false);
            for (int32_t i = (curr_intersection_no_of_polyline + 1); (java::fr_cmp(i, next_intersection_no_of_polyline) < 0); ++i) {
                if (this->is_outside(java::narrow<geometry::planar::Point*>(p_polyline->corner(java::fr_num(i))))) {
                    (java::fr_assign(insert_piece, true));
                    break;
                }
            }
            if (insert_piece) {
                java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>(((next_intersection_no_of_polyline - curr_intersection_no_of_polyline) + 3));
                (java::fr_assign(curr_lines[0], this->border_line(java::fr_num(curr_intersection_tuple[1]))));
                java::arraycopy(p_polyline->arr, curr_intersection_no_of_polyline, curr_lines, 1, (curr_lines.length - 2));
                (java::fr_assign(curr_lines[(curr_lines.length - 1)], this->border_line(java::fr_num(next_intersection_tuple[1]))));
                geometry::planar::Polyline* curr_piece = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
                if (!curr_piece->is_empty()) {
                    pieces->add(curr_piece);
                }
            }
            (curr_intersection_no += 2);
        }
    if ((java::fr_cmp(curr_intersection_no, (intersection_no.length - 1)) <= 0)) {
        (java::fr_assign(curr_intersection_tuple, intersection_no[curr_intersection_no]));
        int32_t curr_polyline_intersection_no = java::fr_num(curr_intersection_tuple[0]);
        java::Array<geometry::planar::Line*> curr_lines = java::Array<geometry::planar::Line*>(((p_polyline->arr.length - curr_polyline_intersection_no) + 1));
        (java::fr_assign(curr_lines[0], this->border_line(java::fr_num(curr_intersection_tuple[1]))));
        java::arraycopy(p_polyline->arr, curr_polyline_intersection_no, curr_lines, 1, (curr_lines.length - 1));
        geometry::planar::Polyline* curr_piece = java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(curr_lines));
        if (!curr_piece->is_empty()) {
            pieces->add(curr_piece);
        }
    }
    java::Array<geometry::planar::Polyline*> result = java::Array<geometry::planar::Polyline*>(pieces->size());
    java::util::Iterator<geometry::planar::Polyline*>* it = java::narrow<java::util::Iterator<geometry::planar::Polyline*>*>(pieces->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::Polyline*>(it->next())));
    }
    delete it;
    delete pieces;
    return result;
}

java::Array<geometry::planar::TileShape*> TileShape::split_to_convex() {
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(1);
    (java::fr_assign(result[0], this));
    return result;
}

java::Array<geometry::planar::TileShape*> TileShape::divide_into_sections(double p_max_section_width) {
    if (this->is_empty()) {
        java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(1);
        (java::fr_assign(result[0], this));
        return result;
    }
    java::Array<geometry::planar::TileShape*> section_boxes = this->bounding_box()->divide_into_sections(p_max_section_width);
    java::util::Collection<geometry::planar::TileShape*>* section_list = java::narrow<java::util::Collection<geometry::planar::TileShape*>*>(new java::util::LinkedList<geometry::planar::TileShape*>());
    for (int32_t i = 0; (java::fr_cmp(i, section_boxes.length) < 0); ++i) {
        geometry::planar::TileShape* curr_section = java::narrow<geometry::planar::TileShape*>(this->intersection_with_simplify(java::narrow<geometry::planar::TileShape*>(section_boxes[i])));
        if (java::fr_eq(curr_section->dimension(), 2)) {
            section_list->add(curr_section);
        }
    }
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(section_list->size());
    java::util::Iterator<geometry::planar::TileShape*>* it = java::narrow<java::util::Iterator<geometry::planar::TileShape*>*>(section_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::TileShape*>(it->next())));
    }
    return result;
}

bool TileShape::is_intersected_interiour_by(geometry::planar::LineSegment* p_line_segment) {
    geometry::planar::FloatPoint* float_start_point = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->start_point_approx());
    geometry::planar::FloatPoint* float_end_point = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->end_point_approx());
    java::Array<geometry::planar::Side*> border_line_side_of_start_point_arr = java::Array<geometry::planar::Side*>(this->border_line_count());
    java::Array<geometry::planar::Side*> border_line_side_of_end_point_arr = java::Array<geometry::planar::Side*>(border_line_side_of_start_point_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, border_line_side_of_start_point_arr.length) < 0); ++i) {
        geometry::planar::Line* curr_border_line = java::narrow<geometry::planar::Line*>(this->border_line(java::fr_num(i)));
        geometry::planar::Side* border_line_side_of_start_point = java::narrow<geometry::planar::Side*>(curr_border_line->side_of(java::narrow<geometry::planar::FloatPoint*>(float_start_point), java::fr_num(1)));
        if (java::fr_eq(border_line_side_of_start_point, geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(border_line_side_of_start_point, curr_border_line->side_of(p_line_segment->start_point())));
        }
        geometry::planar::Side* border_line_side_of_end_point = java::narrow<geometry::planar::Side*>(curr_border_line->side_of(java::narrow<geometry::planar::FloatPoint*>(float_end_point), java::fr_num(1)));
        if (java::fr_eq(border_line_side_of_end_point, geometry::planar::Side::COLLINEAR)) {
            (java::fr_assign(border_line_side_of_end_point, curr_border_line->side_of(p_line_segment->end_point())));
        }
        if (((!java::fr_eq(border_line_side_of_start_point, geometry::planar::Side::ON_THE_RIGHT)) && (!java::fr_eq(border_line_side_of_end_point, geometry::planar::Side::ON_THE_RIGHT)))) {
            return java::fr_num(false);
        }
        (java::fr_assign(border_line_side_of_start_point_arr[i], border_line_side_of_start_point));
        (java::fr_assign(border_line_side_of_end_point_arr[i], border_line_side_of_end_point));
    }
    bool start_point_is_inside = java::fr_num(true);
    for (int32_t i = 0; (java::fr_cmp(i, border_line_side_of_start_point_arr.length) < 0); ++i) {
        if ((!java::fr_eq(border_line_side_of_start_point_arr[i], geometry::planar::Side::ON_THE_RIGHT))) {
            (java::fr_assign(start_point_is_inside, false));
            break;
        }
    }
    if (start_point_is_inside) {
        return java::fr_num(true);
    }
    bool end_point_is_inside = java::fr_num(true);
    for (int32_t i = 0; (java::fr_cmp(i, border_line_side_of_end_point_arr.length) < 0); ++i) {
        if ((!java::fr_eq(border_line_side_of_end_point_arr[i], geometry::planar::Side::ON_THE_RIGHT))) {
            (java::fr_assign(end_point_is_inside, false));
            break;
        }
    }
    if (end_point_is_inside) {
        return java::fr_num(true);
    }
    geometry::planar::Line* segment_line = java::narrow<geometry::planar::Line*>(p_line_segment->get_line());
    for (int32_t i = 0; (java::fr_cmp(i, border_line_side_of_start_point_arr.length) < 0); ++i) {
        geometry::planar::Side* border_line_side_of_start_point = java::narrow<geometry::planar::Side*>(border_line_side_of_start_point_arr[i]);
        geometry::planar::Side* border_line_side_of_end_point = java::narrow<geometry::planar::Side*>(border_line_side_of_end_point_arr[i]);
        if ((!java::fr_eq(border_line_side_of_start_point, border_line_side_of_end_point))) {
            if (((java::fr_eq(border_line_side_of_start_point, geometry::planar::Side::COLLINEAR) && java::fr_eq(border_line_side_of_end_point, geometry::planar::Side::ON_THE_LEFT)) || (java::fr_eq(border_line_side_of_end_point, geometry::planar::Side::COLLINEAR) && java::fr_eq(border_line_side_of_start_point, geometry::planar::Side::ON_THE_LEFT)))) {
                continue;
            }
            geometry::planar::Side* prev_corner_side = java::narrow<geometry::planar::Side*>(segment_line->side_of(java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i))), java::fr_num(1)));
            if (java::fr_eq(prev_corner_side, geometry::planar::Side::COLLINEAR)) {
                (java::fr_assign(prev_corner_side, segment_line->side_of(this->corner(java::fr_num(i)))));
            }
            int32_t next_corner_index;
            if (java::fr_eq(i, (border_line_side_of_start_point_arr.length - 1))) {
                (java::fr_assign(next_corner_index, 0));
            } else {
                (java::fr_assign(next_corner_index, (i + 1)));
            }
            geometry::planar::Side* next_corner_side = java::narrow<geometry::planar::Side*>(segment_line->side_of(java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(next_corner_index))), java::fr_num(1)));
            if (java::fr_eq(next_corner_side, geometry::planar::Side::COLLINEAR)) {
                (java::fr_assign(next_corner_side, segment_line->side_of(this->corner(java::fr_num(next_corner_index)))));
            }
            if (((java::fr_eq(prev_corner_side, geometry::planar::Side::ON_THE_LEFT) && java::fr_eq(next_corner_side, geometry::planar::Side::ON_THE_RIGHT)) || (java::fr_eq(prev_corner_side, geometry::planar::Side::ON_THE_RIGHT) && java::fr_eq(next_corner_side, geometry::planar::Side::ON_THE_LEFT)))) {
                return java::fr_num(true);
            }
        }
    }
    return java::fr_num(false);
}
}}
