#include "boardgraphics/CoordinateTransform.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Limits.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"
#include "debug/debugMemoryLeak.h"

namespace boardgraphics {
CoordinateTransform::CoordinateTransform(geometry::planar::IntBox* p_design_box, java::awt::Dimension p_panel_bounds) {
    this->mirror_left_right = false;
    this->mirror_top_bottom = true;
    this->rotation = 0;
    (java::fr_assign(this->screen_bounds, p_panel_bounds));
    (java::fr_assign(this->design_box, p_design_box));
    (java::fr_assign(this->rotation_pole, p_design_box->centre_of_gravity()));
    int32_t min_ll = java::fr_num(java::lang::Math::min(p_design_box->ll->x, p_design_box->ll->y));
    int32_t max_ur = java::fr_num(java::lang::Math::max(p_design_box->ur->x, p_design_box->ur->y));
    if ((java::fr_cmp(java::lang::Math::max(java::lang::Math::abs(min_ll), java::lang::Math::abs(max_ur)), (0.3 * geometry::planar::Limits::CRIT_INT)) <= 0)) {
        double design_offset = java::fr_num(java::lang::Math::max(p_design_box->width(), p_design_box->height()));
        (java::fr_assign(this->design_box_with_offset, p_design_box->offset(java::fr_num(design_offset))));
    } else {
        (java::fr_assign(this->design_box_with_offset, p_design_box));
    }
    double x_scale_factor = java::fr_num((screen_bounds.getWidth() / design_box_with_offset->width()));
    double y_scale_factor = java::fr_num((screen_bounds.getHeight() / design_box_with_offset->height()));
    (java::fr_assign(this->scale_factor, java::lang::Math::min(x_scale_factor, y_scale_factor)));
    (java::fr_assign(this->display_x_offset, (this->scale_factor * this->design_box_with_offset->ll->x)));
    (java::fr_assign(this->display_y_offset, (this->scale_factor * this->design_box_with_offset->ll->y)));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->design_box));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->design_box_with_offset));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->rotation_pole));
}

CoordinateTransform::CoordinateTransform(boardgraphics::CoordinateTransform* p_coordinate_transform) {
    this->mirror_left_right = false;
    this->mirror_top_bottom = true;
    this->rotation = 0;
    (java::fr_assign(this->screen_bounds, java::awt::Dimension(p_coordinate_transform->screen_bounds)));
    (java::fr_assign(this->design_box, new geometry::planar::IntBox(p_coordinate_transform->design_box->ll, p_coordinate_transform->design_box->ur)));
    (java::fr_assign(this->rotation_pole, new geometry::planar::FloatPoint(p_coordinate_transform->rotation_pole->x, p_coordinate_transform->rotation_pole->y)));
    (java::fr_assign(this->design_box_with_offset, new geometry::planar::IntBox(p_coordinate_transform->design_box_with_offset->ll, p_coordinate_transform->design_box_with_offset->ur)));
    (java::fr_assign(this->scale_factor, p_coordinate_transform->scale_factor));
    (java::fr_assign(this->display_x_offset, p_coordinate_transform->display_x_offset));
    (java::fr_assign(this->display_y_offset, p_coordinate_transform->display_y_offset));
    (java::fr_assign(this->mirror_left_right, p_coordinate_transform->mirror_left_right));
    (java::fr_assign(this->mirror_top_bottom, p_coordinate_transform->mirror_top_bottom));
    (java::fr_assign(this->rotation, p_coordinate_transform->rotation));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->design_box));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->design_box_with_offset));
    debugMemoryLeak::hold(dynamic_cast<debugMemoryLeak*>(this->rotation_pole));
}

CoordinateTransform::CoordinateTransform() {
    this->mirror_left_right = false;
    this->mirror_top_bottom = true;
    this->rotation = 0;
}

double CoordinateTransform::board_to_screen(double p_val) {
    return java::fr_num((p_val * this->scale_factor));
}

double CoordinateTransform::screen_to_board(double p_val) {
    return java::fr_num((p_val / this->scale_factor));
}

java::awt::geom::Point2D* CoordinateTransform::board_to_screen(geometry::planar::FloatPoint* p_point) {
    geometry::planar::FloatPoint* rotated_point = java::narrow<geometry::planar::FloatPoint*>(p_point->rotate(java::fr_num(this->rotation), java::narrow<geometry::planar::FloatPoint*>(this->rotation_pole)));
    const bool owns_rotated = rotated_point != p_point;
    double x; double y;
    if (this->mirror_left_right) {
        (java::fr_assign(x, ((((design_box_with_offset->width() - rotated_point->x) - 1) * this->scale_factor) + this->display_x_offset)));
    } else {
        (java::fr_assign(x, ((rotated_point->x * this->scale_factor) - this->display_x_offset)));
    }
    if (this->mirror_top_bottom) {
        (java::fr_assign(y, ((((design_box_with_offset->height() - rotated_point->y) - 1) * this->scale_factor) + this->display_y_offset)));
    } else {
        (java::fr_assign(y, ((rotated_point->y * this->scale_factor) - this->display_y_offset)));
    }
    if (owns_rotated)
        delete rotated_point;
    return java::narrow<java::awt::geom::Point2D*>(new java::awt::geom::Point2D::Double(x, y));
}

