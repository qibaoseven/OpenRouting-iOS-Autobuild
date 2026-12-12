#include "gui/Cursor.h"
#include "gui/fr_package.h"

namespace gui {
java::awt::geom::Line2D* Cursor::VERTICAL_LINE = new java::awt::geom::Line2D::Double(0, -Cursor::MAX_COOR, 0, Cursor::MAX_COOR);

java::awt::geom::Line2D* Cursor::HORIZONTAL_LINE = new java::awt::geom::Line2D::Double(-Cursor::MAX_COOR, 0, Cursor::MAX_COOR, 0);

java::awt::geom::Line2D* Cursor::RIGHT_DIAGONAL_LINE = new java::awt::geom::Line2D::Double(-Cursor::MAX_COOR, -Cursor::MAX_COOR, Cursor::MAX_COOR, Cursor::MAX_COOR);

java::awt::geom::Line2D* Cursor::LEFT_DIAGONAL_LINE = new java::awt::geom::Line2D::Double(-Cursor::MAX_COOR, Cursor::MAX_COOR, Cursor::MAX_COOR, -Cursor::MAX_COOR);

Cursor::Cursor() {
    this->location_initialized = false;
}

gui::Cursor* Cursor::get_45_degree_cross_hair_cursor() {
    return java::narrow<gui::Cursor*>(new gui::Cursor_FortyfiveDegreeCrossHairCursor());
}

void Cursor::set_location(java::awt::geom::Point2D* p_location) {
    (java::fr_assign(this->x_coor, p_location->getX()));
    (java::fr_assign(this->y_coor, p_location->getY()));
    (java::fr_assign(this->location_initialized, true));
}

void Cursor::init_graphics(java::awt::Graphics2D* p_graphics) {
    java::awt::BasicStroke bs = java::awt::BasicStroke(0, java::awt::BasicStroke::CAP_ROUND, java::awt::BasicStroke::JOIN_ROUND);
    p_graphics->setStroke(bs);
    p_graphics->setRenderingHint(java::awt::RenderingHints::KEY_ANTIALIASING, java::awt::RenderingHints::VALUE_ANTIALIAS_ON);
    p_graphics->setColor(java::awt::Color::WHITE);
    p_graphics->setComposite(java::awt::AlphaComposite::getInstance(java::awt::AlphaComposite::SRC_OVER, 1));
}

void Cursor_FortyfiveDegreeCrossHairCursor::draw(java::awt::Graphics* p_graphics) {
    if (!gui::Cursor::location_initialized) {
        return;
    }
    java::awt::Graphics2D* g2 = java::narrow<java::awt::Graphics2D*>(java::narrow<java::awt::Graphics2D*>(p_graphics));
    this->init_graphics(java::narrow<java::awt::Graphics2D*>(g2));
    java::awt::geom::GeneralPath* draw_path = java::narrow<java::awt::geom::GeneralPath*>(java::awt::geom::GeneralPath(java::awt::geom::GeneralPath::WIND_EVEN_ODD));
    draw_path->append(gui::Cursor::VERTICAL_LINE, false);
    draw_path->append(gui::Cursor::HORIZONTAL_LINE, false);
    draw_path->append(gui::Cursor::RIGHT_DIAGONAL_LINE, false);
    draw_path->append(gui::Cursor::LEFT_DIAGONAL_LINE, false);
    g2->translate(this->x_coor, this->y_coor);
    g2->draw(draw_path);
}
}
