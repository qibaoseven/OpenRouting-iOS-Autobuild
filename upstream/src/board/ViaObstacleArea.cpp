#include "board/ViaObstacleArea.h"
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
ViaObstacleArea::ViaObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::ObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, p_net_no_arr, p_clearance_type, p_id_no, p_group_no, p_name, p_fixed_state, p_board) {

}

ViaObstacleArea::ViaObstacleArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, QString p_name, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : ViaObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, java::Array<int32_t>(0), p_clearance_type, p_id_no, p_group_no, p_name, p_fixed_state, p_board) {

}

board::Item* ViaObstacleArea::copy(int32_t p_id_no) {
    java::Array<int32_t> copied_net_nos = java::Array<int32_t>(net_no_arr.length);
    java::arraycopy(net_no_arr, 0, copied_net_nos, 0, net_no_arr.length);
    return java::narrow<board::Item*>(new board::ViaObstacleArea(this->get_relative_area(), this->get_layer(), this->get_translation(), this->get_rotation_in_degree(), this->get_side_changed(), copied_net_nos, this->clearance_class_no(), p_id_no, this->get_component_no(), this->name, this->get_fixed_state(), board));
}

bool ViaObstacleArea::is_obstacle(board::Item* p_other) {
    if (p_other->shares_net(java::narrow<board::Item*>(this))) {
        return java::fr_num(false);
    }
    return java::fr_num((java::narrow<board::Via*>(p_other) != nullptr));
}

bool ViaObstacleArea::is_trace_obstacle(int32_t p_net_no) {
    return java::fr_num(false);
}

bool ViaObstacleArea::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::VIA_KEEPOUT)));
}

void ViaObstacleArea::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11)));
    this->print_shape_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_clearance_violation_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

java::Array<java::awt::Color> ViaObstacleArea::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    return p_graphics_context->get_via_obstacle_colors();
}

double ViaObstacleArea::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_via_obstacle_color_intensity());
}
}
