#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
int32_t PolygonShape::seed = 99;

java::util::Random* PolygonShape::random_generator = new java::util::Random(PolygonShape::seed);

PolygonShape::PolygonShape(geometry::planar::Polygon* p_polygon) {
    this->precalculated_bounding_box = nullptr;
    this->precalculated_bounding_octagon = nullptr;
    this->precalculated_convex_pieces = nullptr;
    geometry::planar::Polygon* curr_polygon = java::narrow<geometry::planar::Polygon*>(p_polygon);
    if ((java::fr_cmp(p_polygon->winding_number_after_closing(), 0) < 0)) {
        (java::fr_assign(curr_polygon, p_polygon->revert_corners()));
    }
    java::Array<geometry::planar::Point*> curr_corners = curr_polygon->corner_array();
    int32_t last_corner_no = java::fr_num((curr_corners.length - 1));
    if ((java::fr_cmp(last_corner_no, 0) > 0)) {
        if (curr_corners[0]->equals(curr_corners[last_corner_no])) {
            --last_corner_no;
        }
    }
    bool last_point_collinear = java::fr_num(false);
    if ((java::fr_cmp(last_corner_no, 2) >= 0)) {
        (java::fr_assign(last_point_collinear, java::fr_eq(curr_corners[last_corner_no]->side_of(java::narrow<geometry::planar::Point*>(curr_corners[(last_corner_no - 1)]), java::narrow<geometry::planar::Point*>(curr_corners[0])), geometry::planar::Side::COLLINEAR)));
    }
    if (last_point_collinear) {
        --last_corner_no;
    }
    int32_t first_corner_no = java::fr_num(0);
    bool first_point_collinear = java::fr_num(false);
    if ((java::fr_cmp((last_corner_no - first_corner_no), 2) >= 0)) {
        (java::fr_assign(first_point_collinear, java::fr_eq(curr_corners[0]->side_of(java::narrow<geometry::planar::Point*>(curr_corners[1]), java::narrow<geometry::planar::Point*>(curr_corners[last_corner_no])), geometry::planar::Side::COLLINEAR)));
    }
    if (first_point_collinear) {
        ++first_corner_no;
    }
    int32_t start_corner_no = java::fr_num(first_corner_no);
    geometry::planar::FloatPoint* start_corner = java::narrow<geometry::planar::FloatPoint*>(curr_corners[start_corner_no]->to_float());
    for (int32_t i = (start_corner_no + 1); (java::fr_cmp(i, last_corner_no) <= 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(curr_corners[i]->to_float());
        if (((java::fr_cmp(curr_corner->y, start_corner->y) < 0) || (java::fr_eq(curr_corner->y, start_corner->y) && (java::fr_cmp(curr_corner->x, start_corner->x) < 0)))) {
            delete start_corner;
            (java::fr_assign(start_corner_no, i));
            (java::fr_assign(start_corner, curr_corner));
        } else {
            delete curr_corner;
        }
    }
    delete start_corner;
    int32_t new_corner_count = java::fr_num(((last_corner_no - first_corner_no) + 1));
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(new_corner_count);
    int32_t curr_corner_no = java::fr_num(0);
    for (int32_t i = start_corner_no; (java::fr_cmp(i, last_corner_no) <= 0); ++i) {
        (java::fr_assign(result[curr_corner_no], curr_corners[i]));
        ++curr_corner_no;
    }
    for (int32_t i = first_corner_no; (java::fr_cmp(i, start_corner_no) < 0); ++i) {
        (java::fr_assign(result[curr_corner_no], curr_corners[i]));
        ++curr_corner_no;
    }
    (java::fr_assign(this->corners, result));
}

PolygonShape::PolygonShape(java::Array<geometry::planar::Point*> p_corner_arr) : PolygonShape(new geometry::planar::Polygon(p_corner_arr)) {

}

PolygonShape::PolygonShape() {
    this->precalculated_bounding_box = nullptr;
    this->precalculated_bounding_octagon = nullptr;
    this->precalculated_convex_pieces = nullptr;
}

geometry::planar::Point* PolygonShape::corner(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, corners.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
        return nullptr;
    }
    return java::narrow<geometry::planar::Point*>(this->corners[p_no]);
}

