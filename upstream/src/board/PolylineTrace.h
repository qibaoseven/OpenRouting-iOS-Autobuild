#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Trace.h"
namespace board {
class PolylineTrace : public board::Trace {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777182LL;
    PolylineTrace(geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual bool is_on_layer(int32_t p_layer);
    virtual geometry::planar::Point* first_corner();
    virtual geometry::planar::Point* last_corner();
    virtual int32_t corner_count();
    virtual double get_length();
    virtual geometry::planar::IntBox* bounding_box();
    virtual void draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity);
    virtual geometry::planar::Polyline* polyline();
    virtual java::Array<geometry::planar::TileShape*> calculate_tree_shapes(board::ShapeSearchTree* p_search_tree);
    virtual int32_t tile_shape_count();
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual bool combine();
    virtual bool combine_at_start(bool p_ignore_areas);
    virtual bool combine_at_end(bool p_ignore_areas);
    virtual java::util::Collection<board::PolylineTrace*>* split(geometry::planar::IntOctagon* p_clip_shape);
    virtual bool split_inside_drill_pad_prohibited(int32_t p_line_no, geometry::planar::Line* p_line);
    virtual java::Array<board::Trace*> split(geometry::planar::Point* p_point);
    virtual java::Array<board::PolylineTrace*> split(int32_t p_line_no, geometry::planar::Line* p_new_end_line);
    virtual bool normalize(geometry::planar::IntOctagon* p_clip_shape);
    virtual bool pull_tight(board::PullTightAlgo* p_pull_tight_algo);
    virtual bool pull_tight(bool p_own_net_only, int32_t p_pull_tight_accuracy, datastructures::Stoppable* p_stoppable_thread);
    virtual bool smoothen_end_corners_fork(bool p_own_net_only, int32_t p_pull_tight_accuracy, datastructures::Stoppable* p_stoppable_thread);
    virtual geometry::planar::TileShape* get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index);
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    virtual void change(geometry::planar::Polyline* p_new_polyline);
    virtual bool check_connection_to_pin(bool p_at_start);
    virtual bool correct_connection_to_pin(bool p_at_start, board::AngleRestriction* p_angle_restriction);
    virtual bool swap_connection_to_pin(bool p_at_start);
    geometry::planar::Polyline* lines = nullptr;
    using board::Item::bounding_box;
    using board::Trace::last_corner;
    using board::Item::translate_by;
    using board::Trace::first_corner;
    using board::Trace::split;
    using board::Trace::get_length;
    using board::Trace::check_connection_to_pin;
    using board::Item::change_placement_side;
    using board::Item::calculate_tree_shapes;
    using board::Item::write;
    using board::Item::is_on_layer;
    using board::Item::turn_90_degree;
    using board::Item::tile_shape_count;
    using board::Item::draw;
    using board::Trace::pull_tight;
    using board::Connectable::get_trace_connection_shape;
    using board::Trace::combine;
    using board::Item::rotate_approx;
    using board::Item::copy;
    PolylineTrace() = default;
    virtual ~PolylineTrace() = default;
};
}
