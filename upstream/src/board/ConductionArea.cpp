#include "board/ConductionArea.h"
#include "board/fr_package.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/TileShape.h"
#include "boardgraphics/GraphicsContext.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Area.h"
#include "geometry/planar/TileShape.h"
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
ConductionArea::ConductionArea(geometry::planar::Area* p_area, int32_t p_layer, geometry::planar::Vector* p_translation, double p_rotation_in_degree, bool p_side_changed, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_class, int32_t p_id_no, int32_t p_group_no, QString p_name, bool p_is_obstacle, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::ObstacleArea(p_area, p_layer, p_translation, p_rotation_in_degree, p_side_changed, p_net_no_arr, p_clearance_class, p_id_no, p_group_no, p_name, p_fixed_state, p_board) {
    (java::fr_assign(this->is_obstacle_, p_is_obstacle));
}

board::Item* ConductionArea::copy(int32_t p_id_no) {
    if ((!java::fr_eq(this->net_count(), 1))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x41\x72\x65\x61\x2e\x63\x6f\x70\x79\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x61\x72\x65\x61\x73\x20\x77\x69\x74\x68\x20\x6d\x6f\x72\x65\x20\x74\x68\x61\x6e\x20\x31\x20\x6e\x65\x74", 70));
        return nullptr;
    }
    return java::narrow<board::Item*>(new board::ConductionArea(this->get_relative_area(), this->get_layer(), this->get_translation(), this->get_rotation_in_degree(), this->get_side_changed(), net_no_arr, this->clearance_class_no(), p_id_no, this->get_component_no(), this->name, this->is_obstacle_, this->get_fixed_state(), board));
}

java::util::TreeSet<board::Item*>* ConductionArea::get_normal_contacts() {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        geometry::planar::TileShape* curr_shape = java::narrow<geometry::planar::TileShape*>(this->get_tile_shape(java::fr_num(i)));
        java::util::TreeSet<board::SearchTreeObject*>* overlaps = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(this->board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(curr_shape), java::fr_num(this->get_layer())));
        java::util::Iterator<board::SearchTreeObject*>* it = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(overlaps->iterator());
        while (it->hasNext()) {
                board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
                if (!(java::narrow<board::Item*>(curr_ob) != nullptr)) {
                    continue;
                }
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
                if ((((!java::fr_eq(curr_item, this)) && curr_item->shares_net(java::narrow<board::Item*>(this))) && curr_item->shares_layer(java::narrow<board::Item*>(this)))) {
                    if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
                        board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
                        if ((curr_shape->contains(curr_trace->first_corner()) || curr_shape->contains(curr_trace->last_corner()))) {
                            result->add(curr_item);
                        }
                    } else                     if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                        board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(curr_item));
                        if (curr_shape->contains(curr_drill_item->get_center())) {
                            result->add(curr_item);
                        }
                    }
                }
            }
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

geometry::planar::TileShape* ConductionArea::get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index) {
    if (((java::fr_cmp(p_index, 0) < 0) || (java::fr_cmp(p_index, this->tree_shape_count(java::narrow<datastructures::ShapeTree*>(p_search_tree))) >= 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x41\x72\x65\x61\x2e\x67\x65\x74\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x69\x6f\x6e\x5f\x73\x68\x61\x70\x65\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 62));
        return nullptr;
    }
    return java::narrow<geometry::planar::TileShape*>(this->get_tree_shape(java::narrow<datastructures::ShapeTree*>(p_search_tree), java::fr_num(p_index)));
}

java::Array<geometry::planar::Point*> ConductionArea::get_ratsnest_corners() {
    java::Array<geometry::planar::Point*> result;
    java::Array<geometry::planar::FloatPoint*> corners = this->get_area()->corner_approx_arr();
    (java::fr_assign(result, java::Array<geometry::planar::Point*>(corners.length)));
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        (java::fr_assign(result[i], corners[i]->round()));
    }
    return result;
}

bool ConductionArea::is_obstacle(board::Item* p_other) {
    if (this->is_obstacle_) {
        return java::fr_num(board::ObstacleArea::is_obstacle(p_other));
    }
    return java::fr_num(false);
}

bool ConductionArea::get_is_obstacle() {
    return java::fr_num(this->is_obstacle_);
}

void ConductionArea::set_is_obstacle(bool p_value) {
    (java::fr_assign(this->is_obstacle_, p_value));
}

bool ConductionArea::is_trace_obstacle(int32_t p_net_no) {
    return java::fr_num((this->is_obstacle_ && !this->contains_net(java::fr_num(p_net_no))));
}

bool ConductionArea::is_drillable(int32_t p_net_no) {
    return java::fr_num((!this->is_obstacle_ || this->contains_net(java::fr_num(p_net_no))));
}

bool ConductionArea::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::CONDUCTION)));
}

java::Array<java::awt::Color> ConductionArea::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    return p_graphics_context->get_conduction_colors();
}

double ConductionArea::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_conduction_color_intensity());
}

void ConductionArea::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61", 15)));
    this->print_shape_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    this->print_connectable_item_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}
}