int32_t PolygonShape::border_line_count() {
    return java::fr_num(corners.length);
}

bool PolygonShape::corner_is_bounded(int32_t p_no) {
    return java::fr_num(true);
}

bool PolygonShape::intersects(geometry::planar::Shape* p_shape) {
    return java::fr_num(p_shape->intersects(this));
}

bool PolygonShape::intersects(geometry::planar::Circle* p_circle) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (convex_pieces[i]->intersects(p_circle))         return java::fr_num(true);
    }
    return java::fr_num(false);
}

bool PolygonShape::intersects(geometry::planar::Simplex* p_simplex) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (convex_pieces[i]->intersects(p_simplex))         return java::fr_num(true);
    }
    return java::fr_num(false);
}

bool PolygonShape::intersects(geometry::planar::IntOctagon* p_oct) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (convex_pieces[i]->intersects(p_oct))         return java::fr_num(true);
    }
    return java::fr_num(false);
}

bool PolygonShape::intersects(geometry::planar::IntBox* p_box) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (convex_pieces[i]->intersects(p_box))         return java::fr_num(true);
    }
    return java::fr_num(false);
}

java::Array<geometry::planar::Polyline*> PolygonShape::cutout(geometry::planar::Polyline* p_polyline) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x63\x75\x74\x6f\x75\x74\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 39));
    return {};
}

geometry::planar::Shape* PolygonShape::enlarge(double p_offset) {
    if (java::fr_eq(p_offset, 0)) {
        return java::narrow<geometry::planar::Shape*>(this);
    }
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x65\x6e\x6c\x61\x72\x67\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 40));
    return nullptr;
}

double PolygonShape::border_distance(geometry::planar::FloatPoint* p_point) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x62\x6f\x72\x64\x65\x72\x5f\x64\x69\x73\x74\x61\x6e\x63\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 48));
    return java::fr_num(0);
}

double PolygonShape::smallest_radius() {
    return java::fr_num(this->border_distance(java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity())));
}

bool PolygonShape::contains(geometry::planar::FloatPoint* p_point) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (convex_pieces[i]->contains(p_point))         return java::fr_num(true);
    }
    return java::fr_num(false);
}

bool PolygonShape::contains_inside(geometry::planar::Point* p_point) {
    if (this->contains_on_border(java::narrow<geometry::planar::Point*>(p_point))) {
        return java::fr_num(false);
    }
    return java::fr_num(!this->is_outside(java::narrow<geometry::planar::Point*>(p_point)));
}

bool PolygonShape::is_outside(geometry::planar::Point* p_point) {
    java::Array<geometry::planar::TileShape*> convex_pieces = this->split_to_convex();
    for (int32_t i = 0; (java::fr_cmp(i, convex_pieces.length) < 0); ++i) {
        if (!convex_pieces[i]->is_outside(java::narrow<geometry::planar::Point*>(p_point)))         return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool PolygonShape::contains(geometry::planar::Point* p_point) {
    return java::fr_num(!this->is_outside(java::narrow<geometry::planar::Point*>(p_point)));
}

bool PolygonShape::contains_on_border(geometry::planar::Point* p_point) {
    return java::fr_num(false);
}

double PolygonShape::distance(geometry::planar::FloatPoint* p_point) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x64\x69\x73\x74\x61\x6e\x63\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 41));
    return java::fr_num(0);
}

geometry::planar::Area* PolygonShape::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Area*>(this);
    }
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corners[i]->translate_by(p_vector)));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolygonShape(new_corners));
}

geometry::planar::RegularTileShape* PolygonShape::bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_dirs->bounds(this));
}

