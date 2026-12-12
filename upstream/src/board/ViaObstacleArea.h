#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObstacleArea.h"
namespace board {
class ViaObstacleArea : public board::ObstacleArea {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777232LL;
    ViaObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    ViaObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual bool is_obstacle(board::Item* p_other);
    virtual bool is_trace_obstacle(int32_t p_net_no);
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    using board::ObstacleArea::get_draw_colors;
    using board::Item::is_obstacle;
    using board::ObstacleArea::is_obstacle;
    using board::ObstacleArea::print_info;
    using board::ObstacleArea::is_selected_by_filter;
    using board::Item::is_trace_obstacle;
    using board::ObstacleArea::get_draw_intensity;
    using board::ObstacleArea::copy;
    ViaObstacleArea() = default;
    virtual ~ViaObstacleArea() = default;
};
}
