#include "board/ObstacleArea.h"
#include "board/fr_package.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/FloatPoint.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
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
ObstacleArea::ObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_cmp_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::Item(p_net_no_arr, p_clearance_type, p_id_no, p_cmp_no, p_fixed_state, p_board) {
    this->precalculated_absolute_area = nullptr;
    (java::fr_assign(this->relative_area, p_area));
    (java::fr_assign(this->layer, p_layer));
    (java::fr_assign(this->translation, p_translation));
    (java::fr_assign(this->rotation_in_degree, p_rotation_in_degree));
    (java::fr_assign(this->side_changed, p_side_changed));
    (java::fr_assign(this->name, p_name));
}

ObstacleArea::ObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : ObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, java::Array<int32_t>(0), p_clearance_type, p_id_no, p_group_no, p_name, p_fixed_state, p_board) {

}

ObstacleArea::ObstacleArea() {
    this->precalculated_absolute_area = nullptr;
}

board::Item* ObstacleArea::copy(int32_t p_id_no) {
    java::Array<int32_t> copied_net_nos = java::Array<int32_t>(net_no_arr.length);
    java::arraycopy(net_no_arr, 0, copied_net_nos, 0, net_no_arr.length);
    return java::narrow<board::Item*>(new board::ObstacleArea(this->relative_area, this->layer, this->translation, this->rotation_in_degree, this->side_changed, copied_net_nos, this->clearance_class_no(), p_id_no, this->get_component_no(), this->name, this->get_fixed_state(), board));
}

geometry::planar::Area* ObstacleArea::get_area() {
    if (java::fr_eq(this->precalculated_absolute_area, nullptr)) {
        if (java::fr_eq(this->relative_area, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4f\x62\x73\x74\x61\x63\x6c\x65\x41\x72\x65\x61\x2e\x67\x65\x74\x5f\x61\x72\x65\x61\x3a\x20\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 35));
            return nullptr;
        }
        geometry::planar::Area* turned_area = java::narrow<geometry::planar::Area*>(this->relative_area);
        if ((this->side_changed && !this->board->components->get_flip_style_rotate_first())) {
            (java::fr_assign(turned_area, turned_area->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(geometry::planar::Point::ZERO))));
        }
        if ((!java::fr_eq(this->rotation_in_degree, 0))) {
            double rotation = java::fr_num(this->rotation_in_degree);
            if (java::fr_eq(java::fr_mod(rotation, 90), 0)) {
                (java::fr_assign(turned_area, turned_area->turn_90_degree(java::fr_num((static_cast<int32_t>(rotation) / 90)), java::narrow<geometry::planar::IntPoint*>(geometry::planar::Point::ZERO))));
            } else {
                (java::fr_assign(turned_area, turned_area->rotate_approx(java::fr_num(java::lang::Math::toRadians(rotation)), java::narrow<geometry::planar::FloatPoint*>(geometry::planar::FloatPoint::ZERO))));
            }
        }
        if ((this->side_changed && this->board->components->get_flip_style_rotate_first())) {
            (java::fr_assign(turned_area, turned_area->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(geometry::planar::Point::ZERO))));
        }
        (java::fr_assign(this->precalculated_absolute_area, turned_area->translate_by(java::narrow<geometry::planar::Vector*>(this->translation))));
    }
    return java::narrow<geometry::planar::Area*>(this->precalculated_absolute_area);
}

geometry::planar::Area* ObstacleArea::get_relative_area() {
    return java::narrow<geometry::planar::Area*>(this->relative_area);
}

bool ObstacleArea::is_on_layer(int32_t p_layer) {
    return java::fr_num(java::fr_eq(this->layer, p_layer));
}

int32_t ObstacleArea::first_layer() {
    return java::fr_num(this->layer);
}

int32_t ObstacleArea::last_layer() {
    return java::fr_num(this->layer);
}

int32_t ObstacleArea::get_layer() {
    return java::fr_num(this->layer);
}

geometry::planar::IntBox* ObstacleArea::bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(this->get_area()->bounding_box());
}