geometry::planar::IntBox* PolygonShape::bounding_box() {
    if (java::fr_eq(this->precalculated_bounding_box, nullptr)) {
        double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double lly = java::fr_num(java::lang::Integer::MAX_VALUE);
        double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double ury = java::fr_num(java::lang::Integer::MIN_VALUE);
        for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
            geometry::planar::FloatPoint* curr = java::narrow<geometry::planar::FloatPoint*>(this->corners[i]->to_float());
            (java::fr_assign(llx, java::lang::Math::min(llx, curr->x)));
            (java::fr_assign(lly, java::lang::Math::min(lly, curr->y)));
            (java::fr_assign(urx, java::lang::Math::max(urx, curr->x)));
            (java::fr_assign(ury, java::lang::Math::max(ury, curr->y)));
        }
        geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::floor(lly))));
        geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::ceil(urx)), static_cast<int32_t>(java::lang::Math::ceil(ury))));
        (java::fr_assign(this->precalculated_bounding_box, new geometry::planar::IntBox(lower_left, upper_right)));
    }
    return java::narrow<geometry::planar::IntBox*>(this->precalculated_bounding_box);
}

geometry::planar::IntOctagon* PolygonShape::bounding_octagon() {
    if (java::fr_eq(this->precalculated_bounding_octagon, nullptr)) {
        double lx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double ly = java::fr_num(java::lang::Integer::MAX_VALUE);
        double rx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double uy = java::fr_num(java::lang::Integer::MIN_VALUE);
        double ulx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double lrx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
        for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
            geometry::planar::FloatPoint* curr = java::narrow<geometry::planar::FloatPoint*>(this->corners[i]->to_float());
            (java::fr_assign(lx, java::lang::Math::min(lx, curr->x)));
            (java::fr_assign(ly, java::lang::Math::min(ly, curr->y)));
            (java::fr_assign(rx, java::lang::Math::max(rx, curr->x)));
            (java::fr_assign(uy, java::lang::Math::max(uy, curr->y)));
            double tmp = java::fr_num((curr->x - curr->y));
            (java::fr_assign(ulx, java::lang::Math::min(ulx, tmp)));
            (java::fr_assign(lrx, java::lang::Math::max(lrx, tmp)));
            (java::fr_assign(tmp, (curr->x + curr->y)));
            (java::fr_assign(llx, java::lang::Math::min(llx, tmp)));
            (java::fr_assign(urx, java::lang::Math::max(urx, tmp)));
        }
        (java::fr_assign(this->precalculated_bounding_octagon, new geometry::planar::IntOctagon(static_cast<int32_t>(java::lang::Math::floor(lx)), static_cast<int32_t>(java::lang::Math::floor(ly)), static_cast<int32_t>(java::lang::Math::ceil(rx)), static_cast<int32_t>(java::lang::Math::ceil(uy)), static_cast<int32_t>(java::lang::Math::floor(ulx)), static_cast<int32_t>(java::lang::Math::ceil(lrx)), static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::ceil(urx)))));
    }
    return java::narrow<geometry::planar::IntOctagon*>(this->precalculated_bounding_octagon);
}

