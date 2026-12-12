#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/fr_package.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Ellipse.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/TileShape.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Ellipse.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Polygon.h"
#include "geometry/planar/FloatPoint.h"
#include "designformats/specctra/Rectangle.h"

namespace boardgraphics {
GraphicsContext::GraphicsContext(geometry::planar::IntBox* p_design_bounds, java::awt::Dimension p_panel_bounds, board::LayerStructure* p_layer_structure, java::util::Locale p_locale) {
    this->coordinate_transform = nullptr;
    this->auto_layer_dim_factor = 0.7;
    this->fully_visible_layer = 0;
    (java::fr_assign(this->coordinate_transform, new boardgraphics::CoordinateTransform(p_design_bounds, p_panel_bounds)));
    (java::fr_assign(this->item_color_table, new boardgraphics::ItemColorTableModel(p_layer_structure, p_locale)));
    (java::fr_assign(this->other_color_table, new boardgraphics::OtherColorTableModel(p_locale)));
    (java::fr_assign(this->color_intensity_table, new boardgraphics::ColorIntensityTable()));
    (java::fr_assign(this->layer_visibility_arr, java::Array<double>(p_layer_structure->arr.length)));
    for (int32_t i = 0; (java::fr_cmp(i, layer_visibility_arr.length) < 0); ++i) {
        if (p_layer_structure->arr[i]->is_signal) {
            (java::fr_assign(this->layer_visibility_arr[i], 1));
        } else {
            (java::fr_assign(this->layer_visibility_arr[i], 0));
        }
    }
}

GraphicsContext::GraphicsContext(boardgraphics::GraphicsContext* p_graphics_context) {
    this->coordinate_transform = nullptr;
    this->auto_layer_dim_factor = 0.7;
    this->fully_visible_layer = 0;
    (java::fr_assign(this->coordinate_transform, new boardgraphics::CoordinateTransform(p_graphics_context->coordinate_transform)));
    (java::fr_assign(this->item_color_table, new boardgraphics::ItemColorTableModel(p_graphics_context->item_color_table)));
    (java::fr_assign(this->other_color_table, new boardgraphics::OtherColorTableModel(p_graphics_context->other_color_table)));
    (java::fr_assign(this->color_intensity_table, new boardgraphics::ColorIntensityTable(p_graphics_context->color_intensity_table)));
    (java::fr_assign(this->layer_visibility_arr, p_graphics_context->copy_layer_visibility_arr()));
}

GraphicsContext::GraphicsContext() {
    this->coordinate_transform = nullptr;
    this->auto_layer_dim_factor = 0.7;
    this->fully_visible_layer = 0;
}

void GraphicsContext::change_design_bounds(geometry::planar::IntBox* p_new_design_bounds) {
    if (p_new_design_bounds->equals(this->coordinate_transform->design_box)) {
        return;
    }
    java::awt::Dimension screen_bounds = this->coordinate_transform->screen_bounds;
    (java::fr_assign(this->coordinate_transform, new boardgraphics::CoordinateTransform(p_new_design_bounds, screen_bounds)));
}

void GraphicsContext::change_panel_size(java::awt::Dimension p_new_bounds) {
    if (java::fr_eq(this->coordinate_transform, nullptr)) {
        return;
    }
    geometry::planar::IntBox* design_box = java::narrow<geometry::planar::IntBox*>(coordinate_transform->design_box);
    bool left_right_swapped = java::fr_num(coordinate_transform->is_mirror_left_right());
    bool top_bottom_swapped = java::fr_num(coordinate_transform->is_mirror_top_bottom());
    double rotation = java::fr_num(coordinate_transform->get_rotation());
    (java::fr_assign(this->coordinate_transform, new boardgraphics::CoordinateTransform(design_box, p_new_bounds)));
    coordinate_transform->set_mirror_left_right(java::fr_num(left_right_swapped));
    coordinate_transform->set_mirror_top_bottom(java::fr_num(top_bottom_swapped));
    coordinate_transform->set_rotation(java::fr_num(rotation));
}

void GraphicsContext::draw(java::Array<geometry::planar::FloatPoint*> p_points, double p_half_width, java::awt::Color p_color, java::awt::Graphics* p_g, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    java::awt::geom::Rectangle2D* clip_shape = java::narrow<java::awt::geom::Rectangle2D*>(this->get_clip_bounds(java::narrow<java::awt::Graphics*>(p_g)));
    geometry::planar::IntBox* clip_box = java::narrow<geometry::planar::IntBox*>(coordinate_transform->screen_to_board(clip_shape));
    double scaled_width = java::fr_num(coordinate_transform->board_to_screen(p_half_width));
    this->init_draw_graphics(java::narrow<java::awt::Graphics2D*>(g2), java::fr_deref(p_color), java::fr_num((static_cast<float>(scaled_width) * 2)));
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    java::awt::geom::GeneralPath* draw_path = nullptr;
    if (!this->show_line_segments) {
        (java::fr_assign(draw_path, java::awt::geom::GeneralPath()));
    }
    for (int32_t i = 0; (java::fr_cmp(i, (p_points.length - 1)) < 0); i++) {
        if (this->line_outside_update_box(java::narrow<geometry::planar::FloatPoint*>(p_points[i]), java::narrow<geometry::planar::FloatPoint*>(p_points[(i + 1)]), java::fr_num((p_half_width + this->update_offset)), java::narrow<geometry::planar::IntBox*>(clip_box))) {
            continue;
        }
        java::awt::geom::Point2D* p1 = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_points[i]));
        java::awt::geom::Point2D* p2 = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_points[(i + 1)]));
        java::awt::geom::Line2D* line = java::narrow<java::awt::geom::Line2D*>(new java::awt::geom::Line2D::Double(p1, p2));
        if (this->show_line_segments) {
            g2->draw(line);
        } else {
            draw_path->append(line, false);
        }
        delete line;
        delete p1;
        delete p2;
    }
    if (!this->show_line_segments) {
        g2->draw(draw_path);
        delete draw_path;
    }
    delete clip_box;
    delete clip_shape;
}