bool ObstacleArea::is_obstacle(board::Item* p_other) {
    if (p_other->shares_net(java::narrow<board::Item*>(this))) {
        return java::fr_num(false);
    }
    return java::fr_num(((java::narrow<board::Trace*>(p_other) != nullptr) || (java::narrow<board::Via*>(p_other) != nullptr)));
}

java::Array<geometry::planar::TileShape*> ObstacleArea::calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) {
    return p_search_tree->calculate_tree_shapes(this);
}

int32_t ObstacleArea::tile_shape_count() {
    java::Array<geometry::planar::TileShape*> tile_shapes = this->split_to_convex();
    if (java::fr_eq(tile_shapes, nullptr)) {
        return java::fr_num(0);
    }
    return java::fr_num(tile_shapes.length);
}

geometry::planar::TileShape* ObstacleArea::get_tile_shape(int32_t p_no) {
    java::Array<geometry::planar::TileShape*> tile_shapes = this->split_to_convex();
    if (((java::fr_eq(tile_shapes, nullptr) || (java::fr_cmp(p_no, 0) < 0)) || (java::fr_cmp(p_no, tile_shapes.length) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6e\x76\x65\x78\x4f\x62\x73\x74\x61\x63\x6c\x65\x2e\x67\x65\x74\x5f\x74\x69\x6c\x65\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 48));
        return nullptr;
    }
    return java::narrow<geometry::planar::TileShape*>(tile_shapes[p_no]);
}

void ObstacleArea::translate_by(geometry::planar::Vector* p_vector) {
    (java::fr_assign(this->translation, this->translation->add(p_vector)));
    this->clear_derived_data();
}

void ObstacleArea::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    (this->rotation_in_degree += (p_factor * 90));
    while ((java::fr_cmp(this->rotation_in_degree, 360) >= 0)) {
            (this->rotation_in_degree -= 360);
        }
    while ((java::fr_cmp(this->rotation_in_degree, 0) < 0)) {
            (this->rotation_in_degree += 360);
        }
    geometry::planar::Point* rel_location = java::narrow<geometry::planar::Point*>(geometry::planar::Point::ZERO->translate_by(this->translation));
    (java::fr_assign(this->translation, rel_location->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))->difference_by(geometry::planar::Point::ZERO)));
    this->clear_derived_data();
}

void ObstacleArea::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    double turn_angle = java::fr_num(p_angle_in_degree);
    if ((this->side_changed && this->board->components->get_flip_style_rotate_first())) {
        (java::fr_assign(turn_angle, (360 - p_angle_in_degree)));
    }
    (this->rotation_in_degree += turn_angle);
    while ((java::fr_cmp(this->rotation_in_degree, 360) >= 0)) {
            (this->rotation_in_degree -= 360);
        }
    while ((java::fr_cmp(this->rotation_in_degree, 0) < 0)) {
            (this->rotation_in_degree += 360);
        }
    geometry::planar::FloatPoint* new_translation = java::narrow<geometry::planar::FloatPoint*>(this->translation->to_float()->rotate(java::fr_num(java::lang::Math::toRadians(p_angle_in_degree)), java::narrow<geometry::planar::FloatPoint*>(p_pole)));
    (java::fr_assign(this->translation, new_translation->round()->difference_by(geometry::planar::Point::ZERO)));
    this->clear_derived_data();
}

void ObstacleArea::change_placement_side(geometry::planar::IntPoint* p_pole) {
    (java::fr_assign(this->side_changed, !this->side_changed));
    if ((!java::fr_eq(this->board, nullptr))) {
        (java::fr_assign(this->layer, ((this->board->get_layer_count() - this->layer) - 1)));
    }
    geometry::planar::Point* rel_location = java::narrow<geometry::planar::Point*>(geometry::planar::Point::ZERO->translate_by(this->translation));
    (java::fr_assign(this->translation, rel_location->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))->difference_by(geometry::planar::Point::ZERO)));
    this->clear_derived_data();
}

bool ObstacleArea::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::KEEPOUT)));
}

