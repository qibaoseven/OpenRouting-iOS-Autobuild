#include "board/ComponentObstacleArea.h"
#include "board/fr_package.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Vector.h"
#include "boardgraphics/GraphicsContext.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Area.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
ComponentObstacleArea::ComponentObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_type, int32_t p_id_no, int32_t p_component_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::ObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, java::Array<int32_t>(0), p_clearance_type, p_id_no, p_component_no, p_name, p_fixed_state, p_board) {

}

board::Item* ComponentObstacleArea::copy(int32_t p_id_no) {
    return java::narrow<board::Item*>(new board::ComponentObstacleArea(this->get_relative_area(), this->get_layer(), this->get_translation(), this->get_rotation_in_degree(), this->get_side_changed(), this->clearance_class_no(), p_id_no, this->get_component_no(), this->name, this->get_fixed_state(), board));
}

bool ComponentObstacleArea::is_obstacle(board::Item* p_other) {
    return java::fr_num((((!java::fr_eq(p_other, this)) && (java::narrow<board::ComponentObstacleArea*>(p_other) != nullptr)) && (!java::fr_eq(p_other->get_component_no(), this->get_component_no()))));
}

bool ComponentObstacleArea::is_trace_obstacle(int32_t p_net_no) {
    return java::fr_num(false);
}

bool ComponentObstacleArea::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::COMPONENT_KEEPOUT)));
}

java::Array<java::awt::Color> ComponentObstacleArea::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    return p_graphics_context->get_place_obstacle_colors();
}

double ComponentObstacleArea::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_place_obstacle_color_intensity());
}

bool ComponentObstacleArea::is_selectrd_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::COMPONENT_KEEPOUT)));
}

void ComponentObstacleArea::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x6b\x65\x65\x70\x6f\x75\x74", 17)));
    this->print_shape_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_violation_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}
}
