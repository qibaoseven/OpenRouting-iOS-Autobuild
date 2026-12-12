#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Connectable.h"
#include "board/Item.h"
namespace board {
class DrillItem : public board::Item, public virtual board::Connectable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777179LL;
    DrillItem(geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual void move_by(geometry::planar::Vector* p_vector);
    virtual int32_t shape_layer(int32_t p_index);
    virtual bool is_on_layer(int32_t p_layer);
    virtual int32_t first_layer();
    virtual int32_t last_layer();
    virtual geometry::planar::Shape* get_shape(int32_t p_index) = 0;
    virtual geometry::planar::IntBox* bounding_box();
    virtual int32_t tile_shape_count();
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree);
    virtual double smallest_radius();
    virtual geometry::planar::Point* get_center();
    virtual void set_center(geometry::planar::Point* p_center);
    virtual library::Padstack* get_padstack() = 0;
    virtual geometry::planar::TileShape* get_tree_shape_on_layer(board::ShapeSearchTree* p_tree, int32_t p_layer);
    virtual geometry::planar::TileShape* get_tile_shape_on_layer(int32_t p_layer);
    virtual geometry::planar::Shape* get_shape_on_layer(int32_t p_layer);
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts();
    virtual geometry::planar::Point* normal_contact_point(board::Item* p_other);
    virtual geometry::planar::Point* normal_contact_point(board::DrillItem* p_other);
    virtual geometry::planar::Point* normal_contact_point(board::Trace* p_trace);
    virtual java::Array<geometry::planar::Point*> get_ratsnest_corners();
    virtual geometry::planar::TileShape* get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index);
    virtual bool is_placed_on_front();
    virtual double min_width();
    virtual void clear_derived_data();
    virtual int32_t get_draw_priority();
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity);
    geometry::planar::Point* center = nullptr;
    double precalculated_min_width = 0;
    int32_t precalculated_first_layer = 0;
    int32_t precalculated_last_layer = 0;
    using board::Item::bounding_box;
    using board::Item::shape_layer;
    using board::Item::translate_by;
    using board::Item::get_ratsnest_corners;
    using board::Item::change_placement_side;
    using board::Item::clear_derived_data;
    using board::Item::first_layer;
    using board::Item::calculate_tree_shapes;
    using board::Item::is_on_layer;
    using board::Item::turn_90_degree;
    using board::Item::last_layer;
    using board::Item::tile_shape_count;
    using board::Item::move_by;
    using board::Connectable::get_normal_contacts;
    using board::Item::draw;
    using board::Item::normal_contact_point;
    using board::Connectable::get_trace_connection_shape;
    using board::Item::rotate_approx;
    bool contains_net(int32_t p0) override { return board::Item::contains_net(p0); }
    bool shares_net_no(java::Array<int32_t> p0) override { return board::Item::shares_net_no(p0); }
    java::util::TreeSet<board::Item*>* get_all_contacts() override { return board::Item::get_all_contacts(); }
    java::util::TreeSet<board::Item*>* get_all_contacts(int32_t p0) override { return board::Item::get_all_contacts(p0); }
    java::util::TreeSet<board::Item*>* get_connected_set(int32_t p0) override { return board::Item::get_connected_set(p0); }
    DrillItem();
    virtual ~DrillItem() = default;
};
class DrillItem_TraceInfo : public virtual java::lang::Object {
public:
    DrillItem_TraceInfo(int32_t p_layer, int32_t p_half_width, int32_t p_clearance_type);
    virtual int32_t compareTo(board::DrillItem_TraceInfo* p_other);
    int32_t layer = 0;
    int32_t half_width = 0;
    int32_t clearance_type = 0;
    DrillItem_TraceInfo() = default;
    virtual ~DrillItem_TraceInfo() = default;
};
}
