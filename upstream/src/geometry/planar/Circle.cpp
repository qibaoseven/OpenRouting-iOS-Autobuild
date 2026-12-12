#include "geometry/planar/Circle.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
void Circle::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_ptr(mark, center);
}
const char* Circle::type_name() const { return "Circle"; }
Circle::Circle(geometry::planar::IntPoint* p_center, int32_t p_radius) {
    (java::fr_assign(this->center, p_center));
    if ((java::fr_cmp(p_radius, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x6c\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x65\x67\x61\x74\x69\x76\x65\x20\x72\x61\x64\x69\x75\x73", 34));
        (java::fr_assign(this->radius, -p_radius));
    } else {
        (java::fr_assign(this->radius, p_radius));
    }
}

bool Circle::is_empty() {
    return java::fr_num(false);
}

bool Circle::is_bounded() {
    return java::fr_num(true);
}

int32_t Circle::dimension() {
    if (java::fr_eq(this->radius, 0)) {
        return java::fr_num(0);
    }
    return java::fr_num(2);
}

double Circle::circumference() {
    return java::fr_num(((2.0 * java::lang::Math::PI) * this->radius));
}

double Circle::area() {
    return java::fr_num(((java::lang::Math::PI * this->radius) * this->radius));
}

geometry::planar::FloatPoint* Circle::centre_of_gravity() {
    return java::narrow<geometry::planar::FloatPoint*>(center->to_float());
}

bool Circle::is_outside(geometry::planar::Point* p_point) {
    geometry::planar::FloatPoint* fp = java::narrow<geometry::planar::FloatPoint*>(p_point->to_float());
    return java::fr_num((java::fr_cmp(fp->distance_square(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), (static_cast<double>(this->radius) * this->radius)) > 0));
}

bool Circle::contains(geometry::planar::Point* p_point) {
    return java::fr_num(!this->is_outside(java::narrow<geometry::planar::Point*>(p_point)));
}

bool Circle::contains_inside(geometry::planar::Point* p_point) {
    geometry::planar::FloatPoint* fp = java::narrow<geometry::planar::FloatPoint*>(p_point->to_float());
    return java::fr_num((java::fr_cmp(fp->distance_square(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), (static_cast<double>(this->radius) * this->radius)) < 0));
}

bool Circle::contains_on_border(geometry::planar::Point* p_point) {
    geometry::planar::FloatPoint* fp = java::narrow<geometry::planar::FloatPoint*>(p_point->to_float());
    return java::fr_num(java::fr_eq(fp->distance_square(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), (static_cast<double>(this->radius) * this->radius)));
}

bool Circle::contains(geometry::planar::FloatPoint* p_point) {
    return java::fr_num((java::fr_cmp(p_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), (static_cast<double>(this->radius) * this->radius)) <= 0));
}

double Circle::distance(geometry::planar::FloatPoint* p_point) {
    double d = java::fr_num((p_point->distance(java::narrow<geometry::planar::FloatPoint*>(center->to_float())) - this->radius));
    return java::fr_num(java::lang::Math::max(d, 0.0));
}

double Circle::smallest_radius() {
    return java::fr_num(this->radius);
}

geometry::planar::IntBox* Circle::bounding_box() {
    int32_t llx = java::fr_num((center->x - this->radius));
    int32_t urx = java::fr_num((center->x + this->radius));
    int32_t lly = java::fr_num((center->y - this->radius));
    int32_t ury = java::fr_num((center->y + this->radius));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

geometry::planar::IntOctagon* Circle::bounding_octagon() {
    int32_t lx = java::fr_num((center->x - this->radius));
    int32_t rx = java::fr_num((center->x + this->radius));
    int32_t ly = java::fr_num((center->y - this->radius));
    int32_t uy = java::fr_num((center->y + this->radius));
    double sqrt2_minus_1 = java::fr_num((java::lang::Math::sqrt(2) - 1));
    int32_t ceil_corner_value = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((sqrt2_minus_1 * this->radius))));
    int32_t floor_corner_value = java::fr_num(static_cast<int32_t>(java::lang::Math::floor((sqrt2_minus_1 * this->radius))));
    int32_t ulx = java::fr_num((lx - (center->y + floor_corner_value)));
    int32_t lrx = java::fr_num((rx - (center->y - ceil_corner_value)));
    int32_t llx = java::fr_num((lx + (center->y - floor_corner_value)));
    int32_t urx = java::fr_num((rx + (center->y + ceil_corner_value)));
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(lx, ly, rx, uy, ulx, lrx, llx, urx));
}

geometry::planar::TileShape* Circle::bounding_tile() {
    return java::narrow<geometry::planar::TileShape*>(this->bounding_octagon());
}

