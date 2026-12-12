#include "board/ComponentOutline.h"
#include "board/fr_package.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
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
ComponentOutline::ComponentOutline(geometry::planar::Area* p_area, bool p_is_front, geometry::planar::Vector* p_translation, double p_rotation_in_degree, int32_t p_component_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::Item(java::Array<int32_t>(0), 0, 0, p_component_no, p_fixed_state, p_board) {
    this->precalculated_absolute_area = nullptr;
    (java::fr_assign(this->relative_area, p_area));
    (java::fr_assign(this->is_front, p_is_front));
    (java::fr_assign(this->translation, p_translation));
    (java::fr_assign(this->rotation_in_degree, p_rotation_in_degree));
}

ComponentOutline::ComponentOutline() {
    this->precalculated_absolute_area = nullptr;
}

board::Item* ComponentOutline::copy(int32_t p_id_no) {
    return java::narrow<board::Item*>(new board::ComponentOutline(this->relative_area, this->is_front, this->translation, this->rotation_in_degree, this->get_component_no(), this->get_fixed_state(), this->board));
}

bool ComponentOutline::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    return java::fr_num(false);
}

int32_t ComponentOutline::get_layer() {
    int32_t result;
    if (this->is_front) {
        (java::fr_assign(result, 0));
    } else {
        (java::fr_assign(result, (this->board->get_layer_count() - 1)));
    }
    return java::fr_num(result);
}

int32_t ComponentOutline::first_layer() {
    return java::fr_num(this->get_layer());
}

int32_t ComponentOutline::last_layer() {
    return java::fr_num(this->get_layer());
}

bool ComponentOutline::is_on_layer(int32_t p_layer) {
    return java::fr_num(java::fr_eq(this->get_layer(), p_layer));
}

bool ComponentOutline::is_obstacle(board::Item* p_item) {
    return java::fr_num(false);
}

int32_t ComponentOutline::shape_layer(int32_t p_index) {
    return java::fr_num(this->get_layer());
}

int32_t ComponentOutline::tile_shape_count() {
    return java::fr_num(0);
}

java::Array<geometry::planar::TileShape*> ComponentOutline::calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) {
    return java::Array<geometry::planar::TileShape*>(0);
}

double ComponentOutline::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_component_outline_color_intensity());
}

java::Array<java::awt::Color> ComponentOutline::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    java::Array<java::awt::Color> color_arr = java::Array<java::awt::Color>(this->board->layer_structure->arr.length);
    java::awt::Color front_draw_color = p_graphics_context->get_component_color(java::fr_num(true));
    for (int32_t i = 0; (java::fr_cmp(i, (color_arr.length - 1)) < 0); ++i) {
        (java::fr_assign(color_arr[i], front_draw_color));
    }
    if ((java::fr_cmp(color_arr.length, 1) > 0)) {
        (java::fr_assign(color_arr[(color_arr.length - 1)], p_graphics_context->get_component_color(java::fr_num(false))));
    }
    return color_arr;
}

int32_t ComponentOutline::get_draw_priority() {
    return java::fr_num(boardgraphics::Drawable::MIDDLE_DRAW_PRIORITY);
}

void ComponentOutline::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) {
    if ((java::fr_eq(p_graphics_context, nullptr) || (java::fr_cmp(p_intensity, 0) <= 0))) {
        return;
    }
    java::awt::Color color = p_color_arr[this->get_layer()];
    double intensity = java::fr_num((p_graphics_context->get_layer_visibility(java::fr_num(this->get_layer())) * p_intensity));
    double draw_width = java::fr_num(java::lang::Math::min(this->board->communication->get_resolution(java::narrow<board::Unit*>(board::Unit::MIL)), 100));
    p_graphics_context->draw_boundary(this->get_area(), java::fr_num(draw_width), java::fr_deref(color), java::narrow<java::awt::Graphics*>(p_g), java::fr_num(intensity));
}

geometry::planar::IntBox* ComponentOutline::bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(this->get_area()->bounding_box());
}

void ComponentOutline::translate_by(geometry::planar::Vector* p_vector) {
    (java::fr_assign(this->translation, this->translation->add(p_vector)));
    this->clear_derived_data();
}

void ComponentOutline::change_placement_side(geometry::planar::IntPoint* p_pole) {
    (java::fr_assign(this->is_front, !this->is_front));
    geometry::planar::Point* rel_location = java::narrow<geometry::planar::Point*>(geometry::planar::Point::ZERO->translate_by(this->translation));
    (java::fr_assign(this->translation, rel_location->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))->difference_by(geometry::planar::Point::ZERO)));
    this->clear_derived_data();
}

void ComponentOutline::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    double turn_angle = java::fr_num(p_angle_in_degree);
    if ((!this->is_front && this->board->components->get_flip_style_rotate_first())) {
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

void ComponentOutline::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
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

geometry::planar::Area* ComponentOutline::get_area() {
    if (java::fr_eq(this->precalculated_absolute_area, nullptr)) {
        if (java::fr_eq(this->relative_area, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4f\x62\x73\x74\x61\x63\x6c\x65\x41\x72\x65\x61\x2e\x67\x65\x74\x5f\x61\x72\x65\x61\x3a\x20\x61\x72\x65\x61\x20\x69\x73\x20\x6e\x75\x6c\x6c", 35));
            return nullptr;
        }
        geometry::planar::Area* turned_area = java::narrow<geometry::planar::Area*>(this->relative_area);
        if ((!this->is_front && !this->board->components->get_flip_style_rotate_first())) {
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
        if ((!this->is_front && this->board->components->get_flip_style_rotate_first())) {
            (java::fr_assign(turned_area, turned_area->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(geometry::planar::Point::ZERO))));
        }
        (java::fr_assign(this->precalculated_absolute_area, turned_area->translate_by(java::narrow<geometry::planar::Vector*>(this->translation))));
    }
    return java::narrow<geometry::planar::Area*>(this->precalculated_absolute_area);
}

void ComponentOutline::clear_derived_data() {
    (java::fr_assign(this->precalculated_absolute_area, nullptr));
}

void ComponentOutline::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {

}

bool ComponentOutline::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}
}
