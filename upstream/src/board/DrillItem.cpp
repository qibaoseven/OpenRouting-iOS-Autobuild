#include "board/DrillItem.h"
#include "board/fr_package.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/TmpObjects.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "library/Padstack.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/Drawable.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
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
DrillItem::DrillItem(geometry::planar::Point* p_center, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, int32_t p_group_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::Item(p_net_no_arr, p_clearance_type, p_id_no, p_group_no, p_fixed_state, p_board) {
    this->precalculated_min_width = -1;
    this->precalculated_first_layer = -1;
    this->precalculated_last_layer = -1;
    (java::fr_assign(this->center, p_center));
}

DrillItem::DrillItem() {
    this->precalculated_min_width = -1;
    this->precalculated_first_layer = -1;
    this->precalculated_last_layer = -1;
}

void DrillItem::translate_by(geometry::planar::Vector* p_vector) {
    if ((!java::fr_eq(this->center, nullptr))) {
        (java::fr_assign(this->center, center->translate_by(p_vector)));
    }
    this->clear_derived_data();
}

void DrillItem::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    if ((!java::fr_eq(this->center, nullptr))) {
        (java::fr_assign(this->center, center->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::Point*>(p_pole))));
    }
    this->clear_derived_data();
}

void DrillItem::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    if ((!java::fr_eq(this->center, nullptr))) {
        geometry::planar::FloatPoint* new_center = java::narrow<geometry::planar::FloatPoint*>(center->to_float()->rotate(java::fr_num(java::lang::Math::toRadians(p_angle_in_degree)), java::narrow<geometry::planar::FloatPoint*>(p_pole)));
        (java::fr_assign(this->center, new_center->round()));
    }
    this->clear_derived_data();
}

void DrillItem::change_placement_side(geometry::planar::IntPoint* p_pole) {
    if ((!java::fr_eq(this->center, nullptr))) {
        (java::fr_assign(this->center, center->mirror_vertical(java::narrow<geometry::planar::Point*>(p_pole))));
    }
    this->clear_derived_data();
}

void DrillItem::move_by(geometry::planar::Vector* p_vector) {
    geometry::planar::Point* old_center = java::narrow<geometry::planar::Point*>(this->get_center());
    java::util::TreeSet<board::DrillItem_TraceInfo*>* contact_trace_info = java::narrow<java::util::TreeSet<board::DrillItem_TraceInfo*>*>(new java::util::TreeSet<board::DrillItem_TraceInfo*>());
    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(this->get_normal_contacts());
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contacts->iterator());
    while (it->hasNext()) {
            board::Item* curr_contact = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Trace*>(curr_contact) != nullptr)) {
                board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_contact));
                board::DrillItem_TraceInfo* curr_trace_info = java::narrow<board::DrillItem_TraceInfo*>(new board::DrillItem_TraceInfo(curr_trace->get_layer(), curr_trace->get_half_width(), curr_trace->clearance_class_no()));
                contact_trace_info->add(curr_trace_info);
            }
        }
    board::Item::move_by(p_vector);
    java::util::Collection<geometry::planar::Point*>* connect_point_list = java::narrow<java::util::Collection<geometry::planar::Point*>*>(new java::util::LinkedList<geometry::planar::Point*>());
    connect_point_list->add(old_center);
    geometry::planar::Point* new_center = java::narrow<geometry::planar::Point*>(this->get_center());
    geometry::planar::IntPoint* add_corner = nullptr;
    if (((java::narrow<geometry::planar::IntPoint*>(old_center) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(new_center) != nullptr))) {
        if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)) {
            (java::fr_assign(add_corner, java::narrow<geometry::planar::IntPoint*>(old_center)->ninety_degree_corner(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(new_center)), java::fr_num(true))));
        } else         if (java::fr_eq(this->board->rules->get_trace_angle_restriction(), board::AngleRestriction::FORTYFIVE_DEGREE)) {
            (java::fr_assign(add_corner, java::narrow<geometry::planar::IntPoint*>(old_center)->fortyfive_degree_corner(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(new_center)), java::fr_num(true))));
        }
    }
    if ((!java::fr_eq(add_corner, nullptr))) {
        connect_point_list->add(add_corner);
    }
    connect_point_list->add(new_center);
    java::Array<geometry::planar::Point*> connect_points = java::Array<geometry::planar::Point*>(connect_point_list->size());
    java::util::Iterator<geometry::planar::Point*>* it3 = java::narrow<java::util::Iterator<geometry::planar::Point*>*>(connect_point_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, connect_points.length) < 0); ++i) {
        (java::fr_assign(connect_points[i], java::narrow<geometry::planar::Point*>(it3->next())));
    }
    java::util::Iterator<board::DrillItem_TraceInfo*>* it2 = java::narrow<java::util::Iterator<board::DrillItem_TraceInfo*>*>(contact_trace_info->iterator());
    while (it2->hasNext()) {
            board::DrillItem_TraceInfo* curr_trace_info = java::narrow<board::DrillItem_TraceInfo*>(java::narrow<board::DrillItem_TraceInfo*>(it2->next()));
            this->board->insert_trace(connect_points, java::fr_num(curr_trace_info->layer), java::fr_num(curr_trace_info->half_width), this->net_no_arr, java::fr_num(curr_trace_info->clearance_type), java::narrow<board::FixedState*>(board::FixedState::UNFIXED));
        }
}