bool PolygonShape::is_comvex() {
    if ((java::fr_cmp(corners.length, 2) <= 0))     return java::fr_num(true);
    geometry::planar::Point* prev_point = java::narrow<geometry::planar::Point*>(this->corners[(corners.length - 1)]);
    geometry::planar::Point* curr_point = java::narrow<geometry::planar::Point*>(this->corners[0]);
    geometry::planar::Point* next_point = java::narrow<geometry::planar::Point*>(this->corners[1]);
    for (int32_t ind = 0; (java::fr_cmp(ind, corners.length) < 0); ++ind) {
        if (java::fr_eq(next_point->side_of(java::narrow<geometry::planar::Point*>(prev_point), java::narrow<geometry::planar::Point*>(curr_point)), geometry::planar::Side::ON_THE_RIGHT))         return java::fr_num(false);
        (java::fr_assign(prev_point, curr_point));
        (java::fr_assign(curr_point, next_point));
        if (java::fr_eq(ind, (corners.length - 2)))         (java::fr_assign(next_point, this->corners[0])); else         (java::fr_assign(next_point, this->corners[(ind + 2)]));
    }
    geometry::planar::Line* first_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(this->corners[(corners.length - 1)], this->corners[0]));
    geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(this->corners[0], this->corners[1]));
    geometry::planar::IntDirection* first_direction = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(first_line->direction()));
    geometry::planar::IntDirection* curr_direction = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(curr_line->direction()));
    double last_det = java::fr_num(first_direction->determinant(java::narrow<geometry::planar::IntDirection*>(curr_direction)));
    for (int32_t ind2 = 2; (java::fr_cmp(ind2, corners.length) < 0); ++ind2) {
        (java::fr_assign(curr_line, new geometry::planar::Line(curr_line->b, this->corners[ind2])));
        (java::fr_assign(curr_direction, java::narrow<geometry::planar::IntDirection*>(curr_line->direction())));
        double curr_det = java::fr_num(first_direction->determinant(java::narrow<geometry::planar::IntDirection*>(curr_direction)));
        if (((java::fr_cmp(last_det, 0) <= 0) && (java::fr_cmp(curr_det, 0) > 0)))         return java::fr_num(false);
        (java::fr_assign(last_det, curr_det));
    }
    return java::fr_num(true);
}

geometry::planar::PolygonShape* PolygonShape::convex_hull() {
    if ((java::fr_cmp(corners.length, 2) <= 0))     return java::narrow<geometry::planar::PolygonShape*>(this);
    geometry::planar::Point* prev_point = java::narrow<geometry::planar::Point*>(this->corners[(corners.length - 1)]);
    geometry::planar::Point* curr_point = java::narrow<geometry::planar::Point*>(this->corners[0]);
    geometry::planar::Point* next_point = nullptr;
    for (int32_t ind = 0; (java::fr_cmp(ind, corners.length) < 0); ++ind) {
        if (java::fr_eq(ind, (corners.length - 1))) {
            (java::fr_assign(next_point, this->corners[0]));
        } else {
            (java::fr_assign(next_point, this->corners[(ind + 1)]));
        }
        if ((!java::fr_eq(next_point->side_of(java::narrow<geometry::planar::Point*>(prev_point), java::narrow<geometry::planar::Point*>(curr_point)), geometry::planar::Side::ON_THE_LEFT))) {
            java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>((corners.length - 1));
            for (int32_t i = 0; (java::fr_cmp(i, ind) < 0); ++i) {
                (java::fr_assign(new_corners[i], this->corners[i]));
            }
            for (int32_t i = ind; (java::fr_cmp(i, new_corners.length) < 0); ++i) {
                (java::fr_assign(new_corners[i], this->corners[(i + 1)]));
            }
            geometry::planar::PolygonShape* result = java::narrow<geometry::planar::PolygonShape*>(new geometry::planar::PolygonShape(new_corners));
            return java::narrow<geometry::planar::PolygonShape*>(result->convex_hull());
        }
        (java::fr_assign(prev_point, curr_point));
        (java::fr_assign(curr_point, next_point));
    }
    return java::narrow<geometry::planar::PolygonShape*>(this);
}

geometry::planar::TileShape* PolygonShape::bounding_tile() {
    geometry::planar::PolygonShape* hull = java::narrow<geometry::planar::PolygonShape*>(this->convex_hull());
    java::Array<geometry::planar::Line*> bounding_lines = java::Array<geometry::planar::Line*>(hull->corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, (bounding_lines.length - 1)) < 0); ++i) {
        (java::fr_assign(bounding_lines[i], new geometry::planar::Line(hull->corners[i], hull->corners[(i + 1)])));
    }
    (java::fr_assign(bounding_lines[(bounding_lines.length - 1)], new geometry::planar::Line(hull->corners[(hull->corners.length - 1)], hull->corners[0])));
    return java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(bounding_lines));
}

