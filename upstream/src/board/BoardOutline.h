#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Item.h"
namespace board {
class BoardOutline : public board::Item {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777251LL;
    BoardOutline(java::Array<geometry::planar::PolylineShape*> p_shapes, int32_t p_clearance_class_no, int32_t p_id_no, board::BasicBoard* p_board);
    virtual int32_t tile_shape_count();
    virtual int32_t shape_layer(int32_t p_index);
    virtual bool is_obstacle(board::Item* p_other);
    virtual geometry::planar::IntBox* bounding_box();
    virtual int32_t first_layer();
    virtual int32_t last_layer();
    virtual bool is_on_layer(int32_t p_layer);
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual int32_t get_draw_priority();
    virtual int32_t shape_count();
    virtual geometry::planar::PolylineShape* get_shape(int32_t p_index);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual geometry::planar::Area* get_keepout_area();
    virtual java::Array<geometry::planar::TileShape*> get_keepout_lines();
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity);
    virtual board::Item* copy(int32_t p_id_no);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    virtual bool keepout_outside_outline_generated();
    virtual void generate_keepout_outside(bool p_value);
    virtual int32_t line_count();
    virtual int32_t get_half_width();
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree);
    java::Array<geometry::planar::PolylineShape*> shapes{};
    geometry::planar::Area* keepout_area = nullptr;
    java::Array<geometry::planar::TileShape*> keepout_lines{};
    bool keepout_outside_outline = false;
    static constexpr int32_t HALF_WIDTH = 100;
    using board::Item::bounding_box;
    using board::Item::shape_layer;
    using board::Item::translate_by;
    using board::Item::change_placement_side;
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
    BoardOutline();
    virtual ~BoardOutline() = default;
};
}
