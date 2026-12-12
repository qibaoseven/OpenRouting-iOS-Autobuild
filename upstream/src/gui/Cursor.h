#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/Cursor.h"
namespace gui {
class Cursor : public virtual java::lang::Object {
public:
    static gui::Cursor* get_45_degree_cross_hair_cursor();
    virtual void draw(java::awt::Graphics* p_graphics) = 0;
    virtual void set_location(java::awt::geom::Point2D* p_location);
    static void init_graphics(java::awt::Graphics2D* p_graphics);
    double x_coor = 0;
    double y_coor = 0;
    bool location_initialized = false;
    static constexpr double MAX_COOR = 1000;
    static java::awt::geom::Line2D* VERTICAL_LINE;
    static java::awt::geom::Line2D* HORIZONTAL_LINE;
    static java::awt::geom::Line2D* RIGHT_DIAGONAL_LINE;
    static java::awt::geom::Line2D* LEFT_DIAGONAL_LINE;
    Cursor();
    virtual ~Cursor() = default;
};
class Cursor_FortyfiveDegreeCrossHairCursor : public gui::Cursor {
public:
    virtual void draw(java::awt::Graphics* p_graphics);
    using gui::Cursor::draw;
    Cursor_FortyfiveDegreeCrossHairCursor() = default;
    virtual ~Cursor_FortyfiveDegreeCrossHairCursor() = default;
};
}
