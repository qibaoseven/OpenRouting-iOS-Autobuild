#include <memory>
#include "geometry/planar/TmpObjects.h"
#include "board/Trace.h"
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/TileShape.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntOctagon.h"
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
Trace::Trace(int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::Item(p_net_no_arr, p_clearance_type, p_id_no, p_group_no, p_fixed_state, p_board) {
    (java::fr_assign(this->half_width, p_half_width));
    (java::fr_assign(p_layer, java::lang::Math::max(p_layer, 0)));
    if ((!java::fr_eq(p_board, nullptr))) {
        (java::fr_assign(p_layer, java::lang::Math::min(p_layer, (p_board->get_layer_count() - 1))));
    }
    (java::fr_assign(this->layer, p_layer));
}

int32_t Trace::first_layer() {
    return java::fr_num(this->layer);
}

int32_t Trace::last_layer() {
    return java::fr_num(this->layer);
}

int32_t Trace::get_layer() {
    return java::fr_num(this->layer);
}

void Trace::set_layer(int32_t p_layer) {
    (java::fr_assign(this->layer, p_layer));
}

int32_t Trace::get_half_width() {
    return java::fr_num(this->half_width);
}

int32_t Trace::get_compensated_half_width(board::ShapeSearchTree* p_search_tree) {
    int32_t result = java::fr_num((this->half_width + p_search_tree->clearance_compensation_value(java::fr_num(this->clearance_class_no()), java::fr_num(this->layer))));
    return java::fr_num(result);
}

bool Trace::is_obstacle(board::Item* p_other) {
    if (((java::fr_eq(p_other, this) || (java::narrow<board::ViaObstacleArea*>(p_other) != nullptr)) || (java::narrow<board::ComponentObstacleArea*>(p_other) != nullptr))) {
        return java::fr_num(false);
    }
    if (((java::narrow<board::ConductionArea*>(p_other) != nullptr) && !java::narrow<board::ConductionArea*>(p_other)->get_is_obstacle())) {
        return java::fr_num(false);
    }
    if (!p_other->shares_net(java::narrow<board::Item*>(this))) {
        return java::fr_num(true);
    }
    return java::fr_num(false);
}

java::util::TreeSet<board::Item*>* Trace::get_start_contacts() {
    return java::narrow<java::util::TreeSet<board::Item*>*>(this->get_normal_contacts(java::narrow<geometry::planar::Point*>(this->first_corner()), java::fr_num(false)));
}

java::util::TreeSet<board::Item*>* Trace::get_end_contacts() {
    return java::narrow<java::util::TreeSet<board::Item*>*>(this->get_normal_contacts(java::narrow<geometry::planar::Point*>(this->last_corner()), java::fr_num(false)));
}

geometry::planar::Point* Trace::normal_contact_point(board::Item* p_other) {
    return java::narrow<geometry::planar::Point*>(p_other->normal_contact_point(this));
}

java::util::TreeSet<board::Item*>* Trace::get_normal_contacts() {
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    geometry::planar::Point* start_corner = java::narrow<geometry::planar::Point*>(this->first_corner());
    if ((!java::fr_eq(start_corner, nullptr))) {
        java::util::TreeSet<board::Item*>* start_contacts = this->get_normal_contacts(java::narrow<geometry::planar::Point*>(start_corner), java::fr_num(false));
        result->addAll(start_contacts);
        delete start_contacts;
    }
    geometry::planar::Point* end_corner = java::narrow<geometry::planar::Point*>(this->last_corner());
    if ((!java::fr_eq(end_corner, nullptr))) {
        java::util::TreeSet<board::Item*>* end_contacts = this->get_normal_contacts(java::narrow<geometry::planar::Point*>(end_corner), java::fr_num(false));
        result->addAll(end_contacts);
        delete end_contacts;
    }
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

bool Trace::is_route() {
    return java::fr_num((!this->is_user_fixed() && (java::fr_cmp(this->net_count(), 0) > 0)));
}

bool Trace::is_tail() {
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_start_contacts());
    if (java::fr_eq(contact_list->size(), 0)) {
        delete contact_list;
        return java::fr_num(true);
    }
    delete contact_list;
    contact_list = java::narrow<java::util::Collection<board::Item*>*>(this->get_end_contacts());
    bool tail = java::fr_num(java::fr_eq(contact_list->size(), 0));
    delete contact_list;
    return tail;
}

java::Array<java::awt::Color> Trace::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    return p_graphics_context->get_trace_colors(java::fr_num(this->is_user_fixed()));
}

int32_t Trace::get_draw_priority() {
    return java::fr_num(boardgraphics::Drawable::MAX_DRAW_PRIORITY);
}

double Trace::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_trace_color_intensity());
}