int32_t DrillItem::shape_layer(int32_t p_index) {
    int32_t index = java::fr_num(java::lang::Math::max(p_index, 0));
    int32_t from_layer = java::fr_num(this->first_layer());
    int32_t to_layer = java::fr_num(this->last_layer());
    (java::fr_assign(index, java::lang::Math::min(index, (to_layer - from_layer))));
    return java::fr_num((from_layer + index));
}

bool DrillItem::is_on_layer(int32_t p_layer) {
    return java::fr_num(((java::fr_cmp(p_layer, this->first_layer()) >= 0) && (java::fr_cmp(p_layer, this->last_layer()) <= 0)));
}

int32_t DrillItem::first_layer() {
    if ((java::fr_cmp(this->precalculated_first_layer, 0) < 0)) {
        library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
        if ((this->is_placed_on_front() || padstack->placed_absolute)) {
            (java::fr_assign(this->precalculated_first_layer, padstack->from_layer()));
        } else {
            (java::fr_assign(this->precalculated_first_layer, ((padstack->board_layer_count() - padstack->to_layer()) - 1)));
        }
    }
    return java::fr_num(this->precalculated_first_layer);
}

int32_t DrillItem::last_layer() {
    if ((java::fr_cmp(this->precalculated_last_layer, 0) < 0)) {
        library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
        if ((this->is_placed_on_front() || padstack->placed_absolute)) {
            (java::fr_assign(this->precalculated_last_layer, padstack->to_layer()));
        } else {
            (java::fr_assign(this->precalculated_last_layer, ((padstack->board_layer_count() - padstack->from_layer()) - 1)));
        }
    }
    return java::fr_num(this->precalculated_last_layer);
}

geometry::planar::IntBox* DrillItem::bounding_box() {
    geometry::planar::IntBox* result = java::narrow<geometry::planar::IntBox*>(geometry::planar::IntBox::EMPTY);
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num(i)));
        if ((!java::fr_eq(curr_shape, nullptr))) {
            geometry::planar::IntBox* curr_box = java::narrow<geometry::planar::IntBox*>(curr_shape->bounding_box());
            geometry::planar::IntBox* next = java::narrow<geometry::planar::IntBox*>(result->union_(curr_box));
            if (result != geometry::planar::IntBox::EMPTY && result != curr_box && result != next) {
                delete result->ll;
                delete result->ur;
                delete result;
            }
            (java::fr_assign(result, next));
        }
    }
    return java::narrow<geometry::planar::IntBox*>(result);
}

int32_t DrillItem::tile_shape_count() {
    library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
    int32_t from_layer = java::fr_num(padstack->from_layer());
    int32_t to_layer = java::fr_num(padstack->to_layer());
    return java::fr_num(((to_layer - from_layer) + 1));
}

java::Array<geometry::planar::TileShape*> DrillItem::calculate_tree_shapes(board::ShapeSearchTree* p_search_tree) {
    return p_search_tree->calculate_tree_shapes(this);
}

double DrillItem::smallest_radius() {
    double result = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* c = java::narrow<geometry::planar::FloatPoint*>(this->get_center()->to_float());
    for (int32_t i = 0; (java::fr_cmp(i, this->tile_shape_count()) < 0); ++i) {
        geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num(i)));
        if ((!java::fr_eq(curr_shape, nullptr))) {
            (java::fr_assign(result, java::lang::Math::min(result, curr_shape->border_distance(java::narrow<geometry::planar::FloatPoint*>(c)))));
        }
    }
    return java::fr_num(result);
}

geometry::planar::Point* DrillItem::get_center() {
    return java::narrow<geometry::planar::Point*>(this->center);
}

void DrillItem::set_center(geometry::planar::Point* p_center) {
    (java::fr_assign(this->center, p_center));
}

