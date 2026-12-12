#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Item.h"
namespace board {
class ObstacleArea : public board::Item {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777234LL;
    ObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_cmp_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    ObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual geometry::planar::Area* get_area();
    virtual geometry::planar::Area* get_relative_area();
    virtual bool is_on_layer(int32_t p_layer);
    virtual int32_t first_layer();
    virtual int32_t last_layer();
    virtual int32_t get_layer();
    virtual geometry::planar::IntBox* bounding_box();
    virtual bool is_obstacle(board::Item* p_other);
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree);
    virtual int32_t tile_shape_count();
    virtual geometry::planar::TileShape* get_tile_shape(int32_t p_no);
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual int32_t get_draw_priority();
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity);
    virtual int32_t shape_layer(int32_t p_index);
    virtual geometry::planar::Vector* get_translation();
    virtual double get_rotation_in_degree();
    virtual bool get_side_changed();
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual void print_shape_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual java::Array<geometry::planar::TileShape*> split_to_convex();
    virtual void clear_derived_data();
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    QString name{};
    int32_t layer = 0;
    geometry::planar::Area* relative_area = nullptr;
    geometry::planar::Area* precalculated_absolute_area = nullptr;
    geometry::planar::Vector* translation = nullptr;
    double rotation_in_degree = 0;
    bool side_changed = false;
    static constexpr bool display_tree_shapes = false;
    using board::Item::bounding_box;
    using board::Item::shape_layer;
    using board::Item::translate_by;
    using board::Item::get_tile_shape;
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
    ObstacleArea();
    virtual ~ObstacleArea() = default;
};
}