geometry::planar::TileShape* Circle::bounding_tile(int32_t p_max_segment_length) {
    int32_t quadrant_division_count = java::fr_num(((this->radius / p_max_segment_length) + 1));
    if ((java::fr_cmp(quadrant_division_count, 2) <= 0)) {
        return java::narrow<geometry::planar::TileShape*>(this->bounding_octagon());
    }
    java::Array<geometry::planar::Line*> tangent_line_arr = java::Array<geometry::planar::Line*>((quadrant_division_count * 4));
    for (int32_t i = 0; (java::fr_cmp(i, quadrant_division_count) < 0); ++i) {
        geometry::planar::Vector* border_delta = nullptr;
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(border_delta, new geometry::planar::IntVector(this->radius, 0)));
        } else {
            double curr_angle = java::fr_num(((i * java::lang::Math::PI) / (2.0 * quadrant_division_count)));
            int32_t curr_x = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((java::lang::Math::sin(curr_angle) * this->radius))));
            int32_t curr_y = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil((java::lang::Math::cos(curr_angle) * this->radius))));
            (java::fr_assign(border_delta, new geometry::planar::IntVector(curr_x, curr_y)));
        }
        geometry::planar::Point* curr_a = java::narrow<geometry::planar::Point*>(this->center->translate_by(border_delta));
        geometry::planar::Point* curr_b = java::narrow<geometry::planar::Point*>(curr_a->turn_90_degree(java::fr_num(1), java::narrow<geometry::planar::Point*>(this->center)));
        geometry::planar::Direction* curr_dir = java::narrow<geometry::planar::Direction*>(geometry::planar::Direction::get_instance(java::narrow<geometry::planar::Vector*>(curr_b->difference_by(this->center))));
        geometry::planar::Line* curr_tangent = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(curr_a, curr_dir));
        (java::fr_assign(tangent_line_arr[(quadrant_division_count + i)], curr_tangent));
        (java::fr_assign(tangent_line_arr[((2 * quadrant_division_count) + i)], curr_tangent->turn_90_degree(java::fr_num(1), java::narrow<geometry::planar::IntPoint*>(this->center))));
        (java::fr_assign(tangent_line_arr[((3 * quadrant_division_count) + i)], curr_tangent->turn_90_degree(java::fr_num(2), java::narrow<geometry::planar::IntPoint*>(this->center))));
        (java::fr_assign(tangent_line_arr[i], curr_tangent->turn_90_degree(java::fr_num(3), java::narrow<geometry::planar::IntPoint*>(this->center))));
    }
    return java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(tangent_line_arr));
}

bool Circle::is_contained_in(geometry::planar::IntBox* p_box) {
    if ((java::fr_cmp(p_box->ll->x, (center->x - this->radius)) > 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_box->ll->y, (center->y - this->radius)) > 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_box->ur->x, (center->x + this->radius)) < 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_box->ur->y, (center->y + this->radius)) < 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::Area* Circle::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    geometry::planar::IntPoint* new_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(center->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    return java::narrow<geometry::planar::Area*>(new geometry::planar::Circle(new_center, this->radius));
}

geometry::planar::Area* Circle::rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) {
    geometry::planar::IntPoint* new_center = java::narrow<geometry::planar::IntPoint*>(center->to_float()->rotate(java::fr_num(p_angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))->round());
    return java::narrow<geometry::planar::Area*>(new geometry::planar::Circle(new_center, this->radius));
}

geometry::planar::Area* Circle::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    geometry::planar::IntPoint* new_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(center->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))));
    return java::narrow<geometry::planar::Area*>(new geometry::planar::Circle(new_center, this->radius));
}

geometry::planar::Area* Circle::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    geometry::planar::IntPoint* new_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(center->mirror_horizontal(java::narrow<geometry::planar::Point*>(p_pole))));
    return java::narrow<geometry::planar::Area*>(new geometry::planar::Circle(new_center, this->radius));
}

double Circle::max_width() {
    return java::fr_num((2 * this->radius));
}

double Circle::min_width() {
    return java::fr_num((2 * this->radius));
}

geometry::planar::RegularTileShape* Circle::bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_dirs->bounds(this));
}

geometry::planar::ConvexShape* Circle::offset(double p_offset) {
    double new_radius = java::fr_num((this->radius + p_offset));
    int32_t r = java::fr_num(static_cast<int32_t>(java::lang::Math::round(new_radius)));
    return java::narrow<geometry::planar::ConvexShape*>(new geometry::planar::Circle(this->center, r));
}

