#include "board/Via.h"
#include "board/fr_package.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Vector.h"
#include "library/Padstack.h"
#include "boardgraphics/GraphicsContext.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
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
Via::Via(library::Padstack* p_padstack, geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, bool p_attach_allowed, board::BasicBoard* p_board) : board::DrillItem(p_center, p_net_no_arr, p_clearance_type, p_id_no, p_group_no, p_fixed_state, p_board) {
    this->precalculated_shapes = nullptr;
    (java::fr_assign(this->padstack, p_padstack));
    (java::fr_assign(this->attach_allowed, p_attach_allowed));
}

Via::Via() {
    this->precalculated_shapes = nullptr;
}

board::Item* Via::copy(int32_t p_id_no) {
    return java::narrow<board::Item*>(new board::Via(this->padstack, this->get_center(), net_no_arr, this->clearance_class_no(), p_id_no, this->get_component_no(), this->get_fixed_state(), this->attach_allowed, board));
}

geometry::planar::Shape* Via::get_shape(int32_t p_index) {
    if (java::fr_eq(this->padstack, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x69\x73\x20\x6e\x75\x6c\x6c", 31));
        return nullptr;
    }
    if (java::fr_eq(this->precalculated_shapes, nullptr)) {
        (java::fr_assign(this->precalculated_shapes, java::Array<geometry::planar::Shape*>(((padstack->to_layer() - padstack->from_layer()) + 1))));
        for (int32_t i = 0; (java::fr_cmp(i, this->precalculated_shapes.length) < 0); ++i) {
            int32_t padstack_layer = java::fr_num((i + this->first_layer()));
            geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(this->get_center()->difference_by(geometry::planar::Point::ZERO));
            geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(padstack->get_shape(java::fr_num(padstack_layer)));
            if (java::fr_eq(curr_shape, nullptr)) {
                (java::fr_assign(this->precalculated_shapes[i], nullptr));
            } else {
                (java::fr_assign(this->precalculated_shapes[i], java::narrow<geometry::planar::Shape*>(curr_shape->translate_by(translate_vector))));
            }
        }
    }
    return java::narrow<geometry::planar::Shape*>(this->precalculated_shapes[p_index]);
}

library::Padstack* Via::get_padstack() {
    return java::narrow<library::Padstack*>(this->padstack);
}

void Via::set_padstack(library::Padstack* p_padstack) {
    (java::fr_assign(this->padstack, p_padstack));
}

bool Via::is_route() {
    return java::fr_num((!this->is_user_fixed() && (java::fr_cmp(this->net_count(), 0) > 0)));
}

bool Via::is_obstacle(board::Item* p_other) {
    if ((java::fr_eq(p_other, this) || (java::narrow<board::ComponentObstacleArea*>(p_other) != nullptr))) {
        return java::fr_num(false);
    }
    if (((java::narrow<board::ConductionArea*>(p_other) != nullptr) && !java::narrow<board::ConductionArea*>(p_other)->get_is_obstacle())) {
        return java::fr_num(false);
    }
    if (!p_other->shares_net(java::narrow<board::Item*>(this))) {
        return java::fr_num(true);
    }
    if ((java::narrow<board::Trace*>(p_other) != nullptr)) {
        return java::fr_num(false);
    }
    if (((this->attach_allowed && (java::narrow<board::Pin*>(p_other) != nullptr)) && java::narrow<board::Pin*>(p_other)->drill_allowed())) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool Via::is_tail() {
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    if ((java::fr_cmp(contact_list->size(), 1) <= 0)) {
        return java::fr_num(true);
    }
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contact_list->iterator());
    board::Item* curr_contact_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
    int32_t first_contact_first_layer = java::fr_num(curr_contact_item->first_layer());
    int32_t first_contact_last_layer = java::fr_num(curr_contact_item->last_layer());
    while (it->hasNext()) {
            (java::fr_assign(curr_contact_item, java::narrow<board::Item*>(it->next())));
            if (((!java::fr_eq(curr_contact_item->first_layer(), first_contact_first_layer)) || (!java::fr_eq(curr_contact_item->last_layer(), first_contact_last_layer)))) {
                return java::fr_num(false);
            }
        }
    return java::fr_num(true);
}

void Via::change_placement_side(geometry::planar::IntPoint* p_pole) {
    if (java::fr_eq(this->board, nullptr)) {
        return;
    }
    library::Padstack* new_padstack = java::narrow<library::Padstack*>(this->board->library->get_mirrored_via_padstack(java::narrow<library::Padstack*>(this->padstack)));
    if (java::fr_eq(new_padstack, nullptr)) {
        return;
    }
    (java::fr_assign(this->padstack, new_padstack));
    board::DrillItem::change_placement_side(p_pole);
    this->clear_derived_data();
}

void Via::clear_derived_data() {
    board::DrillItem::clear_derived_data();
    (java::fr_assign(this->precalculated_shapes, nullptr));
}

bool Via::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::VIAS)));
}

java::Array<java::awt::Color> Via::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    java::Array<java::awt::Color> result;
    if (java::fr_eq(this->net_count(), 0)) {
        (java::fr_assign(result, p_graphics_context->get_obstacle_colors()));
    } else     if ((java::fr_cmp(this->first_layer(), this->last_layer()) >= 0)) {
        (java::fr_assign(result, p_graphics_context->get_pin_colors()));
    } else {
        (java::fr_assign(result, p_graphics_context->get_via_colors(java::fr_num(this->is_user_fixed()))));
    }
    return result;
}

double Via::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    double result;
    if (java::fr_eq(this->net_count(), 0)) {
        (java::fr_assign(result, p_graphics_context->get_obstacle_color_intensity()));
    } else     if ((java::fr_cmp(this->first_layer(), this->last_layer()) >= 0)) {
        (java::fr_assign(result, p_graphics_context->get_pin_color_intensity()));
    } else {
        (java::fr_assign(result, p_graphics_context->get_via_color_intensity()));
    }
    return java::fr_num(result);
}

void Via::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x76\x69\x61", 3)));
    p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))));
    p_window->append(this->get_center()->to_float());
    p_window->append((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8))));
    p_window->append(padstack->name, resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x69\x6e\x66\x6f", 13)), java::narrow<board::ObjectInfoPanel_Printable*>(this->padstack));
    this->print_connectable_item_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

bool Via::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}
}
