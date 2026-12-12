#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/DrillItem.h"
namespace board {
class Via : public board::DrillItem {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777185LL;
    Via(library::Padstack* p_padstack, geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, bool p_attach_allowed, board::BasicBoard* p_board);
    virtual board::Item* copy(int32_t p_id_no);
    virtual geometry::planar::Shape* get_shape(int32_t p_index);
    virtual library::Padstack* get_padstack();
    virtual void set_padstack(library::Padstack* p_padstack);
    virtual bool is_route();
    virtual bool is_obstacle(board::Item* p_other);
    virtual bool is_tail();
    virtual void change_placement_side(geometry::planar::IntPoint* p_pole);
    virtual void clear_derived_data();
    virtual bool is_selected_by_filter(board::ItemSelectionFilter* p_filter);
    virtual java::Array<java::awt::Color> get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context);
    virtual double get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual bool write(java::io::ObjectOutputStream* p_stream);
    library::Padstack* padstack = nullptr;
    bool attach_allowed = false;
    java::Array<geometry::planar::Shape*> precalculated_shapes{};
    using board::Item::is_route;
    using board::Item::is_obstacle;
    using board::Item::is_tail;
    using board::DrillItem::change_placement_side;
    using board::Item::write;
    using board::DrillItem::get_shape;
    using board::Item::is_selected_by_filter;
    using board::DrillItem::get_padstack;
    using board::DrillItem::clear_derived_data;
    using board::Item::copy;
    Via();
    virtual ~Via() = default;
};
}