geometry::planar::ConvexShape* Circle::shrink(double p_offset) {
    double new_radius = java::fr_num((this->radius - p_offset));
    int32_t r = java::fr_num(java::lang::Math::max(static_cast<int32_t>(java::lang::Math::round(new_radius)), 1));
    return java::narrow<geometry::planar::ConvexShape*>(new geometry::planar::Circle(this->center, r));
}

geometry::planar::Area* Circle::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Area*>(this);
    }
    if (!(java::narrow<geometry::planar::IntVector*>(p_vector) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x6c\x65\x2e\x74\x72\x61\x6e\x73\x6c\x61\x74\x65\x5f\x62\x79\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x49\x6e\x74\x56\x65\x63\x74\x6f\x72\x73\x20\x74\x69\x6c\x6c\x20\x6e\x6f\x77", 60));
        return java::narrow<geometry::planar::Area*>(this);
    }
    geometry::planar::IntPoint* new_center = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(center->translate_by(p_vector)));
    return java::narrow<geometry::planar::Area*>(new geometry::planar::Circle(new_center, this->radius));
}

geometry::planar::FloatPoint* Circle::nearest_point_approx(geometry::planar::FloatPoint* p_point) {
    java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x6c\x65\x2e\x6e\x65\x61\x72\x65\x73\x74\x5f\x70\x6f\x69\x6e\x74\x5f\x61\x70\x70\x72\x6f\x78\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 47));
    return nullptr;
}

double Circle::border_distance(geometry::planar::FloatPoint* p_point) {
    double d = java::fr_num((p_point->distance(java::narrow<geometry::planar::FloatPoint*>(center->to_float())) - this->radius));
    return java::fr_num(java::lang::Math::abs(d));
}

geometry::planar::Shape* Circle::enlarge(double p_offset) {
    if (java::fr_eq(p_offset, 0)) {
        return java::narrow<geometry::planar::Shape*>(this);
    }
    int32_t new_radius = java::fr_num((this->radius + static_cast<int32_t>(java::lang::Math::round(p_offset))));
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::Circle(this->center, new_radius));
}

bool Circle::intersects(geometry::planar::Shape* p_other) {
    return java::fr_num(p_other->intersects(this));
}

java::Array<geometry::planar::Polyline*> Circle::cutout(geometry::planar::Polyline* p_polyline) {
    java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x6c\x65\x2e\x63\x75\x74\x6f\x75\x74\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 33));
    return {};
}

bool Circle::intersects(geometry::planar::Circle* p_other) {
    double d_square = java::fr_num((this->radius + p_other->radius));
    (d_square *= d_square);
    return java::fr_num((java::fr_cmp(center->distance_square(java::narrow<geometry::planar::IntPoint*>(p_other->center)), d_square) <= 0));
}

bool Circle::intersects(geometry::planar::IntBox* p_box) {
    return java::fr_num((java::fr_cmp(p_box->distance(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), this->radius) <= 0));
}

bool Circle::intersects(geometry::planar::IntOctagon* p_oct) {
    return java::fr_num((java::fr_cmp(p_oct->distance(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), this->radius) <= 0));
}

bool Circle::intersects(geometry::planar::Simplex* p_simplex) {
    return java::fr_num((java::fr_cmp(p_simplex->distance(java::narrow<geometry::planar::FloatPoint*>(center->to_float())), this->radius) <= 0));
}

java::Array<geometry::planar::TileShape*> Circle::split_to_convex() {
    java::Array<geometry::planar::TileShape*> result = java::Array<geometry::planar::TileShape*>(1);
    (java::fr_assign(result[0], this->bounding_tile()));
    return result;
}

geometry::planar::Shape* Circle::get_border() {
    return java::narrow<geometry::planar::Shape*>(this);
}

java::Array<geometry::planar::Shape*> Circle::get_holes() {
    return java::Array<geometry::planar::Shape*>(0);
}

java::Array<geometry::planar::FloatPoint*> Circle::corner_approx_arr() {
    return java::Array<geometry::planar::FloatPoint*>(0);
}

QString Circle::toString() {
    return this->to_string(java::fr_deref(java::util::Locale::ENGLISH));
}

QString Circle::to_string(java::util::Locale p_locale) {
    QString result = QString::fromUtf8("\x43\x69\x72\x63\x6c\x65\x3a\x20", 8);
    if (!center->equals(geometry::planar::Point::ZERO)) {
        QString center_string = (QString::fromUtf8("\x63\x65\x6e\x74\x65\x72\x20", 7) + center->toString());
        (result += center_string);
    }
    java::text::NumberFormat* nf = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_locale));
    QString radius_string = (QString::fromUtf8("\x72\x61\x64\x69\x75\x73\x20", 7) + nf->format(this->radius));
    (result += radius_string);
    return result;
}
}}