double PolygonShape::area() {
    if ((java::fr_cmp(this->dimension(), 2) <= 0)) {
        return java::fr_num(0);
    }
    double result = java::fr_num(0);
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(this->corners[(corners.length - 2)]->to_float());
    geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corners[(corners.length - 1)]->to_float());
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(this->corners[i]->to_float());
        (result += (curr_corner->x * (next_corner->y - prev_corner->y)));
        (java::fr_assign(prev_corner, curr_corner));
        (java::fr_assign(curr_corner, next_corner));
    }
    (java::fr_assign(result, (0.5 * java::lang::Math::abs(result))));
    return java::fr_num(result);
}

int32_t PolygonShape::dimension() {
    if (java::fr_eq(corners.length, 0))     return java::fr_num(-1);
    if (java::fr_eq(corners.length, 1))     return java::fr_num(0);
    if (java::fr_eq(corners.length, 2))     return java::fr_num(1);
    return java::fr_num(2);
}

bool PolygonShape::is_bounded() {
    return java::fr_num(true);
}

bool PolygonShape::is_empty() {
    return java::fr_num(java::fr_eq(corners.length, 0));
}

geometry::planar::Line* PolygonShape::border_line(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, corners.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 41));
        return nullptr;
    }
    geometry::planar::Point* next_corner = nullptr;
    if (java::fr_eq(p_no, (corners.length - 1))) {
        (java::fr_assign(next_corner, this->corners[0]));
    } else {
        (java::fr_assign(next_corner, this->corners[(p_no + 1)]));
    }
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(this->corners[p_no], next_corner));
}

geometry::planar::FloatPoint* PolygonShape::nearest_point_approx(geometry::planar::FloatPoint* p_from_point) {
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

geometry::planar::Area* PolygonShape::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corners[i]->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolygonShape(new_corners));
}

geometry::planar::Area* PolygonShape::rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) {
    if (java::fr_eq(p_angle, 0)) {
        return java::narrow<geometry::planar::Area*>(this);
    }
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corners[i]->to_float()->rotate(java::fr_num(p_angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))->round()));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolygonShape(new_corners));
}

geometry::planar::Area* PolygonShape::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corners[i]->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolygonShape(new_corners));
}

geometry::planar::Area* PolygonShape::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Point*> new_corners = java::Array<geometry::planar::Point*>(corners.length);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corners[i]->mirror_horizontal(java::narrow<geometry::planar::Point*>(p_pole))));
    }
    return java::narrow<geometry::planar::Area*>(new geometry::planar::PolygonShape(new_corners));
}

java::Array<geometry::planar::TileShape*> PolygonShape::split_to_convex() {
    if (java::fr_eq(this->precalculated_convex_pieces, nullptr)) {
        random_generator->setSeed(this->seed);
        java::util::Collection<geometry::planar::PolygonShape*>* convex_pieces = java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(this->split_to_convex_recu());
        if (java::fr_eq(convex_pieces, nullptr)) {
            return {};
        }
        (java::fr_assign(this->precalculated_convex_pieces, java::Array<geometry::planar::TileShape*>(convex_pieces->size())));
        java::util::Iterator<geometry::planar::PolygonShape*>* it = java::narrow<java::util::Iterator<geometry::planar::PolygonShape*>*>(convex_pieces->iterator());
        for (int32_t i = 0; (java::fr_cmp(i, precalculated_convex_pieces.length) < 0); ++i) {
            geometry::planar::PolygonShape* curr_piece = java::narrow<geometry::planar::PolygonShape*>(java::narrow<geometry::planar::PolygonShape*>(it->next()));
            (java::fr_assign(this->precalculated_convex_pieces[i], geometry::planar::TileShape::get_instance(curr_piece->corners)));
        }
    }
    return this->precalculated_convex_pieces;
}