void GraphicsContext::draw_circle(geometry::planar::FloatPoint* p_center, double p_radius, double p_draw_half_width, java::awt::Color p_color, java::awt::Graphics* p_g, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    java::awt::geom::Point2D* center = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_center));
    double radius = java::fr_num(coordinate_transform->board_to_screen(p_radius));
    double diameter = java::fr_num((2 * radius));
    float draw_width = java::fr_num(static_cast<float>((2 * coordinate_transform->board_to_screen(p_draw_half_width))));
    java::awt::geom::Ellipse2D* circle = java::narrow<java::awt::geom::Ellipse2D*>(new java::awt::geom::Ellipse2D::Double((center->getX() - radius), (center->getY() - radius), diameter, diameter));
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    this->init_draw_graphics(java::narrow<java::awt::Graphics2D*>(g2), java::fr_deref(p_color), java::fr_num(draw_width));
    g2->draw(circle);
}

void GraphicsContext::draw_rectangle(geometry::planar::FloatPoint* p_corner1, geometry::planar::FloatPoint* p_corner2, double p_draw_half_width, java::awt::Color p_color, java::awt::Graphics* p_g, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    java::awt::geom::Point2D* corner1 = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_corner1));
    java::awt::geom::Point2D* corner2 = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_corner2));
    double xmin = java::fr_num(java::lang::Math::min(corner1->getX(), corner2->getX()));
    double ymin = java::fr_num(java::lang::Math::min(corner1->getY(), corner2->getY()));
    float draw_width = java::fr_num(static_cast<float>((2 * coordinate_transform->board_to_screen(p_draw_half_width))));
    double width = java::fr_num(java::lang::Math::abs((corner2->getX() - corner1->getX())));
    double height = java::fr_num(java::lang::Math::abs((corner2->getY() - corner1->getY())));
    java::awt::geom::Rectangle2D* rectangle = java::narrow<java::awt::geom::Rectangle2D*>(new java::awt::geom::Rectangle2D::Double(xmin, ymin, width, height));
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    this->init_draw_graphics(java::narrow<java::awt::Graphics2D*>(g2), java::fr_deref(p_color), java::fr_num(draw_width));
    g2->draw(rectangle);
}