java::util::TreeSet<board::Item*>* Trace::get_normal_contacts(geometry::planar::Point* p_point, bool p_ignore_net) {
    if ((java::fr_eq(p_point, nullptr) || !(p_point->equals(this->first_corner()) || p_point->equals(this->last_corner())))) {
        return java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    }
    geometry::planar::TileShape* search_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(p_point));
    java::util::TreeSet<board::SearchTreeObject*>* overlaps = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(this->board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(search_shape), java::fr_num(this->layer)));
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    for (auto* fr_fe_curr_ob : java::iterate(overlaps)) {
        board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(fr_fe_curr_ob);
{
        if (!(java::narrow<board::Item*>(curr_ob) != nullptr)) {
            continue;
        }
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
        if ((((!java::fr_eq(curr_item, this)) && curr_item->shares_layer(java::narrow<board::Item*>(this))) && (p_ignore_net || curr_item->shares_net(java::narrow<board::Item*>(this))))) {
            if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
                board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
                if ((p_point->equals(curr_trace->first_corner()) || p_point->equals(curr_trace->last_corner()))) {
                    result->add(curr_item);
                }
            } else             if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(curr_item));
                if (p_point->equals(curr_drill_item->get_center())) {
                    result->add(curr_item);
                }
            } else             if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
                if (curr_area->get_area()->contains(p_point)) {
                    result->add(curr_item);
                }
            }
        }
    }
    }
    delete overlaps;
    delete search_shape;
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

geometry::planar::Point* Trace::normal_contact_point(board::DrillItem* p_drill_item) {
    return java::narrow<geometry::planar::Point*>(p_drill_item->normal_contact_point(this));
}

geometry::planar::Point* Trace::normal_contact_point(board::Trace* p_other) {
    if ((!java::fr_eq(this->layer, p_other->layer))) {
        return nullptr;
    }
    bool contact_at_first_corner = java::fr_num((this->first_corner()->equals(p_other->first_corner()) || this->first_corner()->equals(p_other->last_corner())));
    bool contact_at_last_corner = java::fr_num((this->last_corner()->equals(p_other->first_corner()) || this->last_corner()->equals(p_other->last_corner())));
    geometry::planar::Point* result = nullptr;
    if ((!(contact_at_first_corner || contact_at_last_corner) || (contact_at_first_corner && contact_at_last_corner))) {
        (java::fr_assign(result, nullptr));
    } else     if (contact_at_first_corner) {
        (java::fr_assign(result, this->first_corner()));
    } else {
        (java::fr_assign(result, this->last_corner()));
    }
    return java::narrow<geometry::planar::Point*>(result);
}

bool Trace::is_drillable(int32_t p_net_no) {
    return java::fr_num(this->contains_net(java::fr_num(p_net_no)));
}

bool Trace::is_overlap() {
    java::util::TreeSet<board::Item*>* start_contacts = java::narrow<java::util::TreeSet<board::Item*>*>(this->get_start_contacts());
    java::util::TreeSet<board::Item*>* end_contacts = java::narrow<java::util::TreeSet<board::Item*>*>(this->get_end_contacts());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(end_contacts->iterator());
    while (it->hasNext()) {
            if (start_contacts->contains(java::narrow<board::Item*>(it->next()))) {
                return java::fr_num(true);
            }
        }
    return java::fr_num(false);
}

bool Trace::is_shove_fixed() {
    if (board::Item::is_shove_fixed()) {
        return java::fr_num(true);
    }
    rules::Nets* nets = java::narrow<rules::Nets*>(this->board->rules->nets);
    for (auto fr_fe_curr_net_no : java::iterate(this->net_no_arr)) {
        int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
        if (rules::Nets::is_normal_net_no(curr_net_no)) {
            if (nets->get(curr_net_no)->get_class()->is_shove_fixed()) {
                return java::fr_num(true);
            }
        }
    }
    }
    return java::fr_num(false);
}

geometry::planar::Point* Trace::nearest_end_point(geometry::planar::Point* p_from_point) {
    geometry::planar::Point* p1 = java::narrow<geometry::planar::Point*>(this->first_corner());
    geometry::planar::Point* p2 = java::narrow<geometry::planar::Point*>(this->last_corner());
    geometry::planar::FloatPoint* from_point = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float());
    double d1 = java::fr_num(from_point->distance(java::narrow<geometry::planar::FloatPoint*>(p1->to_float())));
    double d2 = java::fr_num(from_point->distance(java::narrow<geometry::planar::FloatPoint*>(p2->to_float())));
    geometry::planar::Point* result = nullptr;
    if ((java::fr_cmp(d1, d2) < 0)) {
        (java::fr_assign(result, p1));
    } else {
        (java::fr_assign(result, p2));
    }
    return java::narrow<geometry::planar::Point*>(result);
}

