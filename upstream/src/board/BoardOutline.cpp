#include "board/BoardOutline.h"
#include "board/fr_package.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/FloatPoint.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/PolylineArea.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/PolylineShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
BoardOutline::BoardOutline(java::Array<geometry::planar::PolylineShape*> p_shapes, int32_t p_clearance_class_no, int32_t p_id_no, board::BasicBoard* p_board) : board::Item(java::Array<int32_t>(0), p_clearance_class_no, p_id_no, 0, board::FixedState::SYSTEM_FIXED, p_board) {
    this->keepout_area = nullptr;
    this->keepout_lines = nullptr;
    this->keepout_outside_outline = false;
    (java::fr_assign(this->shapes, p_shapes));
}

BoardOutline::BoardOutline() {
    this->keepout_area = nullptr;
    this->keepout_lines = nullptr;
    this->keepout_outside_outline = false;
}

int32_t BoardOutline::tile_shape_count() {
    int32_t result;
    if (this->keepout_outside_outline) {
        java::Array<geometry::planar::TileShape*> tile_shapes = this->get_keepout_area()->split_to_convex();
        if (java::fr_eq(tile_shapes, nullptr)) {
            (java::fr_assign(result, 0));
        } else {
            (java::fr_assign(result, (tile_shapes.length * this->board->layer_structure->arr.length)));
        }
    } else {
        (java::fr_assign(result, (this->line_count() * this->board->layer_structure->arr.length)));
    }
    return java::fr_num(result);
}

int32_t BoardOutline::shape_layer(int32_t p_index) {
    int32_t shape_count = java::fr_num(this->tile_shape_count());
    int32_t result;
    if ((java::fr_cmp(shape_count, 0) > 0)) {
        (java::fr_assign(result, ((p_index * this->board->layer_structure->arr.length) / shape_count)));
    } else {
        (java::fr_assign(result, 0));
    }
    if (((java::fr_cmp(result, 0) < 0) || (java::fr_cmp(result, this->board->layer_structure->arr.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x6f\x61\x72\x64\x4f\x75\x74\x6c\x69\x6e\x65\x2e\x73\x68\x61\x70\x65\x5f\x6c\x61\x79\x65\x72\x3a\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 46));
    }
    return java::fr_num(result);
}

bool BoardOutline::is_obstacle(board::Item* p_other) {
    return java::fr_num(!((java::narrow<board::BoardOutline*>(p_other) != nullptr) || (java::narrow<board::ObstacleArea*>(p_other) != nullptr)));
}

geometry::planar::IntBox* BoardOutline::bounding_box() {
    geometry::planar::IntBox* result = java::narrow<geometry::planar::IntBox*>(geometry::planar::IntBox::EMPTY);
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (java::fr_assign(result, result->union_(curr_shape->bounding_box())));
    }
    }
    return java::narrow<geometry::planar::IntBox*>(result);
}

int32_t BoardOutline::first_layer() {
    return java::fr_num(0);
}

int32_t BoardOutline::last_layer() {
    return java::fr_num((this->board->layer_structure->arr.length - 1));
}

bool BoardOutline::is_on_layer(int32_t p_layer) {
    return java::fr_num(true);
}

