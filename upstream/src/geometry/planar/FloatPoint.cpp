#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
geometry::planar::FloatPoint* FloatPoint::ZERO = new geometry::planar::FloatPoint(0, 0);

FloatPoint::FloatPoint(double p_x, double p_y) {
    (java::fr_assign(this->x, p_x));
    (java::fr_assign(this->y, p_y));
}

FloatPoint::FloatPoint(geometry::planar::IntPoint* p_pt) {
    (java::fr_assign(this->x, p_pt->x));
    (java::fr_assign(this->y, p_pt->y));
}

double FloatPoint::size_square() {
    return java::fr_num(((this->x * this->x) + (this->y * this->y)));
}

double FloatPoint::size() {
    return java::fr_num(java::lang::Math::sqrt(this->size_square()));
}

double FloatPoint::distance_square(geometry::planar::FloatPoint* p_other) {
    double dx = java::fr_num((p_other->x - this->x));
    double dy = java::fr_num((p_other->y - this->y));
    return java::fr_num(((dx * dx) + (dy * dy)));
}

double FloatPoint::distance(geometry::planar::FloatPoint* p_other) {
    return java::fr_num(java::lang::Math::sqrt(this->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_other))));
}

double FloatPoint::weighted_distance(geometry::planar::FloatPoint* p_other, double p_horizontal_weight, double p_vertical_weight) {
    double delta_x = java::fr_num((this->x - p_other->x));
    double delta_y = java::fr_num((this->y - p_other->y));
    (delta_x *= p_horizontal_weight);
    (delta_y *= p_vertical_weight);
    double result = java::fr_num(java::lang::Math::sqrt(((delta_x * delta_x) + (delta_y * delta_y))));
    return java::fr_num(result);
}

geometry::planar::IntPoint* FloatPoint::round() {
    return java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::round(this->x)), static_cast<int32_t>(java::lang::Math::round(this->y))));
}

geometry::planar::IntPoint* FloatPoint::round_to_the_right(geometry::planar::Direction* p_dir) {
    geometry::planar::FloatPoint* dir = java::narrow<geometry::planar::FloatPoint*>(p_dir->get_vector()->to_float());
    int32_t rounded_x;
    if ((java::fr_cmp(dir->y, 0) > 0)) {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::ceil(this->x))));
    } else     if ((java::fr_cmp(dir->y, 0) < 0)) {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::floor(this->x))));
    } else {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::round(this->x))));
    }
    int32_t rounded_y;
    if ((java::fr_cmp(dir->x, 0) > 0)) {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::floor(this->y))));
    } else     if ((java::fr_cmp(dir->x, 0) < 0)) {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::ceil(this->y))));
    } else {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::round(this->y))));
    }
    return java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(rounded_x, rounded_y));
}

geometry::planar::IntPoint* FloatPoint::round_to_grid(int32_t p_horizontal_grid, int32_t p_vertical_grid) {
    double rounded_x;
    if ((java::fr_cmp(p_horizontal_grid, 0) > 0)) {
        (java::fr_assign(rounded_x, (java::lang::Math::rint((this->x / p_horizontal_grid)) * p_horizontal_grid)));
    } else {
        (java::fr_assign(rounded_x, this->x));
    }
    double rounded_y;
    if ((java::fr_cmp(p_vertical_grid, 0) > 0)) {
        (java::fr_assign(rounded_y, (java::lang::Math::rint((this->y / p_vertical_grid)) * p_vertical_grid)));
    } else {
        (java::fr_assign(rounded_y, this->y));
    }
    return java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(rounded_x), static_cast<int32_t>(rounded_y)));
}

geometry::planar::IntPoint* FloatPoint::round_to_the_left(geometry::planar::Direction* p_dir) {
    geometry::planar::FloatPoint* dir = java::narrow<geometry::planar::FloatPoint*>(p_dir->get_vector()->to_float());
    int32_t rounded_x;
    if ((java::fr_cmp(dir->y, 0) > 0)) {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::floor(this->x))));
    } else     if ((java::fr_cmp(dir->y, 0) < 0)) {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::ceil(this->x))));
    } else {
        (java::fr_assign(rounded_x, static_cast<int32_t>(java::lang::Math::round(this->x))));
    }
    int32_t rounded_y;
    if ((java::fr_cmp(dir->x, 0) > 0)) {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::ceil(this->y))));
    } else     if ((java::fr_cmp(dir->x, 0) < 0)) {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::floor(this->y))));
    } else {
        (java::fr_assign(rounded_y, static_cast<int32_t>(java::lang::Math::round(this->y))));
    }
    return java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(rounded_x, rounded_y));
}