geometry::planar::TileShape* DrillItem::get_tree_shape_on_layer(board::ShapeSearchTree* p_tree, int32_t p_layer) {
    int32_t from_layer = java::fr_num(this->first_layer());
    int32_t to_layer = java::fr_num(this->last_layer());
    if (((java::fr_cmp(p_layer, from_layer) < 0) || (java::fr_cmp(p_layer, to_layer) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x72\x69\x6c\x6c\x49\x74\x65\x6d\x2e\x67\x65\x74\x5f\x74\x72\x65\x65\x5f\x73\x68\x61\x70\x65\x5f\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x3a\x20\x70\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 55));
        return nullptr;
    }
    return java::narrow<geometry::planar::TileShape*>(this->get_tree_shape(java::narrow<datastructures::ShapeTree*>(p_tree), java::fr_num((p_layer - from_layer))));
}

geometry::planar::TileShape* DrillItem::get_tile_shape_on_layer(int32_t p_layer) {
    int32_t from_layer = java::fr_num(this->first_layer());
    int32_t to_layer = java::fr_num(this->last_layer());
    if (((java::fr_cmp(p_layer, from_layer) < 0) || (java::fr_cmp(p_layer, to_layer) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x72\x69\x6c\x6c\x49\x74\x65\x6d\x2e\x67\x65\x74\x5f\x74\x69\x6c\x65\x5f\x73\x68\x61\x70\x65\x5f\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x3a\x20\x70\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 55));
        return nullptr;
    }
    return java::narrow<geometry::planar::TileShape*>(this->get_tile_shape(java::fr_num((p_layer - from_layer))));
}

geometry::planar::Shape* DrillItem::get_shape_on_layer(int32_t p_layer) {
    int32_t from_layer = java::fr_num(this->first_layer());
    int32_t to_layer = java::fr_num(this->last_layer());
    if (((java::fr_cmp(p_layer, from_layer) < 0) || (java::fr_cmp(p_layer, to_layer) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x44\x72\x69\x6c\x6c\x49\x74\x65\x6d\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x5f\x6f\x6e\x5f\x6c\x61\x79\x65\x72\x3a\x20\x70\x5f\x6c\x61\x79\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 50));
        return nullptr;
    }
    return java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num((p_layer - from_layer))));
}

java::util::TreeSet<board::Item*>* DrillItem::get_normal_contacts() {
    geometry::planar::Point* drill_center = java::narrow<geometry::planar::Point*>(this->get_center());
    geometry::planar::TileShape* search_shape = java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(drill_center));
    java::util::TreeSet<board::SearchTreeObject*>* overlaps = java::narrow<java::util::TreeSet<board::SearchTreeObject*>*>(this->board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(search_shape), java::fr_num(-1)));
    java::util::Iterator<board::SearchTreeObject*>* it = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(overlaps->iterator());
    java::util::TreeSet<board::Item*>* result = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    while (it->hasNext()) {
            board::SearchTreeObject* curr_ob = java::narrow<board::SearchTreeObject*>(java::narrow<board::SearchTreeObject*>(it->next()));
            if (!(java::narrow<board::Item*>(curr_ob) != nullptr)) {
                continue;
            }
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(curr_ob));
            if ((((!java::fr_eq(curr_item, this)) && curr_item->shares_net(java::narrow<board::Item*>(this))) && curr_item->shares_layer(java::narrow<board::Item*>(this)))) {
                if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
                    board::Trace* curr_trace = java::narrow<board::Trace*>(java::narrow<board::Trace*>(curr_item));
                    if ((drill_center->equals(curr_trace->first_corner()) || drill_center->equals(curr_trace->last_corner()))) {
                        result->add(curr_item);
                    }
                } else                 if ((java::narrow<board::DrillItem*>(curr_item) != nullptr)) {
                    board::DrillItem* curr_drill_item = java::narrow<board::DrillItem*>(java::narrow<board::DrillItem*>(curr_item));
                    if (drill_center->equals(curr_drill_item->get_center())) {
                        result->add(curr_item);
                    }
                } else                 if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                    board::ConductionArea* curr_area = java::narrow<board::ConductionArea*>(java::narrow<board::ConductionArea*>(curr_item));
                    if (curr_area->get_area()->contains(drill_center)) {
                        result->add(curr_item);
                    }
                }
            }
        }
    delete it;
    delete overlaps;
    // an IntPoint's surrounding box uses the point itself as both corners
    if (java::narrow<geometry::planar::IntBox*>(search_shape)->ll == drill_center)
        delete search_shape;
    else
        geometry::planar::free_offset_shape(search_shape);
    return java::narrow<java::util::TreeSet<board::Item*>*>(result);
}

geometry::planar::Point* DrillItem::normal_contact_point(board::Item* p_other) {
    return java::narrow<geometry::planar::Point*>(p_other->normal_contact_point(this));
}

geometry::planar::Point* DrillItem::normal_contact_point(board::DrillItem* p_other) {
    if ((this->shares_layer(java::narrow<board::Item*>(p_other)) && this->get_center()->equals(p_other->get_center()))) {
        return java::narrow<geometry::planar::Point*>(this->get_center());
    }
    return nullptr;
}