java::util::Collection<geometry::planar::PolygonShape*>* PolygonShape::split_to_convex_recu() {
    int32_t start_corner_no = java::fr_num(random_generator->nextInt(corners.length));
    geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(this->corners[start_corner_no]);
    geometry::planar::Point* prev_corner = nullptr;
    if ((!java::fr_eq(start_corner_no, 0)))     (java::fr_assign(prev_corner, this->corners[(start_corner_no - 1)])); else     (java::fr_assign(prev_corner, this->corners[(corners.length - 1)]));
    geometry::planar::Point* next_corner = nullptr;
    int32_t concave_corner_no = java::fr_num(-1);
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        if ((java::fr_cmp(start_corner_no, (corners.length - 1)) < 0))         (java::fr_assign(next_corner, this->corners[(start_corner_no + 1)])); else         (java::fr_assign(next_corner, this->corners[0]));
        if (java::fr_eq(next_corner->side_of(java::narrow<geometry::planar::Point*>(prev_corner), java::narrow<geometry::planar::Point*>(curr_corner)), geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(concave_corner_no, start_corner_no));
            break;
        }
        (java::fr_assign(prev_corner, curr_corner));
        (java::fr_assign(curr_corner, next_corner));
        (java::fr_assign(start_corner_no, java::fr_mod((start_corner_no + 1), corners.length)));
    }
    java::util::Collection<geometry::planar::PolygonShape*>* result = java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(new java::util::LinkedList<geometry::planar::PolygonShape*>());
    if ((java::fr_cmp(concave_corner_no, 0) < 0)) {
        result->add(this);
        return java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(result);
    }
    geometry::planar::PolygonShape_DivisionPoint* d = java::narrow<geometry::planar::PolygonShape_DivisionPoint*>(new geometry::planar::PolygonShape_DivisionPoint(this, concave_corner_no));
    if (java::fr_eq(d->projection, nullptr)) {
        return nullptr;
    }
    int32_t corner_count = java::fr_num((d->corner_no_after_projection - concave_corner_no));
    if ((java::fr_cmp(corner_count, 0) < 0))     (corner_count += corners.length);
    ++corner_count;
    java::Array<geometry::planar::Point*> first_arr = java::Array<geometry::planar::Point*>(corner_count);
    int32_t corner_ind = java::fr_num(concave_corner_no);
    for (int32_t i = 0; (java::fr_cmp(i, (corner_count - 1)) < 0); ++i) {
        (java::fr_assign(first_arr[i], this->corners[corner_ind]));
        (java::fr_assign(corner_ind, java::fr_mod((corner_ind + 1), corners.length)));
    }
    (java::fr_assign(first_arr[(corner_count - 1)], d->projection->round()));
    geometry::planar::PolygonShape* first_piece = java::narrow<geometry::planar::PolygonShape*>(new geometry::planar::PolygonShape(first_arr));
    (java::fr_assign(corner_count, (concave_corner_no - d->corner_no_after_projection)));
    if ((java::fr_cmp(corner_count, 0) < 0))     (corner_count += corners.length);
    (corner_count += 2);
    java::Array<geometry::planar::Point*> last_arr = java::Array<geometry::planar::Point*>(corner_count);
    (java::fr_assign(last_arr[0], d->projection->round()));
    (java::fr_assign(corner_ind, d->corner_no_after_projection));
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) < 0); ++i) {
        (java::fr_assign(last_arr[i], this->corners[corner_ind]));
        (java::fr_assign(corner_ind, java::fr_mod((corner_ind + 1), corners.length)));
    }
    geometry::planar::PolygonShape* last_piece = java::narrow<geometry::planar::PolygonShape*>(new geometry::planar::PolygonShape(last_arr));
    java::util::Collection<geometry::planar::PolygonShape*>* c1 = java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(first_piece->split_to_convex_recu());
    if (java::fr_eq(c1, nullptr))     return nullptr;
    java::util::Collection<geometry::planar::PolygonShape*>* c2 = java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(last_piece->split_to_convex_recu());
    if (java::fr_eq(c2, nullptr))     return nullptr;
    result->addAll(c1);
    result->addAll(c2);
    return java::narrow<java::util::Collection<geometry::planar::PolygonShape*>*>(result);
}