void BoardOutline::translate_by(geometry::planar::Vector* p_vector) {
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (java::fr_assign(curr_shape, curr_shape->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    }
    }
    if ((!java::fr_eq(this->keepout_area, nullptr))) {
        (java::fr_assign(this->keepout_area, keepout_area->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    }
    (java::fr_assign(this->keepout_lines, nullptr));
}

void BoardOutline::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (java::fr_assign(curr_shape, curr_shape->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    }
    if ((!java::fr_eq(this->keepout_area, nullptr))) {
        (java::fr_assign(this->keepout_area, keepout_area->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    (java::fr_assign(this->keepout_lines, nullptr));
}

void BoardOutline::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    double angle = java::fr_num(java::lang::Math::toRadians(p_angle_in_degree));
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (java::fr_assign(curr_shape, curr_shape->rotate_approx(java::fr_num(angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))));
    }
    }
    if ((!java::fr_eq(this->keepout_area, nullptr))) {
        (java::fr_assign(this->keepout_area, keepout_area->rotate_approx(java::fr_num(angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))));
    }
    (java::fr_assign(this->keepout_lines, nullptr));
}

void BoardOutline::change_placement_side(geometry::planar::IntPoint* p_pole) {
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (java::fr_assign(curr_shape, curr_shape->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    }
    if ((!java::fr_eq(this->keepout_area, nullptr))) {
        (java::fr_assign(this->keepout_area, keepout_area->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    (java::fr_assign(this->keepout_lines, nullptr));
}

double BoardOutline::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(1);
}

int32_t BoardOutline::get_draw_priority() {
    return java::fr_num(boardgraphics::Drawable::MAX_DRAW_PRIORITY);
}

int32_t BoardOutline::shape_count() {
    return java::fr_num(this->shapes.length);
}

geometry::planar::PolylineShape* BoardOutline::get_shape(int32_t p_index) {
    if (((java::fr_cmp(p_index, 0) < 0) || (java::fr_cmp(p_index, this->shapes.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x42\x6f\x61\x72\x64\x4f\x75\x74\x6c\x69\x6e\x65\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 44));
        return nullptr;
    }
    return java::narrow<geometry::planar::PolylineShape*>(this->shapes[p_index]);
}

bool BoardOutline::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::BOARD_OUTLINE)));
}

java::Array<java::awt::Color> BoardOutline::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    java::Array<java::awt::Color> color_arr = java::Array<java::awt::Color>(this->board->layer_structure->arr.length);
    java::awt::Color draw_color = p_graphics_context->get_outline_color();
    for (int32_t i = 0; (java::fr_cmp(i, color_arr.length) < 0); ++i) {
        (java::fr_assign(color_arr[i], draw_color));
    }
    return color_arr;
}

geometry::planar::Area* BoardOutline::get_keepout_area() {
    if (java::fr_eq(this->keepout_area, nullptr)) {
        java::Array<geometry::planar::PolylineShape*> hole_arr = java::Array<geometry::planar::PolylineShape*>(this->shapes.length);
        for (int32_t i = 0; (java::fr_cmp(i, hole_arr.length) < 0); ++i) {
            (java::fr_assign(hole_arr[i], this->shapes[i]));
        }
        (java::fr_assign(this->keepout_area, new geometry::planar::PolylineArea(this->board->bounding_box, hole_arr)));
    }
    return java::narrow<geometry::planar::Area*>(this->keepout_area);
}

java::Array<geometry::planar::TileShape*> BoardOutline::get_keepout_lines() {
    if (java::fr_eq(this->keepout_lines, nullptr)) {
        (java::fr_assign(this->keepout_lines, java::Array<geometry::planar::TileShape*>(0)));
    }
    return this->keepout_lines;
}

void BoardOutline::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) {
    if ((java::fr_eq(p_graphics_context, nullptr) || (java::fr_cmp(p_intensity, 0) <= 0))) {
        return;
    }
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        java::Array<geometry::planar::FloatPoint*> draw_corners = curr_shape->corner_approx_arr();
        java::Array<geometry::planar::FloatPoint*> closed_draw_corners = java::Array<geometry::planar::FloatPoint*>((draw_corners.length + 1));
        java::arraycopy(draw_corners, 0, closed_draw_corners, 0, draw_corners.length);
        (java::fr_assign(closed_draw_corners[(closed_draw_corners.length - 1)], draw_corners[0]));
        p_graphics_context->draw(closed_draw_corners, java::fr_num(this->HALF_WIDTH), java::fr_deref(p_color_arr[0]), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(p_intensity));
    }
    }
}

board::Item* BoardOutline::copy(int32_t p_id_no) {
    return java::narrow<board::Item*>(new board::BoardOutline(this->shapes, this->clearance_class_no(), p_id_no, this->board));
}

void BoardOutline::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x62\x6f\x61\x72\x64\x5f\x6f\x75\x74\x6c\x69\x6e\x65", 13)));
    this->print_clearance_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

bool BoardOutline::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool BoardOutline::keepout_outside_outline_generated() {
    return java::fr_num(this->keepout_outside_outline);
}

void BoardOutline::generate_keepout_outside(bool p_value) {
    if (java::fr_eq(p_value, this->keepout_outside_outline)) {
        return;
    }
    (java::fr_assign(this->keepout_outside_outline, p_value));
    if ((java::fr_eq(this->board, nullptr) || java::fr_eq(this->board->search_tree_manager, nullptr))) {
        return;
    }
    this->board->search_tree_manager->remove(java::narrow<board::Item*>(this));
    this->board->search_tree_manager->insert(java::narrow<board::Item*>(this));
}

int32_t BoardOutline::line_count() {
    int32_t result = java::fr_num(0);
    for (auto* fr_fe_curr_shape : java::iterate(this->shapes)) {
        geometry::planar::PolylineShape* curr_shape = java::narrow<geometry::planar::PolylineShape*>(fr_fe_curr_shape);
{
        (result += curr_shape->border_line_count());
    }
    }
    return java::fr_num(result);
}

int32_t BoardOutline::get_half_width() {
    return java::fr_num(this->HALF_WIDTH);
}

java::Array<geometry::planar::TileShape*> BoardOutline::calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) {
    return p_search_tree->calculate_tree_shapes(this);
}
}