geometry::planar::FloatPoint* FloatPoint::add(geometry::planar::FloatPoint* p_other) {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((this->x + p_other->x), (this->y + p_other->y)));
}

geometry::planar::FloatPoint* FloatPoint::substract(geometry::planar::FloatPoint* p_other) {
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((this->x - p_other->x), (this->y - p_other->y)));
}

geometry::planar::FloatPoint* FloatPoint::projection_approx(geometry::planar::Line* p_line) {
    geometry::planar::FloatPoint* fa = java::narrow<geometry::planar::FloatPoint*>(p_line->a->to_float());
    geometry::planar::FloatPoint* fb = java::narrow<geometry::planar::FloatPoint*>(p_line->b->to_float());
    geometry::planar::FloatLine* line = java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(fa, fb));
    geometry::planar::FloatPoint* result = java::narrow<geometry::planar::FloatPoint*>(line->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(this)));
    delete line;
    if (result != fa)
        delete fa;
    if (result != fb)
        delete fb;
    return result;
}

double FloatPoint::scalar_product(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2) {
    if ((java::fr_eq(p_1, nullptr) || java::fr_eq(p_2, nullptr))) {
        java::lang::System::out.println(QString::fromUtf8("\x46\x6c\x6f\x61\x74\x50\x6f\x69\x6e\x74\x2e\x73\x63\x61\x6c\x61\x72\x5f\x70\x72\x6f\x64\x75\x63\x74\x3a\x20\x70\x61\x72\x61\x6d\x65\x74\x65\x72\x20\x70\x6f\x69\x6e\x74\x20\x69\x73\x20\x6e\x75\x6c\x6c", 50));
        return java::fr_num(0);
    }
    double dx_1 = java::fr_num((p_1->x - this->x));
    double dx_2 = java::fr_num((p_2->x - this->x));
    double dy_1 = java::fr_num((p_1->y - this->y));
    double dy_2 = java::fr_num((p_2->y - this->y));
    return java::fr_num(((dx_1 * dx_2) + (dy_1 * dy_2)));
}

geometry::planar::FloatPoint* FloatPoint::change_size(double p_new_size) {
    if ((java::fr_eq(this->x, 0) && java::fr_eq(this->y, 0))) {
        return java::narrow<geometry::planar::FloatPoint*>(this);
    }
    double length = java::fr_num(java::lang::Math::sqrt(((this->x * this->x) + (this->y * this->y))));
    double new_x = java::fr_num(((this->x * p_new_size) / length));
    double new_y = java::fr_num(((this->y * p_new_size) / length));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(new_x, new_y));
}

geometry::planar::FloatPoint* FloatPoint::change_length(geometry::planar::FloatPoint* p_to_point, double p_new_length) {
    double dx = java::fr_num((p_to_point->x - this->x));
    double dy = java::fr_num((p_to_point->y - this->y));
    if ((java::fr_eq(dx, 0) && java::fr_eq(dy, 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x74\x50\x6f\x69\x6e\x74\x2e\x63\x68\x61\x6e\x67\x65\x5f\x6c\x65\x6e\x67\x74\x68\x3a\x20\x50\x6f\x69\x6e\x74\x73\x20\x61\x72\x65\x20\x65\x71\x75\x61\x6c", 40));
        return java::narrow<geometry::planar::FloatPoint*>(p_to_point);
    }
    double length = java::fr_num(java::lang::Math::sqrt(((dx * dx) + (dy * dy))));
    double new_x = java::fr_num((this->x + ((dx * p_new_length) / length)));
    double new_y = java::fr_num((this->y + ((dy * p_new_length) / length)));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(new_x, new_y));
}

geometry::planar::FloatPoint* FloatPoint::middle_point(geometry::planar::FloatPoint* p_to_point) {
    if (java::fr_eq(p_to_point, this)) {
        return java::narrow<geometry::planar::FloatPoint*>(this);
    }
    double middle_x = java::fr_num((0.5 * (this->x + p_to_point->x)));
    double middle_y = java::fr_num((0.5 * (this->y + p_to_point->y)));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(middle_x, middle_y));
}