geometry::planar::Point* DrillItem::normal_contact_point(board::Trace* p_trace) {
    if (!this->shares_layer(java::narrow<board::Item*>(p_trace))) {
        return nullptr;
    }
    geometry::planar::Point* drill_center = java::narrow<geometry::planar::Point*>(this->get_center());
    if ((drill_center->equals(p_trace->first_corner()) || drill_center->equals(p_trace->last_corner()))) {
        return java::narrow<geometry::planar::Point*>(drill_center);
    }
    return nullptr;
}

java::Array<geometry::planar::Point*> DrillItem::get_ratsnest_corners() {
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(1);
    (java::fr_assign(result[0], this->get_center()));
    return result;
}

geometry::planar::TileShape* DrillItem::get_trace_connection_shape(board::ShapeSearchTree* p_search_tree, int32_t p_index) {
    return java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(this->get_center()));
}

bool DrillItem::is_placed_on_front() {
    return java::fr_num(true);
}

double DrillItem::min_width() {
    if ((java::fr_cmp(this->precalculated_min_width, 0) < 0)) {
        double min_width = java::fr_num(java::lang::Integer::MAX_VALUE);
        int32_t begin_layer = java::fr_num(this->first_layer());
        int32_t end_layer = java::fr_num(this->last_layer());
        for (int32_t curr_layer = begin_layer; (java::fr_cmp(curr_layer, end_layer) <= 0); ++curr_layer) {
            if (((!java::fr_eq(this->board, nullptr)) && !this->board->layer_structure->arr[curr_layer]->is_signal)) {
                continue;
            }
            geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(this->get_shape_on_layer(java::fr_num(curr_layer)));
            if ((!java::fr_eq(curr_shape, nullptr))) {
                geometry::planar::IntBox* curr_bounding_box = java::narrow<geometry::planar::IntBox*>(curr_shape->bounding_box());
                (java::fr_assign(min_width, java::lang::Math::min(min_width, curr_bounding_box->width())));
                (java::fr_assign(min_width, java::lang::Math::min(min_width, curr_bounding_box->height())));
            }
        }
        (java::fr_assign(this->precalculated_min_width, min_width));
    }
    return java::fr_num(this->precalculated_min_width);
}

void DrillItem::clear_derived_data() {
    board::Item::clear_derived_data();
    (java::fr_assign(this->precalculated_first_layer, -1));
    (java::fr_assign(this->precalculated_last_layer, -1));
}

int32_t DrillItem::get_draw_priority() {
    return java::fr_num(boardgraphics::Drawable::MIDDLE_DRAW_PRIORITY);
}

void DrillItem::draw(java::awt::Graphics* p_g, boardgraphics::GraphicsContext* p_graphics_context, java::Array<java::awt::Color> p_color_arr, double p_intensity) {
    if ((java::fr_eq(p_graphics_context, nullptr) || (java::fr_cmp(p_intensity, 0) <= 0))) {
        return;
    }
    int32_t from_layer = java::fr_num(this->first_layer());
    int32_t to_layer = java::fr_num(this->last_layer());
    double visibility_factor = java::fr_num(0);
    for (int32_t i = from_layer; (java::fr_cmp(i, to_layer) <= 0); ++i) {
        (visibility_factor += p_graphics_context->get_layer_visibility(java::fr_num(i)));
    }
    if ((java::fr_cmp(visibility_factor, 0.001) < 0)) {
        return;
    }
    double intensity = java::fr_num((p_intensity / java::lang::Math::max(visibility_factor, 1)));
    for (int32_t i = 0; (java::fr_cmp(i, (to_layer - from_layer)) <= 0); ++i) {
        geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num(i)));
        if (java::fr_eq(curr_shape, nullptr)) {
            continue;
        }
        java::awt::Color color = p_color_arr[(from_layer + i)];
        double layer_intensity = java::fr_num((intensity * p_graphics_context->get_layer_visibility(java::fr_num((from_layer + i)))));
        p_graphics_context->fill_area(curr_shape, java::narrow<java::awt::Graphics*>(p_g), java::fr_deref(color), java::fr_num(layer_intensity));
    }
}

DrillItem_TraceInfo::DrillItem_TraceInfo(int32_t p_layer, int32_t p_half_width, int32_t p_clearance_type) {
    (java::fr_assign(this->layer, p_layer));
    (java::fr_assign(this->half_width, p_half_width));
    (java::fr_assign(this->clearance_type, p_clearance_type));
}

int32_t DrillItem_TraceInfo::compareTo(board::DrillItem_TraceInfo* p_other) {
    return java::fr_num((p_other->layer - this->layer));
}
}