void GraphicsContext::draw_boundary(geometry::planar::Shape* p_shape, double p_draw_half_width, java::awt::Color p_color, java::awt::Graphics* p_g, double p_translucency_factor) {
    if ((java::narrow<geometry::planar::PolylineShape*>(p_shape) != nullptr)) {
        java::Array<geometry::planar::FloatPoint*> draw_corners = p_shape->corner_approx_arr();
        if ((java::fr_cmp(draw_corners.length, 1) <= 0)) {
            return;
        }
        java::Array<geometry::planar::FloatPoint*> closed_draw_corners = java::Array<geometry::planar::FloatPoint*>((draw_corners.length + 1));
        java::arraycopy(draw_corners, 0, closed_draw_corners, 0, draw_corners.length);
        (java::fr_assign(closed_draw_corners[(closed_draw_corners.length - 1)], draw_corners[0]));
        this->draw(closed_draw_corners, java::fr_num(p_draw_half_width), java::fr_deref(p_color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(p_translucency_factor));
    } else     if ((java::narrow<geometry::planar::Circle*>(p_shape) != nullptr)) {
        geometry::planar::Circle* curr_circle = java::narrow<geometry::planar::Circle*>(java::narrow<geometry::planar::Circle*>(p_shape));
        this->draw_circle(java::narrow<geometry::planar::FloatPoint*>(curr_circle->center->to_float()), java::fr_num(curr_circle->radius), java::fr_num(p_draw_half_width), java::fr_deref(p_color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(p_translucency_factor));
    }
}

void GraphicsContext::draw_boundary(geometry::planar::Area* p_area, double p_draw_half_width, java::awt::Color p_color, java::awt::Graphics* p_g, double p_translucency_factor) {
    this->draw_boundary(p_area->get_border(), java::fr_num(p_draw_half_width), java::fr_deref(p_color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(p_translucency_factor));
    java::Array<geometry::planar::Shape*> holes = p_area->get_holes();
    for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
        this->draw_boundary(holes[i], java::fr_num(p_draw_half_width), java::fr_deref(p_color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(p_translucency_factor));
    }
}

void GraphicsContext::fill_circle(geometry::planar::Circle* p_circle, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::geom::Point2D* center = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_circle->center->to_float()));
    double radius = java::fr_num(coordinate_transform->board_to_screen(p_circle->radius));
    if (!this->point_near_rectangle(java::fr_num(center->getX()), java::fr_num(center->getY()), java::narrow<java::awt::geom::Rectangle2D*>(this->get_clip_bounds(java::narrow<java::awt::Graphics*>(p_g))), java::fr_num(radius))) {
        return;
    }
    double diameter = java::fr_num((2 * radius));
    java::awt::geom::Ellipse2D* circle = java::narrow<java::awt::geom::Ellipse2D*>(new java::awt::geom::Ellipse2D::Double((center->getX() - radius), (center->getY() - radius), diameter, diameter));
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    g2->setColor(p_color);
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    g2->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
    g2->fill(circle);
}

void GraphicsContext::fill_ellipse(geometry::planar::Ellipse* p_ellipse, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    java::Array<geometry::planar::Ellipse*> ellipse_arr = java::Array<geometry::planar::Ellipse*>(1);
    (java::fr_assign(ellipse_arr[0], p_ellipse));
    this->fill_ellipse_arr(ellipse_arr, java::narrow<java::awt::Graphics*>(p_g), java::fr_deref(p_color), java::fr_num(p_translucency_factor));
}

void GraphicsContext::fill_ellipse_arr(java::Array<geometry::planar::Ellipse*> p_ellipse_arr, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    if ((java::fr_eq(p_color, nullptr) || (java::fr_cmp(p_ellipse_arr.length, 0) <= 0))) {
        return;
    }
    java::awt::geom::GeneralPath* draw_path = java::narrow<java::awt::geom::GeneralPath*>(java::awt::geom::GeneralPath(java::awt::geom::GeneralPath::WIND_EVEN_ODD));
    for (auto* fr_fe_curr_ellipse : java::iterate(p_ellipse_arr)) {
        geometry::planar::Ellipse* curr_ellipse = java::narrow<geometry::planar::Ellipse*>(fr_fe_curr_ellipse);
{
        java::awt::geom::Point2D* center = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(curr_ellipse->center));
        double bigger_radius = java::fr_num(coordinate_transform->board_to_screen(curr_ellipse->bigger_radius));
        if (!this->point_near_rectangle(java::fr_num(center->getX()), java::fr_num(center->getY()), java::narrow<java::awt::geom::Rectangle2D*>(this->get_clip_bounds(java::narrow<java::awt::Graphics*>(p_g))), java::fr_num(bigger_radius))) {
            continue;
        }
        double smaller_radius = java::fr_num(coordinate_transform->board_to_screen(curr_ellipse->smaller_radius));
        java::awt::geom::Ellipse2D* draw_ellipse = java::narrow<java::awt::geom::Ellipse2D*>(new java::awt::geom::Ellipse2D::Double((center->getX() - bigger_radius), (center->getY() - smaller_radius), (2 * bigger_radius), (2 * smaller_radius)));
        double rotation = java::fr_num(coordinate_transform->board_to_screen_angle(java::fr_num(curr_ellipse->rotation)));
        java::awt::geom::AffineTransform affine_transform = java::awt::geom::AffineTransform();
        affine_transform.rotate(rotation, center->getX(), center->getY());
        java::awt::geom::GeneralPath* rotated_ellipse = affine_transform.createTransformedShape(draw_ellipse);
        draw_path->append(rotated_ellipse, false);
    }
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    g2->setColor(p_color);
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    g2->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
    g2->fill(draw_path);
}

void GraphicsContext::fill_shape(java::Array<geometry::planar::FloatPoint*> p_points, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    java::awt::Polygon* draw_polygon = java::narrow<java::awt::Polygon*>(new java::awt::Polygon());
    for (int32_t i = 0; (java::fr_cmp(i, p_points.length) < 0); i++) {
        java::awt::geom::Point2D* curr_corner = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(p_points[i]));
        draw_polygon->addPoint(static_cast<int32_t>(java::lang::Math::round(curr_corner->getX())), static_cast<int32_t>(java::lang::Math::round(curr_corner->getY())));
    }
    g2->setColor(p_color);
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    g2->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
    g2->fill(draw_polygon);
}