geometry::planar::Side* FloatPoint::side_of(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2) {
    double d21_x = java::fr_num((p_2->x - p_1->x));
    double d21_y = java::fr_num((p_2->y - p_1->y));
    double d01_x = java::fr_num((this->x - p_1->x));
    double d01_y = java::fr_num((this->y - p_1->y));
    double determinant = java::fr_num(((d21_x * d01_y) - (d21_y * d01_x)));
    return java::narrow<geometry::planar::Side*>(geometry::planar::Side::of(java::fr_num(determinant)));
}

geometry::planar::FloatPoint* FloatPoint::rotate(double p_angle, geometry::planar::FloatPoint* p_pole) {
    if (java::fr_eq(p_angle, 0)) {
        return java::narrow<geometry::planar::FloatPoint*>(this);
    }
    double dx = java::fr_num((this->x - p_pole->x));
    double dy = java::fr_num((this->y - p_pole->y));
    double sin_angle = java::fr_num(java::lang::Math::sin(p_angle));
    double cos_angle = java::fr_num(java::lang::Math::cos(p_angle));
    double new_dx = java::fr_num(((dx * cos_angle) - (dy * sin_angle)));
    double new_dy = java::fr_num(((dx * sin_angle) + (dy * cos_angle)));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint((p_pole->x + new_dx), (p_pole->y + new_dy)));
}

geometry::planar::FloatPoint* FloatPoint::turn_90_degree(int32_t p_factor) {
    int32_t n = java::fr_num(p_factor);
    while ((java::fr_cmp(n, 0) < 0)) {
            (n += 4);
        }
    while ((java::fr_cmp(n, 4) >= 0)) {
            (n -= 4);
        }
    double new_x;
    double new_y;
    {
      auto __fr_sw = (n);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(new_x, this->x));
    (java::fr_assign(new_y, this->y));
            }
        break;
      case 1: {
    (java::fr_assign(new_x, -this->y));
    (java::fr_assign(new_y, this->x));
            }
        break;
      case 2: {
    (java::fr_assign(new_x, -this->x));
    (java::fr_assign(new_y, -this->y));
            }
        break;
      case 3: {
    (java::fr_assign(new_x, this->y));
    (java::fr_assign(new_y, -this->x));
            }
        break;
      default: {
    (java::fr_assign(new_x, 0));
    (java::fr_assign(new_y, 0));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(new_x, new_y));
}

geometry::planar::FloatPoint* FloatPoint::turn_90_degree(int32_t p_factor, geometry::planar::FloatPoint* p_pole) {
    geometry::planar::FloatPoint* diff = java::narrow<geometry::planar::FloatPoint*>(this->substract(java::narrow<geometry::planar::FloatPoint*>(p_pole)));
    geometry::planar::FloatPoint* v = diff->turn_90_degree(java::fr_num(p_factor));
    delete diff;
    geometry::planar::FloatPoint* result = p_pole->add(v);
    delete v;
    return result;
}

bool FloatPoint::is_contained_in_box(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2, double p_tolerance) {
    double min_x;
    double max_x;
    if ((java::fr_cmp(p_1->x, p_2->x) < 0)) {
        (java::fr_assign(min_x, p_1->x));
        (java::fr_assign(max_x, p_2->x));
    } else {
        (java::fr_assign(min_x, p_2->x));
        (java::fr_assign(max_x, p_1->x));
    }
    if (((java::fr_cmp(this->x, (min_x - p_tolerance)) < 0) || (java::fr_cmp(this->x, (max_x + p_tolerance)) > 0))) {
        return java::fr_num(false);
    }
    double min_y;
    double max_y;
    if ((java::fr_cmp(p_1->y, p_2->y) < 0)) {
        (java::fr_assign(min_y, p_1->y));
        (java::fr_assign(max_y, p_2->y));
    } else {
        (java::fr_assign(min_y, p_2->y));
        (java::fr_assign(max_y, p_1->y));
    }
    return java::fr_num(((java::fr_cmp(this->y, (min_y - p_tolerance)) >= 0) && (java::fr_cmp(this->y, (max_y + p_tolerance)) <= 0)));
}

geometry::planar::IntBox* FloatPoint::bounding_box() {
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::floor(this->x)), static_cast<int32_t>(java::lang::Math::floor(this->y))));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::ceil(this->x)), static_cast<int32_t>(java::lang::Math::ceil(this->y))));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(lower_left, upper_right));
}