geometry::planar::FloatPoint* CoordinateTransform::screen_to_board(java::awt::geom::Point2D* p_point) {
    if (java::fr_eq(p_point, nullptr)) {
        return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(0, 0));
    }
    double x; double y;
    if (this->mirror_left_right) {
        (java::fr_assign(x, ((design_box_with_offset->width() - ((p_point->getX() - this->display_x_offset) / this->scale_factor)) - 1)));
    } else {
        (java::fr_assign(x, ((p_point->getX() + this->display_x_offset) / this->scale_factor)));
    }
    if (this->mirror_top_bottom) {
        (java::fr_assign(y, ((design_box_with_offset->height() - ((p_point->getY() - this->display_y_offset) / this->scale_factor)) - 1)));
    } else {
        (java::fr_assign(y, ((p_point->getY() + this->display_y_offset) / this->scale_factor)));
    }
    geometry::planar::FloatPoint* result = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
    geometry::planar::FloatPoint* rotated = java::narrow<geometry::planar::FloatPoint*>(result->rotate(java::fr_num(-this->rotation), java::narrow<geometry::planar::FloatPoint*>(this->rotation_pole)));
    if (rotated != result)
        delete result;
    return rotated;
}

double CoordinateTransform::board_to_screen_angle(double p_angle) {
    double result = java::fr_num((p_angle + this->rotation));
    if (this->mirror_left_right) {
        (java::fr_assign(result, (java::lang::Math::PI - result)));
    }
    if (this->mirror_top_bottom) {
        (java::fr_assign(result, -result));
    }
    while ((java::fr_cmp(result, (2 * java::lang::Math::PI)) >= 0)) {
            (result -= (2 * java::lang::Math::PI));
        }
    while ((java::fr_cmp(result, 0) < 0)) {
            (result += (2 * java::lang::Math::PI));
        }
    return java::fr_num(result);
}

java::awt::Rectangle* CoordinateTransform::board_to_screen(geometry::planar::IntBox* p_box) {
    java::awt::geom::Point2D* corner_1 = java::narrow<java::awt::geom::Point2D*>(this->board_to_screen(p_box->ll->to_float()));
    java::awt::geom::Point2D* corner_2 = java::narrow<java::awt::geom::Point2D*>(this->board_to_screen(p_box->ur->to_float()));
    double ll_x = java::fr_num(java::lang::Math::min(corner_1->getX(), corner_2->getX()));
    double ll_y = java::fr_num(java::lang::Math::min(corner_1->getY(), corner_2->getY()));
    double dx = java::fr_num(java::lang::Math::abs((corner_2->getX() - corner_1->getX())));
    double dy = java::fr_num(java::lang::Math::abs((corner_2->getY() - corner_1->getY())));
    java::awt::Rectangle* result = java::narrow<java::awt::Rectangle*>(new java::awt::Rectangle(static_cast<int32_t>(java::lang::Math::floor(ll_x)), static_cast<int32_t>(java::lang::Math::floor(ll_y)), static_cast<int32_t>(java::lang::Math::ceil(dx)), static_cast<int32_t>(java::lang::Math::ceil(dy))));
    return java::narrow<java::awt::Rectangle*>(result);
}

geometry::planar::IntBox* CoordinateTransform::screen_to_board(java::awt::geom::Rectangle2D* p_rect) {
    if (java::fr_eq(p_rect, nullptr)) {
        return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(0, 0, 1, 1));
    }
    java::awt::geom::Point2D* screen_1 = new java::awt::geom::Point2D::Double(p_rect->getX(), p_rect->getY());
    java::awt::geom::Point2D* screen_2 = new java::awt::geom::Point2D::Double((p_rect->getX() + p_rect->getWidth()), (p_rect->getY() + p_rect->getHeight()));
    geometry::planar::FloatPoint* corner_1 = java::narrow<geometry::planar::FloatPoint*>(this->screen_to_board(screen_1));
    geometry::planar::FloatPoint* corner_2 = java::narrow<geometry::planar::FloatPoint*>(this->screen_to_board(screen_2));
    delete screen_1;
    delete screen_2;
    int32_t llx = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(java::lang::Math::min(corner_1->x, corner_2->x))));
    int32_t lly = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(java::lang::Math::min(corner_1->y, corner_2->y))));
    int32_t urx = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(java::lang::Math::max(corner_1->x, corner_2->x))));
    int32_t ury = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(java::lang::Math::max(corner_1->y, corner_2->y))));
    delete corner_1;
    delete corner_2;
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(llx, lly, urx, ury));
}

void CoordinateTransform::set_mirror_left_right(bool p_value) {
    (java::fr_assign(this->mirror_left_right, p_value));
}

bool CoordinateTransform::is_mirror_left_right() {
    return java::fr_num(this->mirror_left_right);
}

void CoordinateTransform::set_mirror_top_bottom(bool p_value) {
    (java::fr_assign(this->mirror_top_bottom, !p_value));
}

bool CoordinateTransform::is_mirror_top_bottom() {
    return java::fr_num(!this->mirror_top_bottom);
}

void CoordinateTransform::set_rotation(double p_value) {
    (java::fr_assign(this->rotation, p_value));
}

double CoordinateTransform::get_rotation() {
    return java::fr_num(this->rotation);
}

int32_t CoordinateTransform::get_90_degree_rotation() {
    int32_t multiple = java::fr_num(static_cast<int32_t>(java::lang::Math::round((java::lang::Math::toDegrees(this->rotation) / 90.0))));
    while ((java::fr_cmp(multiple, 0) < 0)) {
            (multiple += 4);
        }
    while ((java::fr_cmp(multiple, 4) >= 0)) {
            (multiple -= 4);
        }
    return java::fr_num(multiple);
}
}
