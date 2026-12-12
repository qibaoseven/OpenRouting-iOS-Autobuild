#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Connectable.h"
#include "board/Item.h"
namespace board {
class Trace : public board::Item, public virtual board::Connectable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777233LL;
    Trace(int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual geometry::planar::Point* first_corner() = 0;
    virtual geometry::planar::Point* last_corner() = 0;
    virtual int32_t first_layer();
    virtual int32_t last_layer();
    virtual int32_t get_layer();
    virtual void set_layer(int32_t p_layer);
    virtual int32_t get_half_width();
    virtual double get_length() = 0;
    virtual int32_t get_compensated_half_width(board::ShapeSearchTree* p_search_tree);
    virtual bool is_obstacle(board::Item* p_other);
    virtual java::util::TreeSet<board::Item*>* get_start_contacts();
    virtual java::util::TreeSet<board::Item*>* get_end_contacts();
    virtual geometry::planar::Point* normal_contact_point(board::Item* p_other);
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts();
    virtual bool is_route();
    virtual bool is_tail();
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual int32_t get_draw_priority();
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts(geometry::planar::Point* p_point, bool p_ignore_net);
    virtual geometry::planar::Point* normal_contact_point(board::DrillItem* p_drill_item);
    virtual geometry::planar::Point* normal_contact_point(board::Trace* p_other);
    virtual bool is_drillable(int32_t p_net_no);
    virtual bool is_overlap();
    virtual bool is_shove_fixed();
    virtual geometry::planar::Point* nearest_end_point(geometry::planar::Point* p_from_point);
    virtual bool is_cycle();
    virtual int32_t shape_layer(int32_t p_index);
    virtual java::Array<geometry::planar::Point*> get_ratsnest_corners();
    virtual bool check_connection_to_pin(bool p_at_start) = 0;
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::util::TreeSet<board::Pin*>* touching_pins_at_end_corners();
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool validate();
    virtual bool combine() = 0;
    virtual java::util::Collection<board::PolylineTrace*>* split(geometry::planar::IntOctagon* p_clip_shape) = 0;
    virtual java::Array<board::Trace*> split(geometry::planar::Point* p_point) = 0;
    virtual bool pull_tight(board::PullTightAlgo* p_pull_tight_algo) = 0;
    int32_t half_width = 0;
    int32_t layer = 0;
    using board::Item::shape_layer;
    using board::Item::is_overlap;
    using board::Item::validate;
    using board::Item::first_layer;
    using board::Item::is_route;
    using board::Item::is_obstacle;
    using board::Item::is_shove_fixed;
    using board::Item::is_drillable;
    using board::Item::last_layer;
    using board::Connectable::get_normal_contacts;
    using board::Item::normal_contact_point;
    using board::Item::is_tail;
    using board::Item::is_selected_by_filter;
    using board::Item::get_ratsnest_corners;
    bool contains_net(int32_t p0) override { return board::Item::contains_net(p0); }
    bool shares_net_no(java::Array<int32_t> p0) override { return board::Item::shares_net_no(p0); }
    java::util::TreeSet<board::Item*>* get_all_contacts() override { return board::Item::get_all_contacts(); }
    java::util::TreeSet<board::Item*>* get_all_contacts(int32_t p0) override { return board::Item::get_all_contacts(p0); }
    java::util::TreeSet<board::Item*>* get_connected_set(int32_t p0) override { return board::Item::get_connected_set(p0); }
    Trace() = default;
    virtual ~Trace() = default;
};
}
