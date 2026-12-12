#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class CoordinateTransform : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777244LL;
    CoordinateTransform(double p_user_unit_factor, board::Unit* p_user_unit, double p_board_unit_factor, board::Unit* p_board_unit);
    virtual double board_to_user(double p_value);
    virtual double user_to_board(double p_value);
    double user_to_board(java::lang::Float* p_value)
    {
        return user_to_board(p_value ? p_value->floatValue() : 0.0);
    }
    double user_to_board(java::lang::Number* p_value)
    {
        return user_to_board(p_value ? p_value->doubleValue() : 0.0);
    }
    virtual geometry::planar::FloatPoint* board_to_user(geometry::planar::FloatPoint* p_point);
    virtual geometry::planar::FloatPoint* user_to_board(geometry::planar::FloatPoint* p_point);
    virtual board::PrintableShape* board_to_user(geometry::planar::Shape* p_shape, java::util::Locale p_locale);
    virtual board::PrintableShape_Circle* board_to_user(geometry::planar::Circle* p_circle, java::util::Locale p_locale);
    virtual board::PrintableShape_Rectangle* board_to_user(geometry::planar::IntBox* p_box, java::util::Locale p_locale);
    virtual board::PrintableShape_Polygon* board_to_user(geometry::planar::PolylineShape* p_shape, java::util::Locale p_locale);
    board::Unit* user_unit = nullptr;
    double user_unit_factor = 0;
    board::Unit* board_unit = nullptr;
    double board_unit_factor = 0;
    double scale_factor = 0;
    CoordinateTransform() = default;
    virtual ~CoordinateTransform() = default;
};
}