void GraphicsContext::fill_area(java::Array<java::Array<geometry::planar::FloatPoint*>> p_point_lists, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    if (java::fr_eq(p_color, nullptr)) {
        return;
    }
    java::awt::geom::GeneralPath* draw_path = java::narrow<java::awt::geom::GeneralPath*>(java::awt::geom::GeneralPath(java::awt::geom::GeneralPath::WIND_EVEN_ODD));
    for (int32_t j = 0; (java::fr_cmp(j, p_point_lists.length) < 0); ++j) {
        java::awt::Polygon* draw_polygon = java::narrow<java::awt::Polygon*>(new java::awt::Polygon());
        java::Array<geometry::planar::FloatPoint*> curr_point_list = p_point_lists[j];
        for (int32_t i = 0; (java::fr_cmp(i, curr_point_list.length) < 0); i++) {
            java::awt::geom::Point2D* curr_corner = java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(curr_point_list[i]));
            draw_polygon->addPoint(static_cast<int32_t>(java::lang::Math::round(curr_corner->getX())), static_cast<int32_t>(java::lang::Math::round(curr_corner->getY())));
        }
        draw_path->append(draw_polygon, false);
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_g));
    g2->setColor(p_color);
    this->set_translucency(java::narrow<java::awt::Graphics2D*>(g2), java::fr_num(p_translucency_factor));
    g2->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
    g2->fill(draw_path);
}