java::Array<geometry::planar::FloatPoint*> FloatPoint::tangential_points(geometry::planar::FloatPoint* p_to_point, double p_distance) {
    double dx = java::fr_num(java::lang::Math::abs((this->x - p_to_point->x)));
    double dy = java::fr_num(java::lang::Math::abs((this->y - p_to_point->y)));
    bool situation_turned = java::fr_num((java::fr_cmp(dy, dx) > 0));
    geometry::planar::FloatPoint* pole = nullptr;
    geometry::planar::FloatPoint* circle_center = nullptr;
    if (situation_turned) {
        (java::fr_assign(pole, new geometry::planar::FloatPoint(-this->y, this->x)));
        (java::fr_assign(circle_center, new geometry::planar::FloatPoint(-p_to_point->y, p_to_point->x)));
    } else {
        (java::fr_assign(pole, this));
        (java::fr_assign(circle_center, p_to_point));
    }
    (java::fr_assign(dx, (pole->x - circle_center->x)));
    (java::fr_assign(dy, (pole->y - circle_center->y)));
    double dx_square = java::fr_num((dx * dx));
    double dy_square = java::fr_num((dy * dy));
    double dist_square = java::fr_num((dx_square + dy_square));
    double radius_square = java::fr_num((p_distance * p_distance));
    double discriminant = java::fr_num(((radius_square * dy_square) - ((radius_square - dx_square) * dist_square)));
    if ((java::fr_cmp(discriminant, 0) <= 0)) {
        return java::Array<geometry::planar::FloatPoint*>(0);
    }
    double square_root = java::fr_num(java::lang::Math::sqrt(discriminant));
    java::Array<geometry::planar::FloatPoint*> result = java::Array<geometry::planar::FloatPoint*>(2);
    double a1 = java::fr_num((radius_square * dy));
    double dy1 = java::fr_num(((a1 + (p_distance * square_root)) / dist_square));
    double dy2 = java::fr_num(((a1 - (p_distance * square_root)) / dist_square));
    double first_point_y = java::fr_num((dy1 + circle_center->y));
    double first_point_x = java::fr_num((((radius_square - (dy * dy1)) / dx) + circle_center->x));
    double second_point_y = java::fr_num((dy2 + circle_center->y));
    double second_point_x = java::fr_num((((radius_square - (dy * dy2)) / dx) + circle_center->x));
    if (situation_turned) {
        (java::fr_assign(result[0], new geometry::planar::FloatPoint(first_point_y, -first_point_x)));
        (java::fr_assign(result[1], new geometry::planar::FloatPoint(second_point_y, -second_point_x)));
    } else {
        (java::fr_assign(result[0], new geometry::planar::FloatPoint(first_point_x, first_point_y)));
        (java::fr_assign(result[1], new geometry::planar::FloatPoint(second_point_x, second_point_y)));
    }
    return result;
}