PolygonShape_DivisionPoint::PolygonShape_DivisionPoint(geometry::planar::PolygonShape* p_this$0, int32_t p_concave_corner_no) : this$0(p_this$0) {
    geometry::planar::FloatPoint* concave_corner = java::narrow<geometry::planar::FloatPoint*>(this$0->corners[p_concave_corner_no]->to_float());
    geometry::planar::FloatPoint* before_concave_corner = nullptr;
    if ((!java::fr_eq(p_concave_corner_no, 0)))     (java::fr_assign(before_concave_corner, this$0->corners[(p_concave_corner_no - 1)]->to_float())); else     (java::fr_assign(before_concave_corner, this$0->corners[(this$0->corners.length - 1)]->to_float()));
    geometry::planar::FloatPoint* after_concave_corner = nullptr;
    if (java::fr_eq(p_concave_corner_no, (this$0->corners.length - 1)))     (java::fr_assign(after_concave_corner, this$0->corners[0]->to_float())); else     (java::fr_assign(after_concave_corner, this$0->corners[(p_concave_corner_no + 1)]->to_float()));
    bool search_right = java::fr_num(((java::fr_cmp(before_concave_corner->y, concave_corner->y) > 0) || (java::fr_cmp(concave_corner->y, after_concave_corner->y) > 0)));
    bool search_left = java::fr_num(((java::fr_cmp(before_concave_corner->y, concave_corner->y) < 0) || (java::fr_cmp(concave_corner->y, after_concave_corner->y) < 0)));
    bool search_up = java::fr_num(((java::fr_cmp(before_concave_corner->x, concave_corner->x) < 0) || (java::fr_cmp(concave_corner->x, after_concave_corner->x) < 0)));
    bool search_down = java::fr_num(((java::fr_cmp(before_concave_corner->x, concave_corner->x) > 0) || (java::fr_cmp(concave_corner->x, after_concave_corner->x) > 0)));
    double min_projection_dist = java::fr_num(java::lang::Integer::MAX_VALUE);
    geometry::planar::FloatPoint* min_projection = nullptr;
    int32_t corner_no_after_min_projection = java::fr_num(0);
    int32_t corner_no_after_curr_projection = java::fr_num(java::fr_mod((p_concave_corner_no + 2), this$0->corners.length));
    geometry::planar::Point* corner_before_curr_projection = nullptr;
    if ((!java::fr_eq(corner_no_after_curr_projection, 0)))     (java::fr_assign(corner_before_curr_projection, this$0->corners[(corner_no_after_curr_projection - 1)])); else     (java::fr_assign(corner_before_curr_projection, this$0->corners[(this$0->corners.length - 1)]));
    geometry::planar::FloatPoint* corner_before_projection_approx = java::narrow<geometry::planar::FloatPoint*>(corner_before_curr_projection->to_float());
    double curr_dist;
    int32_t loop_end = java::fr_num((this$0->corners.length - 2));
    for (int32_t i = 0; (java::fr_cmp(i, loop_end) < 0); ++i) {
        geometry::planar::Point* corner_after_curr_projection = java::narrow<geometry::planar::Point*>(this$0->corners[corner_no_after_curr_projection]);
        geometry::planar::FloatPoint* corner_after_projection_approx = java::narrow<geometry::planar::FloatPoint*>(corner_after_curr_projection->to_float());
        if ((!java::fr_eq(corner_before_projection_approx->y, corner_after_projection_approx->y))) {
            double min_y;
            double max_y;
            if ((java::fr_cmp(corner_after_projection_approx->y, corner_before_projection_approx->y) > 0)) {
                (java::fr_assign(min_y, corner_before_projection_approx->y));
                (java::fr_assign(max_y, corner_after_projection_approx->y));
            } else {
                (java::fr_assign(min_y, corner_after_projection_approx->y));
                (java::fr_assign(max_y, corner_before_projection_approx->y));
            }
            if (((java::fr_cmp(concave_corner->y, min_y) >= 0) && (java::fr_cmp(concave_corner->y, max_y) <= 0))) {
                geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(corner_before_curr_projection, corner_after_curr_projection));
                double x_intersect = java::fr_num(curr_line->function_in_y_value_approx(java::fr_num(concave_corner->y)));
                (java::fr_assign(curr_dist, java::lang::Math::abs((x_intersect - concave_corner->x))));
                bool projection_ok = java::fr_num(((java::fr_cmp(curr_dist, min_projection_dist) < 0) && (((search_right && (java::fr_cmp(x_intersect, concave_corner->x) > 0)) && (java::fr_cmp(concave_corner->y, corner_after_projection_approx->y) <= 0)) || ((search_left && (java::fr_cmp(x_intersect, concave_corner->x) < 0)) && (java::fr_cmp(concave_corner->y, corner_after_projection_approx->y) >= 0)))));
                if (projection_ok) {
                    (java::fr_assign(min_projection_dist, curr_dist));
                    (java::fr_assign(corner_no_after_min_projection, corner_no_after_curr_projection));
                    (java::fr_assign(min_projection, new geometry::planar::FloatPoint(x_intersect, concave_corner->y)));
                }
            }
        }
        if ((!java::fr_eq(corner_before_projection_approx->x, corner_after_projection_approx->x))) {
            double min_x;
            double max_x;
            if ((java::fr_cmp(corner_after_projection_approx->x, corner_before_projection_approx->x) > 0)) {
                (java::fr_assign(min_x, corner_before_projection_approx->x));
                (java::fr_assign(max_x, corner_after_projection_approx->x));
            } else {
                (java::fr_assign(min_x, corner_after_projection_approx->x));
                (java::fr_assign(max_x, corner_before_projection_approx->x));
            }
            if (((java::fr_cmp(concave_corner->x, min_x) >= 0) && (java::fr_cmp(concave_corner->x, max_x) <= 0))) {
                geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(corner_before_curr_projection, corner_after_curr_projection));
                double y_intersect = java::fr_num(curr_line->function_value_approx(java::fr_num(concave_corner->x)));
                (java::fr_assign(curr_dist, java::lang::Math::abs((y_intersect - concave_corner->y))));
                bool projection_ok = java::fr_num(((java::fr_cmp(curr_dist, min_projection_dist) < 0) && (((search_up && (java::fr_cmp(y_intersect, concave_corner->y) > 0)) && (java::fr_cmp(concave_corner->x, corner_after_projection_approx->x) >= 0)) || ((search_down && (java::fr_cmp(y_intersect, concave_corner->y) < 0)) && (java::fr_cmp(concave_corner->x, corner_after_projection_approx->x) <= 0)))));
                if (projection_ok) {
                    (java::fr_assign(min_projection_dist, curr_dist));
                    (java::fr_assign(corner_no_after_min_projection, corner_no_after_curr_projection));
                    (java::fr_assign(min_projection, new geometry::planar::FloatPoint(concave_corner->x, y_intersect)));
                }
            }
        }
        (java::fr_assign(corner_before_curr_projection, corner_after_curr_projection));
        (java::fr_assign(corner_before_projection_approx, corner_after_projection_approx));
        if (java::fr_eq(corner_no_after_curr_projection, (this$0->corners.length - 1))) {
            (java::fr_assign(corner_no_after_curr_projection, 0));
        } else {
            ++corner_no_after_curr_projection;
        }
    }
    if (java::fr_eq(min_projection_dist, java::lang::Integer::MAX_VALUE)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x53\x68\x61\x70\x65\x2e\x44\x69\x76\x69\x73\x69\x6f\x6e\x50\x6f\x69\x6e\x74\x3a\x20\x70\x72\x6f\x6a\x65\x63\x74\x69\x6f\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 48));
    }
    (java::fr_assign(this->projection, min_projection));
    (java::fr_assign(this->corner_no_after_projection, corner_no_after_min_projection));
}
}}