void GraphicsContext::fill_area(geometry::planar::Area* p_area, java::awt::Graphics* p_g, java::awt::Color p_color, double p_translucency_factor) {
    if ((java::fr_eq(p_color, nullptr) || p_area->is_empty())) {
        return;
    }
    if ((java::narrow<geometry::planar::Circle*>(p_area) != nullptr)) {
        this->fill_circle(java::narrow<geometry::planar::Circle*>(java::narrow<geometry::planar::Circle*>(p_area)), java::narrow<java::awt::Graphics*>(p_g), java::fr_deref(p_color), java::fr_num(p_translucency_factor));
    } else {
        geometry::planar::PolylineShape* border = java::narrow<geometry::planar::PolylineShape*>(java::narrow<geometry::planar::PolylineShape*>(p_area->get_border()));
        if (!border->is_bounded()) {
            java::lang::System::out.println(QString::fromUtf8("\x47\x72\x61\x70\x68\x69\x63\x73\x43\x6f\x6e\x74\x65\x78\x74\x2e\x66\x69\x6c\x6c\x5f\x61\x72\x65\x61\x3a\x20\x73\x68\x61\x70\x65\x20\x6e\x6f\x74\x20\x62\x6f\x75\x6e\x64\x65\x64", 44));
            return;
        }
        java::awt::geom::Rectangle2D* clip_shape = java::narrow<java::awt::geom::Rectangle2D*>(this->get_clip_bounds(java::narrow<java::awt::Graphics*>(p_g)));
        geometry::planar::IntBox* clip_box = java::narrow<geometry::planar::IntBox*>(coordinate_transform->screen_to_board(clip_shape));
        if (!border->bounding_box()->intersects(clip_box)) {
            return;
        }
        java::Array<geometry::planar::Shape*> holes = p_area->get_holes();
        java::Array<java::Array<geometry::planar::FloatPoint*>> draw_polygons = java::Array<java::Array<geometry::planar::FloatPoint*>>((holes.length + 1));
        for (int32_t j = 0; (java::fr_cmp(j, draw_polygons.length) < 0); ++j) {
            geometry::planar::PolylineShape* curr_draw_shape = nullptr;
            if (java::fr_eq(j, 0)) {
                (java::fr_assign(curr_draw_shape, border));
            } else {
                (java::fr_assign(curr_draw_shape, java::narrow<geometry::planar::PolylineShape*>(holes[(j - 1)])));
            }
            (java::fr_assign(draw_polygons[j], java::Array<geometry::planar::FloatPoint*>((curr_draw_shape->border_line_count() + 1))));
            java::Array<geometry::planar::FloatPoint*> curr_draw_polygon = draw_polygons[j];
            for (int32_t i = 0; (java::fr_cmp(i, (curr_draw_polygon.length - 1)) < 0); ++i) {
                (java::fr_assign(curr_draw_polygon[i], curr_draw_shape->corner_approx(java::fr_num(i))));
            }
            (java::fr_assign(curr_draw_polygon[(curr_draw_polygon.length - 1)], curr_draw_polygon[0]));
        }
        this->fill_area(draw_polygons, java::narrow<java::awt::Graphics*>(p_g), java::fr_deref(p_color), java::fr_num(p_translucency_factor));
    }
    if (this->show_area_division) {
        java::Array<geometry::planar::TileShape*> tiles = p_area->split_to_convex();
        for (int32_t i = 0; (java::fr_cmp(i, tiles.length) < 0); ++i) {
            java::Array<geometry::planar::FloatPoint*> corners = java::Array<geometry::planar::FloatPoint*>((tiles[i]->border_line_count() + 1));
            geometry::planar::TileShape* curr_tile = java::narrow<geometry::planar::TileShape*>(tiles[i]);
            for (int32_t j = 0; (java::fr_cmp(j, (corners.length - 1)) < 0); ++j) {
                (java::fr_assign(corners[j], curr_tile->corner_approx(j)));
            }
            (java::fr_assign(corners[(corners.length - 1)], corners[0]));
            this->draw(corners, java::fr_num(1), java::fr_deref(java::awt::Color::white), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(0.7));
        }
    }
}

java::awt::Color GraphicsContext::get_background_color() {
    return other_color_table->get_background_color();
}

java::awt::Color GraphicsContext::get_hilight_color() {
    return other_color_table->get_hilight_color();
}

java::awt::Color GraphicsContext::get_incomplete_color() {
    return other_color_table->get_incomplete_color();
}

java::awt::Color GraphicsContext::get_outline_color() {
    return other_color_table->get_outline_color();
}

java::awt::Color GraphicsContext::get_component_color(bool p_front) {
    return other_color_table->get_component_color(java::fr_num(p_front));
}

java::awt::Color GraphicsContext::get_violations_color() {
    return other_color_table->get_violations_color();
}

java::awt::Color GraphicsContext::get_length_matching_area_color() {
    return other_color_table->get_length_matching_area_color();
}

java::Array<java::awt::Color> GraphicsContext::get_trace_colors(bool p_fixed) {
    return item_color_table->get_trace_colors(java::fr_num(p_fixed));
}

java::Array<java::awt::Color> GraphicsContext::get_via_colors(bool p_fixed) {
    return item_color_table->get_via_colors(java::fr_num(p_fixed));
}