bool Trace::is_cycle() {
    if (this->is_overlap()) {
        return java::fr_num(true);
    }
    java::util::TreeSet<board::Item*>* visited_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* start_contacts = java::narrow<java::util::Collection<board::Item*>*>(this->get_start_contacts());
    for (auto* fr_fe_curr_contact : java::iterate(start_contacts)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        visited_items->add(curr_contact);
    }
    }
    bool ignore_areas = java::fr_num(false);
    if ((java::fr_cmp(this->net_no_arr.length, 0) > 0)) {
        rules::Net* curr_net = java::narrow<rules::Net*>(this->board->rules->nets->get(this->net_no_arr[0]));
        if (((!java::fr_eq(curr_net, nullptr)) && (!java::fr_eq(curr_net->get_class(), nullptr)))) {
            (java::fr_assign(ignore_areas, curr_net->get_class()->get_ignore_cycles_with_areas()));
        }
    }
    for (auto* fr_fe_curr_contact : java::iterate(start_contacts)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if (curr_contact->is_cycle_recu(visited_items, java::narrow<board::Item*>(this), java::narrow<board::Item*>(this), java::fr_num(ignore_areas))) {
            return java::fr_num(true);
        }
    }
    }
    return java::fr_num(false);
}

int32_t Trace::shape_layer(int32_t p_index) {
    return java::fr_num(this->layer);
}

java::Array<geometry::planar::Point*> Trace::get_ratsnest_corners() {
    int32_t stub_count = java::fr_num(0);
    bool stub_at_start = java::fr_num(false);
    bool stub_at_end = java::fr_num(false);
    if (this->get_start_contacts()->isEmpty()) {
        ++stub_count;
        (java::fr_assign(stub_at_start, true));
    }
    if (this->get_end_contacts()->isEmpty()) {
        ++stub_count;
        (java::fr_assign(stub_at_end, true));
    }
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(stub_count);
    int32_t stub_no = java::fr_num(0);
    if (stub_at_start) {
        (java::fr_assign(result[stub_no], this->first_corner()));
        ++stub_no;
    }
    if (stub_at_end) {
        (java::fr_assign(result[stub_no], this->last_corner()));
    }
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        if (java::fr_eq(result[i], nullptr)) {
            return java::Array<geometry::planar::Point*>(0);
        }
    }
    return result;
}

bool Trace::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::TRACES)));
}

java::util::TreeSet<board::Pin*>* Trace::touching_pins_at_end_corners() {
    java::util::TreeSet<board::Pin*>* result = java::narrow<java::util::TreeSet<board::Pin*>*>(new java::util::TreeSet<board::Pin*>());
    if (java::fr_eq(this->board, nullptr)) {
        return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
    }
    geometry::planar::Point* curr_end_point = java::narrow<geometry::planar::Point*>(this->first_corner());
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        geometry::planar::IntOctagon* point_oct = java::narrow<geometry::planar::IntOctagon*>(curr_end_point->surrounding_octagon());
        geometry::planar::IntOctagon* curr_oct = java::narrow<geometry::planar::IntOctagon*>(point_oct->enlarge(java::fr_num(this->half_width)));
        std::unique_ptr<java::util::TreeSet<board::Item*>> curr_overlaps(this->board->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(curr_oct), java::fr_num(this->layer), java::Array<int32_t>(0), java::fr_num(this->clearance_class_no())));
        if (curr_oct != point_oct)
            geometry::planar::free_offset_shape(curr_oct);
        geometry::planar::free_offset_shape(point_oct);
        for (auto* fr_fe_curr_item : java::iterate(curr_overlaps.get())) {
            board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
            if (((java::narrow<board::Pin*>(curr_item) != nullptr) && curr_item->shares_net(java::narrow<board::Item*>(this)))) {
                result->add(java::narrow<board::Pin*>(curr_item));
            }
        }
        }
        (java::fr_assign(curr_end_point, this->last_corner()));
    }
    return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
}

void Trace::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65", 5)));
    p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x66\x72\x6f\x6d", 4))));
    p_window->append(this->first_corner()->to_float());
    p_window->append(resources.getString(QString::fromUtf8("\x74\x6f", 2)));
    p_window->append(this->last_corner()->to_float());
    p_window->append((resources.getString(QString::fromUtf8("\x6f\x6e\x5f\x6c\x61\x79\x65\x72", 8)) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->board->layer_structure->arr[this->layer]->name);
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x77\x69\x64\x74\x68", 5))) + QString::fromUtf8("\x20", 1)));
    p_window->append((2 * this->half_width));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x6c\x65\x6e\x67\x74\x68", 6))) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->get_length());
    this->print_connectable_item_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

bool Trace::validate() {
    bool result = java::fr_num(board::Item::validate());
    if (this->first_corner()->equals(this->last_corner())) {
        java::lang::System::out.println(QString::fromUtf8("\x54\x72\x61\x63\x65\x2e\x76\x61\x6c\x69\x64\x61\x74\x65\x3a\x20\x66\x69\x72\x73\x74\x20\x61\x6e\x64\x20\x6c\x61\x73\x74\x20\x63\x6f\x72\x6e\x65\x72\x20\x61\x72\x65\x20\x65\x71\x75\x61\x6c", 47));
        (java::fr_assign(result, false));
    }
    return java::fr_num(result);
}
}