java::Array<java::awt::Color> ObstacleArea::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    return p_graphics_context->get_obstacle_colors();
}

double ObstacleArea::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_obstacle_color_intensity());
}

int32_t ObstacleArea::get_draw_priority() {
    return java::fr_num(boardgraphics::Drawable::MIN_DRAW_PRIORITY);
}

void ObstacleArea::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) {
    if ((java::fr_eq(p_graphics_context, nullptr) || (java::fr_cmp(p_intensity, 0) <= 0))) {
        return;
    }
    java::awt::Color color = p_color_arr[this->layer];
    double intensity = java::fr_num((p_graphics_context->get_layer_visibility(java::fr_num(this->layer)) * p_intensity));
    p_graphics_context->fill_area(this->get_area(), java::narrow<java::awt::Graphics*>(p_g), java::fr_deref(color), java::fr_num(intensity));
    if (((java::fr_cmp(intensity, 0) > 0) && this->display_tree_shapes)) {
        board::ShapeSearchTree* default_tree = java::narrow<board::ShapeSearchTree*>(this->board->search_tree_manager->get_default_tree());
        for (int32_t i = 0; (java::fr_cmp(i, this->tree_shape_count(java::narrow<datastructures::ShapeTree*>(default_tree))) < 0); ++i) {
            p_graphics_context->draw_boundary(this->get_tree_shape(java::narrow<datastructures::ShapeTree*>(default_tree), java::fr_num(i)), java::fr_num(1), java::fr_deref(java::awt::Color::white), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(1));
        }
    }
}

int32_t ObstacleArea::shape_layer(int32_t p_index) {
    return java::fr_num(this->layer);
}

geometry::planar::Vector* ObstacleArea::get_translation() {
    return java::narrow<geometry::planar::Vector*>(this->translation);
}

double ObstacleArea::get_rotation_in_degree() {
    return java::fr_num(this->rotation_in_degree);
}

bool ObstacleArea::get_side_changed() {
    return java::fr_num(this->side_changed);
}

void ObstacleArea::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7)));
    int32_t cmp_no = java::fr_num(this->get_component_no());
    if ((java::fr_cmp(cmp_no, 0) > 0)) {
        p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x66\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74", 12))) + QString::fromUtf8("\x20", 1)));
        board::Component* component = java::narrow<board::Component*>(this->board->components->get(cmp_no));
        p_window->append(component->name, resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x69\x6e\x66\x6f", 14)), java::narrow<board::ObjectInfoPanel_Printable*>(component));
    }
    this->print_shape_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_item_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

void ObstacleArea::print_shape_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)));
    geometry::planar::FloatPoint* center = java::narrow<geometry::planar::FloatPoint*>(this->get_area()->get_border()->centre_of_gravity());
    p_window->append(center);
    java::lang::Integer* hole_count = java::lang::Integer::valueOf(java::fr_num(this->relative_area->get_holes().length));
    if ((java::fr_cmp(hole_count, 0) > 0)) {
        p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x77\x69\x74\x68", 4))) + QString::fromUtf8("\x20", 1)));
        java::text::NumberFormat* nf = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_locale));
        p_window->append(nf->format(hole_count));
        if (java::fr_eq(hole_count, 1)) {
            p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x68\x6f\x6c\x65", 4))));
        } else {
            p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x68\x6f\x6c\x65\x73", 5))));
        }
    }
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8))) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->board->layer_structure->arr[this->get_layer()]->name);
}

java::Array<geometry::planar::TileShape*> ObstacleArea::split_to_convex() {
    if (java::fr_eq(this->relative_area, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x62\x73\x74\x61\x63\x6c\x65\x41\x72\x65\x61\x2e\x73\x70\x6c\x69\x74\x5f\x74\x6f\x5f\x63\x6f\x6e\x76\x65\x78\x3a\x20\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 42));
        return {};
    }
    return this->get_area()->split_to_convex();
}

void ObstacleArea::clear_derived_data() {
    board::Item::clear_derived_data();
    (java::fr_assign(this->precalculated_absolute_area, nullptr));
}

bool ObstacleArea::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}
}