java::Array<java::awt::Color> GraphicsContext::get_pin_colors() {
    return item_color_table->get_pin_colors();
}

java::Array<java::awt::Color> GraphicsContext::get_conduction_colors() {
    return item_color_table->get_conduction_colors();
}

java::Array<java::awt::Color> GraphicsContext::get_obstacle_colors() {
    return item_color_table->get_obstacle_colors();
}

java::Array<java::awt::Color> GraphicsContext::get_via_obstacle_colors() {
    return item_color_table->get_via_obstacle_colors();
}

java::Array<java::awt::Color> GraphicsContext::get_place_obstacle_colors() {
    return item_color_table->get_place_obstacle_colors();
}

double GraphicsContext::get_trace_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::TRACES->ordinal())));
}

double GraphicsContext::get_via_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::VIAS->ordinal())));
}

double GraphicsContext::get_pin_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::PINS->ordinal())));
}

double GraphicsContext::get_conduction_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::CONDUCTION_AREAS->ordinal())));
}

double GraphicsContext::get_obstacle_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::KEEPOUTS->ordinal())));
}

double GraphicsContext::get_via_obstacle_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::VIA_KEEPOUTS->ordinal())));
}

double GraphicsContext::get_place_obstacle_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::PLACE_KEEPOUTS->ordinal())));
}

double GraphicsContext::get_component_outline_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::COMPONENT_OUTLINES->ordinal())));
}

double GraphicsContext::get_hilight_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::HILIGHT->ordinal())));
}

double GraphicsContext::get_incomplete_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::INCOMPLETES->ordinal())));
}

double GraphicsContext::get_length_matching_area_color_intensity() {
    return java::fr_num(color_intensity_table->get_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::LENGTH_MATCHING_AREAS->ordinal())));
}

void GraphicsContext::set_trace_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::TRACES->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_via_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::VIAS->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_pin_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::PINS->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_conduction_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::CONDUCTION_AREAS->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_obstacle_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::KEEPOUTS->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_via_obstacle_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::VIA_KEEPOUTS->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_hilight_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::HILIGHT->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_incomplete_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::INCOMPLETES->ordinal()), java::fr_num(p_value));
}

void GraphicsContext::set_length_matching_area_color_intensity(double p_value) {
    color_intensity_table->set_value(java::fr_num(boardgraphics::ColorIntensityTable_ObjectNames::LENGTH_MATCHING_AREAS->ordinal()), java::fr_num(p_value));
}

java::awt::Dimension GraphicsContext::get_panel_size() {
    return coordinate_transform->screen_bounds;
}

java::awt::geom::Point2D* GraphicsContext::get_design_center() {
    geometry::planar::FloatPoint* center = java::narrow<geometry::planar::FloatPoint*>(this->coordinate_transform->design_box_with_offset->centre_of_gravity());
    return java::narrow<java::awt::geom::Point2D*>(coordinate_transform->board_to_screen(center));
}

java::awt::Rectangle* GraphicsContext::get_design_bounds() {
    return java::narrow<java::awt::Rectangle*>(coordinate_transform->board_to_screen(coordinate_transform->design_box));
}

void GraphicsContext::set_auto_layer_dim_factor(double p_value) {
    (java::fr_assign(this->auto_layer_dim_factor, p_value));
}

double GraphicsContext::get_auto_layer_dim_factor() {
    return java::fr_num(this->auto_layer_dim_factor);
}

void GraphicsContext::set_fully_visible_layer(int32_t p_layer_no) {
    (java::fr_assign(this->fully_visible_layer, p_layer_no));
}

double GraphicsContext::get_layer_visibility(int32_t p_layer_no) {
    double result;
    if (java::fr_eq(p_layer_no, this->fully_visible_layer)) {
        (java::fr_assign(result, this->layer_visibility_arr[p_layer_no]));
    } else {
        (java::fr_assign(result, (this->auto_layer_dim_factor * this->layer_visibility_arr[p_layer_no])));
    }
    return java::fr_num(result);
}

double GraphicsContext::get_raw_layer_visibility(int32_t p_layer_no) {
    return java::fr_num(this->layer_visibility_arr[p_layer_no]);
}

