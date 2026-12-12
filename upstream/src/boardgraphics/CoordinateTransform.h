#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace boardgraphics {
class CoordinateTransform : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777241LL;
    CoordinateTransform(geometry::planar::IntBox* p_design_box, java::awt::Dimension p_panel_bounds);
    CoordinateTransform(boardgraphics::CoordinateTransform* p_coordinate_transform);
    virtual double board_to_screen(double p_val);
    virtual double screen_to_board(double p_val);
    virtual java::awt::geom::Point2D* board_to_screen(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::FloatPoint* screen_to_board(java::awt::geom::Point2D* p_point);
    virtual double board_to_screen_angle(double p_angle);
    virtual java::awt::Rectangle* board_to_screen(geometry::planar::IntBox* p_box);
    virtual geometry::planar::IntBox* screen_to_board(java::awt::geom::Rectangle2D* p_rect);
    virtual void set_mirror_left_right(bool p_value);
    virtual bool is_mirror_left_right();
    virtual void set_mirror_top_bottom(bool p_value);
    virtual bool is_mirror_top_bottom();
    virtual void set_rotation(double p_value);
    virtual double get_rotation();
    virtual int32_t get_90_degree_rotation();
    geometry::planar::IntBox* design_box = nullptr;
    geometry::planar::IntBox* design_box_with_offset = nullptr;
    java::awt::Dimension screen_bounds{};
    double scale_factor = 0;
    double display_x_offset = 0;
    double display_y_offset = 0;
    bool mirror_left_right = false;
    bool mirror_top_bottom = false;
    double rotation = 0;
    geometry::planar::FloatPoint* rotation_pole = nullptr;
    CoordinateTransform();
    virtual ~CoordinateTransform() = default;
};
}
