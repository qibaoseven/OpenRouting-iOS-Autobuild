#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class CoordinateTransform : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777231LL;
    CoordinateTransform(double p_scale_factor, double p_base_x, double p_base_y);
    virtual double board_to_dsn(double p_val);
    virtual double dsn_to_board(double p_val);
    virtual java::Array<double> board_to_dsn(geometry::planar::FloatPoint* p_point);
    virtual java::Array<double> board_to_dsn_rel(geometry::planar::FloatPoint* p_point);
    virtual java::Array<double> board_to_dsn(java::Array<geometry::planar::FloatPoint*> p_points);
    virtual java::Array<double> board_to_dsn(java::Array<geometry::planar::Line*> p_lines);
    virtual java::Array<double> board_to_dsn_rel(java::Array<geometry::planar::FloatPoint*> p_points);
    virtual java::Array<double> board_to_dsn(geometry::planar::Vector* p_vector);
    virtual geometry::planar::FloatPoint* dsn_to_board(java::Array<double> p_tuple);
    virtual geometry::planar::FloatPoint* dsn_to_board_rel(java::Array<double> p_tuple);
    virtual java::Array<double> board_to_dsn(geometry::planar::IntBox* p_box);
    virtual java::Array<double> board_to_dsn_rel(geometry::planar::IntBox* p_box);
    virtual designformats::specctra::Shape* board_to_dsn(geometry::planar::Shape* p_board_shape, designformats::specctra::Layer* p_layer);
    virtual designformats::specctra::Shape* board_to_dsn_rel(geometry::planar::Shape* p_board_shape, designformats::specctra::Layer* p_layer);
    double scale_factor = 0;
    double base_x = 0;
    double base_y = 0;
    CoordinateTransform() = default;
    virtual ~CoordinateTransform() = default;
};
}}