geometry::planar::FloatPoint* FloatPoint::left_tangential_point(geometry::planar::FloatPoint* p_to_point, double p_distance) {
    if (java::fr_eq(p_to_point, nullptr)) {
        return nullptr;
    }
    java::Array<geometry::planar::FloatPoint*> tangent_points = this->tangential_points(java::narrow<geometry::planar::FloatPoint*>(p_to_point), java::fr_num(p_distance));
    if ((java::fr_cmp(tangent_points.length, 2) < 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* result = nullptr;
    if (java::fr_eq(p_to_point->side_of(java::narrow<geometry::planar::FloatPoint*>(this), java::narrow<geometry::planar::FloatPoint*>(tangent_points[0])), geometry::planar::Side::ON_THE_RIGHT)) {
        (java::fr_assign(result, tangent_points[0]));
    } else {
        (java::fr_assign(result, tangent_points[1]));
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

geometry::planar::FloatPoint* FloatPoint::right_tangential_point(geometry::planar::FloatPoint* p_to_point, double p_distance) {
    if (java::fr_eq(p_to_point, nullptr)) {
        return nullptr;
    }
    java::Array<geometry::planar::FloatPoint*> tangent_points = this->tangential_points(java::narrow<geometry::planar::FloatPoint*>(p_to_point), java::fr_num(p_distance));
    if ((java::fr_cmp(tangent_points.length, 2) < 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* result = nullptr;
    if (java::fr_eq(p_to_point->side_of(java::narrow<geometry::planar::FloatPoint*>(this), java::narrow<geometry::planar::FloatPoint*>(tangent_points[0])), geometry::planar::Side::ON_THE_LEFT)) {
        (java::fr_assign(result, tangent_points[0]));
    } else {
        (java::fr_assign(result, tangent_points[1]));
    }
    return java::narrow<geometry::planar::FloatPoint*>(result);
}

geometry::planar::FloatPoint* FloatPoint::circle_center(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2) {
    double slope_1 = java::fr_num(((p_1->y - this->y) / (p_1->x - this->x)));
    double slope_2 = java::fr_num(((p_2->y - p_1->y) / (p_2->x - p_1->x)));
    double x_center = java::fr_num((((((slope_1 * slope_2) * (this->y - p_2->y)) + (slope_2 * (this->x + p_1->x))) - (slope_1 * (p_1->x + p_2->x))) / (2 * (slope_2 - slope_1))));
    double y_center = java::fr_num(((((0.5 * (this->x + p_1->x)) - x_center) / slope_1) + (0.5 * (this->y + p_1->y))));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x_center, y_center));
}

bool FloatPoint::inside_circle(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2, geometry::planar::FloatPoint* p_3) {
    geometry::planar::FloatPoint* center = java::narrow<geometry::planar::FloatPoint*>(p_1->circle_center(java::narrow<geometry::planar::FloatPoint*>(p_2), java::narrow<geometry::planar::FloatPoint*>(p_3)));
    double radius_square = java::fr_num(center->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_1)));
    bool result = java::fr_num((java::fr_cmp(this->distance_square(java::narrow<geometry::planar::FloatPoint*>(center)), (radius_square - 1)) < 0));
    delete center;
    return result;
}

QString FloatPoint::to_string(java::util::Locale p_locale) {
    java::text::NumberFormat* nf = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_locale));
    nf->setMaximumFractionDigits(4);
    return ((((QString::fromUtf8("\x20\x28", 2) + nf->format(this->x)) + QString::fromUtf8("\x20\x2c\x20", 3)) + nf->format(this->y)) + QString::fromUtf8("\x29\x20", 2));
}

QString FloatPoint::to_stringShort(java::util::Locale p_locale) {
    java::text::NumberFormat* nf = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_locale));
    nf->setMaximumFractionDigits(3);
    nf->setGroupingUsed(false);
    int32_t siz = java::fr_num((nf->format(this->x).length() + nf->format(this->y).length()));
    if ((java::fr_cmp(siz, 16) > 0))     nf->setMaximumFractionDigits(0); else     if ((java::fr_cmp(siz, 12) > 0))     nf->setMaximumFractionDigits(1); else     if ((java::fr_cmp(siz, 10) > 0))     nf->setMaximumFractionDigits(3);
    return ((((QString::fromUtf8("\x20\x28", 2) + nf->format(this->x)) + QString::fromUtf8("\x20\x2c\x20", 3)) + nf->format(this->y)) + QString::fromUtf8("\x29\x20", 2));
}

QString FloatPoint::toString() {
    return this->to_string(java::fr_deref(java::util::Locale::ENGLISH));
}

geometry::planar::IntOctagon* FloatPoint::bounding_octagon(java::Array<geometry::planar::FloatPoint*> p_point_arr) {
    double lx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double ly = java::fr_num(java::lang::Integer::MAX_VALUE);
    double rx = java::fr_num(java::lang::Integer::MIN_VALUE);
    double uy = java::fr_num(java::lang::Integer::MIN_VALUE);
    double ulx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double lrx = java::fr_num(java::lang::Integer::MIN_VALUE);
    double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
    for (int32_t i = 0; (java::fr_cmp(i, p_point_arr.length) < 0); ++i) {
        geometry::planar::FloatPoint* curr = java::narrow<geometry::planar::FloatPoint*>(p_point_arr[i]);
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
    geometry::planar::IntOctagon* surrounding_octagon = java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(static_cast<int32_t>(java::lang::Math::floor(lx)), static_cast<int32_t>(java::lang::Math::floor(ly)), static_cast<int32_t>(java::lang::Math::ceil(rx)), static_cast<int32_t>(java::lang::Math::ceil(uy)), static_cast<int32_t>(java::lang::Math::floor(ulx)), static_cast<int32_t>(java::lang::Math::ceil(lrx)), static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::ceil(urx))));
    return java::narrow<geometry::planar::IntOctagon*>(surrounding_octagon);
}
}}
