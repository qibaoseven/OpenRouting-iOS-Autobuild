#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/DrillItem.h"
namespace board {
class Pin : public board::DrillItem {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777181LL;
    Pin(int32_t p_component_no, int32_t p_pin_no, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual geometry::planar::Vector* relative_location();
    virtual geometry::planar::Point* get_center();
    virtual library::Padstack* get_padstack();
    virtual board::Item* copy(int32_t p_id_no);
    virtual QString name();
    virtual int32_t get_index_in_package();
    virtual geometry::planar::Shape* get_shape(int32_t p_index);
    virtual int32_t get_padstack_layer(int32_t p_index);
    virtual java::util::Collection<board::Pin_TraceExitRestriction*>* get_trace_exit_restrictions(int32_t p_layer);
    virtual bool has_trace_exit_restrictions();
    virtual bool drill_allowed();
    virtual bool is_obstacle(board::Item* p_other);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole);
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual void clear_derived_data();
    virtual java::util::TreeSet<board::Pin*>* get_swappable_pins();
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual bool swap(board::Pin* p_other);
    virtual board::Pin* get_changed_to();
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    virtual bool is_placed_on_front();
    virtual double get_min_width(int32_t p_layer);
    virtual int32_t get_trace_neckdown_halfwidth(int32_t p_layer);
    virtual double get_max_width(int32_t p_layer);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual geometry::planar::Direction* calc_nearest_exit_restriction_direction(geometry::planar::Polyline* p_trace_polyline, int32_t p_trace_half_width, int32_t p_layer);
    virtual geometry::planar::FloatPoint* nearest_trace_exit_corner(geometry::planar::FloatPoint* p_from_point, int32_t p_trace_half_width, int32_t p_layer);
    int32_t pin_no = 0;
    board::Pin* changed_to = nullptr;
    java::Array<geometry::planar::Shape*> precalculated_shapes{};
    using board::DrillItem::change_placement_side;
    using board::DrillItem::clear_derived_data;
    using board::Item::is_obstacle;
    using board::Item::write;
    using board::DrillItem::get_shape;
    using board::DrillItem::get_center;
    using board::DrillItem::turn_90_degree;
    using board::DrillItem::is_placed_on_front;
    using board::Item::is_selected_by_filter;
    using board::DrillItem::get_padstack;
    using board::DrillItem::rotate_approx;
    using board::Item::copy;
    Pin();
    virtual ~Pin() = default;
};
class Pin_TraceExitRestriction : public virtual java::lang::Object {
public:
    Pin_TraceExitRestriction(geometry::planar::Direction* p_direction, double p_min_length);
    geometry::planar::Direction* direction = nullptr;
    double min_length = 0;
    Pin_TraceExitRestriction() = default;
    virtual ~Pin_TraceExitRestriction() = default;
};
}
