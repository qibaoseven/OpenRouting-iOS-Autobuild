#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/Connectable.h"
#include "board/ObstacleArea.h"
namespace board {
class ConductionArea : public board::ObstacleArea, public virtual board::Connectable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777245LL;
    ConductionArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, int32_t p_id_no, int32_t p_group_no, QString p_name, bool p_is_obstacle, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual java::util::TreeSet<board::Item*>* get_normal_contacts();
    virtual geometry::planar::TileShape* get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index);
    virtual java::Array<geometry::planar::Point*> get_ratsnest_corners();
    virtual bool is_obstacle(board::Item* p_other);
    virtual bool get_is_obstacle();
    virtual void set_is_obstacle(bool p_value);
    virtual bool is_trace_obstacle(int32_t p_net_no);
    virtual bool is_drillable(int32_t p_net_no);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    bool is_obstacle_ = false;
    using board::ObstacleArea::get_draw_colors;
    using board::Item::is_obstacle;
    using board::ObstacleArea::is_obstacle;
    using board::Connectable::get_trace_connection_shape;
    using board::Connectable::get_normal_contacts;
    using board::ObstacleArea::print_info;
    using board::ObstacleArea::is_selected_by_filter;
    using board::Item::get_ratsnest_corners;
    using board::Item::is_drillable;
    using board::Item::is_trace_obstacle;
    using board::ObstacleArea::get_draw_intensity;
    using board::ObstacleArea::copy;
    bool contains_net(int32_t p0) override { return board::Item::contains_net(p0); }
    bool shares_net_no(java::Array<int32_t> p0) override { return board::Item::shares_net_no(p0); }
    java::util::TreeSet<board::Item*>* get_all_contacts() override { return board::Item::get_all_contacts(); }
    java::util::TreeSet<board::Item*>* get_all_contacts(int32_t p0) override { return board::Item::get_all_contacts(p0); }
    java::util::TreeSet<board::Item*>* get_connected_set(int32_t p0) override { return board::Item::get_connected_set(p0); }
    ConductionArea() = default;
    virtual ~ConductionArea() = default;
};
}