void GraphicsContext::set_layer_visibility(int32_t p_layer_no, double p_value) {
    (java::fr_assign(this->layer_visibility_arr[p_layer_no], java::lang::Math::max(0, java::lang::Math::min(p_value, 1))));
}

void GraphicsContext::set_layer_visibility_arr(java::Array<double> p_layer_visibility_arr) {
    (java::fr_assign(this->layer_visibility_arr, p_layer_visibility_arr));
}

java::Array<double> GraphicsContext::copy_layer_visibility_arr() {
    java::Array<double> result = java::Array<double>(this->layer_visibility_arr.length);
    java::arraycopy(this->layer_visibility_arr, 0, result, 0, this->layer_visibility_arr.length);
    return result;
}

int32_t GraphicsContext::layer_count() {
    return java::fr_num(layer_visibility_arr.length);
}

java::awt::geom::Rectangle2D* GraphicsContext::get_clip_bounds(java::awt::Graphics* p_g) {
    return java::narrow<java::awt::geom::Rectangle2D*>(p_g->getClip().getBounds());
}

bool GraphicsContext::point_near_rectangle(double p_x, double p_y, java::awt::geom::Rectangle2D* p_rect, double p_dist) {
    if ((java::fr_cmp(p_x, (p_rect->getX() - p_dist)) < 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_y, (p_rect->getY() - p_dist)) < 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_x, ((p_rect->getX() + p_rect->getWidth()) + p_dist)) > 0)) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_y, ((p_rect->getY() + p_rect->getHeight()) + p_dist)) > 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool GraphicsContext::line_outside_update_box(geometry::planar::FloatPoint* p_1, geometry::planar::FloatPoint* p_2, double p_update_offset, geometry::planar::IntBox* p_update_box) {
    if ((java::fr_eq(p_1, nullptr) || java::fr_eq(p_2, nullptr))) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(java::lang::Math::max(p_1->x, p_2->x), (p_update_box->ll->x - p_update_offset)) < 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(java::lang::Math::max(p_1->y, p_2->y), (p_update_box->ll->y - p_update_offset)) < 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(java::lang::Math::min(p_1->x, p_2->x), (p_update_box->ur->x + p_update_offset)) > 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(java::lang::Math::min(p_1->y, p_2->y), (p_update_box->ur->y + p_update_offset)) > 0)) {
        return java::fr_num(true);
    }
    return java::fr_num(false);
}

void GraphicsContext::init_draw_graphics(java::awt::Graphics2D* p_graphics, java::awt::Color p_color, float p_width) {
    // Java antialiases sub-pixel strokes into a visible hairline. Qt drops them.
    java::awt::BasicStroke bs = java::awt::BasicStroke(java::lang::Math::max(p_width, 1.f), java::awt::BasicStroke::CAP_ROUND, java::awt::BasicStroke::JOIN_ROUND);
    p_graphics->setStroke(bs);
    p_graphics->setColor(p_color);
    p_graphics->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
}

void GraphicsContext::set_translucency(java::awt::Graphics2D* p_g2, double p_factor) {
    java::awt::AlphaComposite curr_alpha_composite;
    if ((java::fr_cmp(p_factor, 0) >= 0)) {
        (java::fr_assign(curr_alpha_composite, java::awt::AlphaComposite::getInstance(java::awt::AlphaComposite::SRC_OVER, static_cast<float>(p_factor))));
    } else {
        (java::fr_assign(curr_alpha_composite, java::awt::AlphaComposite::getInstance(java::awt::AlphaComposite::DST_OVER, static_cast<float>(-p_factor))));
    }
    p_g2->setComposite(curr_alpha_composite);
}

void GraphicsContext::writeObject(java::io::ObjectOutputStream* p_stream) {
    p_stream->defaultWriteObject();
    item_color_table->write_object(java::narrow<java::io::ObjectOutputStream*>(p_stream));
    other_color_table->write_object(java::narrow<java::io::ObjectOutputStream*>(p_stream));
}

void GraphicsContext::readObject(java::io::ObjectInputStream* p_stream) {
    p_stream->defaultReadObject();
    (java::fr_assign(this->item_color_table, new boardgraphics::ItemColorTableModel(p_stream)));
    (java::fr_assign(this->other_color_table, new boardgraphics::OtherColorTableModel(p_stream)));
}
}
