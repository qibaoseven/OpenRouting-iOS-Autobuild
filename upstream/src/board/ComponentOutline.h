#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Item.h"
namespace board {
class ComponentOutline : public board::Item {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777247LL;
    ComponentOutline(geometry::planar::Area* p_area, bool p_is_front, geometry::planar::Vector* p_translation, double p_rotation_in_degree, int32_t p_component_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual int32_t get_layer();
    virtual int32_t first_layer();
    virtual int32_t last_layer();
    virtual bool is_on_layer(int32_t p_layer);
    virtual bool is_obstacle(board::Item* p_item);
    virtual int32_t shape_layer(int32_t p_index);
    virtual int32_t tile_shape_count();
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual int32_t get_draw_priority();
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity);
    virtual geometry::planar::IntBox* bounding_box();
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual geometry::planar::Area* get_area();
    virtual void clear_derived_data();
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    geometry::planar::Area* relative_area = nullptr;
    geometry::planar::Area* precalculated_absolute_area = nullptr;
    geometry::planar::Vector* translation = nullptr;
    double rotation_in_degree = 0;
    bool is_front = false;
    using board::Item::bounding_box;
    using board::Item::shape_layer;
    using board::Item::translate_by;
    using board::Item::change_placement_side;
    using board::Item::clear_derived_data;
    using board::Item::first_layer;
    using board::Item::is_obstacle;
    using board::Item::calculate_tree_shapes;
    using board::Item::write;
    using board::Item::is_on_layer;
    using board::Item::turn_90_degree;
    using board::Item::last_layer;
    using board::Item::tile_shape_count;
    using board::Item::draw;
    using board::Item::is_selected_by_filter;
    using board::Item::rotate_approx;
    using board::Item::copy;
    ComponentOutline();
    virtual ~ComponentOutline() = default;
};
}
