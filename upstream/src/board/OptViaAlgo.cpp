#include "board/OptViaAlgo.h"
#include "board/fr_package.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/FloatLine.h"
#include "geometry/planar/Side.h"
#include "autoroute/AutorouteControl.h"
#include "autoroute/AutorouteControl.h"
#include "autoroute/AutorouteControl.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/FloatLine.h"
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
bool OptViaAlgo::opt_via_location(board::RoutingBoard* p_board, board::Via* p_via, java::Array<autoroute::AutorouteControl_ExpansionCostFactor*> p_trace_cost_arr, int32_t p_trace_pull_tight_accuracy, int32_t p_max_recursion_depth) {
    if (p_via->is_shove_fixed()) {
        return java::fr_num(false);
    }
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        if ((java::fr_cmp(p_board->get_test_level()->ordinal(), board::TestLevel::CRITICAL_DEBUGGING_OUTPUT->ordinal()) >= 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x76\x69\x61\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e\x3a\x20\x70\x72\x6f\x62\x61\x62\x6c\x79\x20\x65\x6e\x64\x6c\x65\x73\x73\x20\x6c\x6f\x6f\x70", 50));
        }
        return java::fr_num(false);
    }
    java::util::Collection<board::Item*>* contacts = java::narrow<java::util::Collection<board::Item*>*>(p_via->get_normal_contacts());
    bool is_plane_or_fanout_via = java::fr_num(java::fr_eq(contacts->size(), 1));
    board::PolylineTrace* first_trace = nullptr;
    board::PolylineTrace* second_trace = nullptr;
    if (!is_plane_or_fanout_via) {
        if ((!java::fr_eq(contacts->size(), 2))) {
            return java::fr_num(false);
        }
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(contacts->iterator());
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
        if ((curr_item->is_shove_fixed() || !(java::narrow<board::PolylineTrace*>(curr_item) != nullptr))) {
            if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                (java::fr_assign(is_plane_or_fanout_via, true));
            } else {
                return java::fr_num(false);
            }
        } else {
            (java::fr_assign(first_trace, java::narrow<board::PolylineTrace*>(curr_item)));
        }
        (java::fr_assign(curr_item, java::narrow<board::Item*>(it->next())));
        if ((curr_item->is_shove_fixed() || !(java::narrow<board::PolylineTrace*>(curr_item) != nullptr))) {
            if ((java::narrow<board::ConductionArea*>(curr_item) != nullptr)) {
                (java::fr_assign(is_plane_or_fanout_via, true));
            } else {
                return java::fr_num(false);
            }
        } else {
            (java::fr_assign(second_trace, java::narrow<board::PolylineTrace*>(curr_item)));
        }
    }
    if (is_plane_or_fanout_via) {
        return java::fr_num(OptViaAlgo::opt_plane_or_fanout_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::fr_num(p_trace_pull_tight_accuracy), java::fr_num(p_max_recursion_depth)));
    }
    geometry::planar::Point* via_center = java::narrow<geometry::planar::Point*>(p_via->get_center());
    int32_t first_layer = java::fr_num(first_trace->get_layer());
    int32_t second_layer = java::fr_num(second_trace->get_layer());
    geometry::planar::Point* first_trace_from_corner = nullptr;
    geometry::planar::Point* second_trace_from_corner = nullptr;
    if (first_trace->first_corner()->equals(via_center)) {
        (java::fr_assign(first_trace_from_corner, first_trace->polyline()->corner(java::fr_num(1))));
    } else     if (first_trace->last_corner()->equals(via_center)) {
        (java::fr_assign(first_trace_from_corner, first_trace->polyline()->corner(java::fr_num((first_trace->polyline()->corner_count() - 2)))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x76\x69\x61\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e\x3a\x20\x69\x6e\x63\x6f\x72\x72\x65\x63\x74\x20\x66\x69\x72\x73\x74\x20\x63\x6f\x6e\x74\x61\x63\x74", 52));
        return java::fr_num(false);
    }
    if (second_trace->first_corner()->equals(via_center)) {
        (java::fr_assign(second_trace_from_corner, second_trace->polyline()->corner(java::fr_num(1))));
    } else     if (second_trace->last_corner()->equals(via_center)) {
        (java::fr_assign(second_trace_from_corner, second_trace->polyline()->corner(java::fr_num((second_trace->polyline()->corner_count() - 2)))));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x76\x69\x61\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e\x3a\x20\x69\x6e\x63\x6f\x72\x72\x65\x63\x74\x20\x73\x65\x63\x6f\x6e\x64\x20\x63\x6f\x6e\x74\x61\x63\x74", 53));
        return java::fr_num(false);
    }
    autoroute::AutorouteControl_ExpansionCostFactor* first_layer_trace_costs = nullptr;
    autoroute::AutorouteControl_ExpansionCostFactor* second_layer_trace_costs = nullptr;
    if ((!java::fr_eq(p_trace_cost_arr, nullptr))) {
        (java::fr_assign(first_layer_trace_costs, p_trace_cost_arr[first_layer]));
        (java::fr_assign(second_layer_trace_costs, p_trace_cost_arr[second_layer]));
    } else {
        (java::fr_assign(first_layer_trace_costs, new autoroute::AutorouteControl_ExpansionCostFactor(1, 1)));
        (java::fr_assign(second_layer_trace_costs, first_layer_trace_costs));
    }
    geometry::planar::Point* new_location = java::narrow<geometry::planar::Point*>(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::fr_num(first_trace->get_half_width()), java::fr_num(first_trace->clearance_class_no()), java::fr_num(first_trace->get_layer()), java::narrow<autoroute::AutorouteControl_ExpansionCostFactor*>(first_layer_trace_costs), java::narrow<geometry::planar::Point*>(first_trace_from_corner), java::fr_num(second_trace->get_half_width()), java::fr_num(second_trace->clearance_class_no()), java::fr_num(second_trace->get_layer()), java::narrow<autoroute::AutorouteControl_ExpansionCostFactor*>(second_layer_trace_costs), java::narrow<geometry::planar::Point*>(second_trace_from_corner)));
    if ((java::fr_eq(new_location, nullptr) || new_location->equals(via_center))) {
        return java::fr_num(false);
    }
    geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(new_location->difference_by(via_center));
    if (!board::MoveDrillItemAlgo::insert(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(9), java::fr_num(9), java::narrow<geometry::planar::IntOctagon*>(nullptr), java::narrow<board::RoutingBoard*>(p_board))) {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x76\x69\x61\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e\x3a\x20\x6d\x6f\x76\x65\x20\x76\x69\x61\x20\x66\x61\x69\x6c\x65\x64", 44));
        return java::fr_num(false);
    }
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->pick_items(java::narrow<geometry::planar::Point*>(new_location), java::fr_num(first_trace->get_layer()), java::narrow<board::ItemSelectionFilter*>(filter)));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        java::narrow<board::PolylineTrace*>(curr_item)->pull_tight(java::fr_num(true), java::fr_num(p_trace_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(nullptr));
    }
    }
    (java::fr_assign(picked_items, p_board->pick_items(java::narrow<geometry::planar::Point*>(new_location), java::fr_num(second_trace->get_layer()), java::narrow<board::ItemSelectionFilter*>(filter))));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        java::narrow<board::PolylineTrace*>(curr_item)->pull_tight(java::fr_num(true), java::fr_num(p_trace_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(nullptr));
    }
    }
    (java::fr_assign(filter, new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::VIAS)));
    (java::fr_assign(picked_items, p_board->pick_items(java::narrow<geometry::planar::Point*>(new_location), java::fr_num(first_trace->get_layer()), java::narrow<board::ItemSelectionFilter*>(filter))));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        OptViaAlgo::opt_via_location(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(java::narrow<board::Via*>(curr_item)), p_trace_cost_arr, java::fr_num(p_trace_pull_tight_accuracy), java::fr_num((p_max_recursion_depth - 1)));
        break;
    }
    }
    return java::fr_num(true);
}

bool OptViaAlgo::opt_plane_or_fanout_via(board::RoutingBoard* p_board, board::Via* p_via, int32_t p_trace_pull_tight_accuracy, int32_t p_max_recursion_depth) {
    if ((java::fr_cmp(p_max_recursion_depth, 0) <= 0)) {
        if ((java::fr_cmp(p_board->get_test_level()->ordinal(), board::TestLevel::CRITICAL_DEBUGGING_OUTPUT->ordinal()) >= 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x70\x6c\x61\x6e\x65\x5f\x6f\x72\x5f\x66\x61\x6e\x6f\x75\x74\x5f\x76\x69\x61\x3a\x20\x70\x72\x6f\x62\x61\x62\x6c\x79\x20\x65\x6e\x64\x6c\x65\x73\x73\x20\x6c\x6f\x6f\x70", 57));
        }
        return java::fr_num(false);
    }
    java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(p_via->get_normal_contacts());
    if (contact_list->isEmpty()) {
        return java::fr_num(false);
    }
    board::ConductionArea* contact_plane = nullptr;
    board::PolylineTrace* contact_trace = nullptr;
    for (auto* fr_fe_curr_contact : java::iterate(contact_list)) {
        board::Item* curr_contact = java::narrow<board::Item*>(fr_fe_curr_contact);
{
        if ((java::narrow<board::ConductionArea*>(curr_contact) != nullptr)) {
            if ((!java::fr_eq(contact_plane, nullptr))) {
                return java::fr_num(false);
            }
            (java::fr_assign(contact_plane, java::narrow<board::ConductionArea*>(curr_contact)));
        } else         if ((java::narrow<board::PolylineTrace*>(curr_contact) != nullptr)) {
            if ((curr_contact->is_shove_fixed() || (!java::fr_eq(contact_trace, nullptr)))) {
                return java::fr_num(false);
            }
            (java::fr_assign(contact_trace, java::narrow<board::PolylineTrace*>(curr_contact)));
        } else {
            return java::fr_num(false);
        }
    }
    }
    if (java::fr_eq(contact_trace, nullptr)) {
        return java::fr_num(false);
    }
    geometry::planar::Point* via_center = java::narrow<geometry::planar::Point*>(p_via->get_center());
    bool at_first_corner;
    if (contact_trace->first_corner()->equals(via_center)) {
        (java::fr_assign(at_first_corner, true));
    } else     if (contact_trace->last_corner()->equals(via_center)) {
        (java::fr_assign(at_first_corner, false));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x70\x6c\x61\x6e\x65\x5f\x6f\x72\x5f\x66\x61\x6e\x6f\x75\x74\x5f\x76\x69\x61\x3a\x20\x75\x6e\x63\x6f\x6e\x73\x69\x73\x74\x61\x6e\x74\x20\x63\x6f\x6e\x74\x61\x63\x74", 56));
        return java::fr_num(false);
    }
    geometry::planar::Polyline* trace_polyline = java::narrow<geometry::planar::Polyline*>(contact_trace->polyline());
    geometry::planar::Point* check_corner = nullptr;
    if (at_first_corner) {
        (java::fr_assign(check_corner, trace_polyline->corner(java::fr_num(1))));
    } else {
        (java::fr_assign(check_corner, trace_polyline->corner(java::fr_num((trace_polyline->corner_count() - 2)))));
    }
    geometry::planar::IntPoint* rounded_check_corner = java::narrow<geometry::planar::IntPoint*>(check_corner->to_float()->round());
    int32_t trace_half_width = java::fr_num(contact_trace->get_half_width());
    int32_t trace_layer = java::fr_num(contact_trace->get_layer());
    int32_t trace_cl_class_no = java::fr_num(contact_trace->clearance_class_no());
    geometry::planar::Point* new_via_location = java::narrow<geometry::planar::Point*>(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(rounded_check_corner), java::fr_num(trace_half_width), java::fr_num(trace_layer), java::fr_num(trace_cl_class_no)));
    if ((java::fr_eq(new_via_location, nullptr) && (java::fr_cmp(trace_polyline->corner_count(), 3) >= 0))) {
        geometry::planar::Point* prev_corner = nullptr;
        if (at_first_corner) {
            (java::fr_assign(prev_corner, trace_polyline->corner(java::fr_num(2))));
        } else {
            (java::fr_assign(prev_corner, trace_polyline->corner(java::fr_num((trace_polyline->corner_count() - 3)))));
        }
        geometry::planar::FloatPoint* float_check_corner = java::narrow<geometry::planar::FloatPoint*>(check_corner->to_float());
        geometry::planar::FloatPoint* float_via_center = java::narrow<geometry::planar::FloatPoint*>(via_center->to_float());
        geometry::planar::FloatPoint* float_prev_corner = java::narrow<geometry::planar::FloatPoint*>(prev_corner->to_float());
        if ((!java::fr_eq(float_check_corner->scalar_product(java::narrow<geometry::planar::FloatPoint*>(float_via_center), java::narrow<geometry::planar::FloatPoint*>(float_prev_corner)), 0))) {
            geometry::planar::FloatLine* curr_line = java::narrow<geometry::planar::FloatLine*>(new geometry::planar::FloatLine(float_check_corner, float_prev_corner));
            geometry::planar::Point* projection = java::narrow<geometry::planar::Point*>(curr_line->perpendicular_projection(java::narrow<geometry::planar::FloatPoint*>(float_via_center))->round());
            geometry::planar::Vector* diff_vector = java::narrow<geometry::planar::Vector*>(projection->difference_by(via_center));
            bool projection_ok = java::fr_num(true);
            board::AngleRestriction* angle_restriction = java::narrow<board::AngleRestriction*>(p_board->rules->get_trace_angle_restriction());
            if (((projection->equals(via_center) || (java::fr_eq(angle_restriction, board::AngleRestriction::NINETY_DEGREE) && !diff_vector->is_orthogonal())) || (java::fr_eq(angle_restriction, board::AngleRestriction::FORTYFIVE_DEGREE) && !diff_vector->is_multiple_of_45_degree()))) {
                (java::fr_assign(projection_ok, false));
            }
            if (projection_ok) {
                if (board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(diff_vector), java::fr_num(0), java::fr_num(0), nullptr, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr))) {
                    double ok_length = java::fr_num(p_board->check_trace_segment(java::narrow<geometry::planar::Point*>(via_center), java::narrow<geometry::planar::Point*>(projection), java::fr_num(trace_layer), p_via->net_no_arr, java::fr_num(trace_half_width), java::fr_num(trace_cl_class_no), java::fr_num(false)));
                    if ((java::fr_cmp(ok_length, java::lang::Integer::MAX_VALUE) >= 0)) {
                        (java::fr_assign(new_via_location, projection));
                    }
                }
            }
        }
    }
    if (java::fr_eq(new_via_location, nullptr)) {
        return java::fr_num(false);
    }
    if ((!java::fr_eq(contact_plane, nullptr))) {
        board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::CONDUCTION));
        java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->pick_items(java::narrow<geometry::planar::Point*>(new_via_location), java::fr_num(contact_plane->get_layer()), java::narrow<board::ItemSelectionFilter*>(filter)));
        bool contact_ok = java::fr_num(false);
        for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
            board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
            if (java::fr_eq(curr_item, contact_plane)) {
                (java::fr_assign(contact_ok, true));
                break;
            }
        }
        }
        if (!contact_ok) {
            return java::fr_num(false);
        }
    }
    geometry::planar::Vector* diff_vector = java::narrow<geometry::planar::Vector*>(new_via_location->difference_by(via_center));
    if (!board::MoveDrillItemAlgo::insert(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(diff_vector), java::fr_num(9), java::fr_num(9), java::narrow<geometry::planar::IntOctagon*>(nullptr), java::narrow<board::RoutingBoard*>(p_board))) {
        java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x6f\x70\x74\x5f\x70\x6c\x61\x6e\x65\x5f\x6f\x72\x5f\x66\x61\x6e\x6f\x75\x74\x5f\x76\x69\x61\x3a\x20\x6d\x6f\x76\x65\x20\x76\x69\x61\x20\x66\x61\x69\x6c\x65\x64", 51));
        return java::fr_num(false);
    }
    board::ItemSelectionFilter* filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::TRACES));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(p_board->pick_items(java::narrow<geometry::planar::Point*>(new_via_location), java::fr_num(contact_trace->get_layer()), java::narrow<board::ItemSelectionFilter*>(filter)));
    for (auto* fr_fe_curr_item : java::iterate(picked_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        java::narrow<board::PolylineTrace*>(curr_item)->pull_tight(java::fr_num(true), java::fr_num(p_trace_pull_tight_accuracy), java::narrow<datastructures::Stoppable*>(nullptr));
    }
    }
    if (new_via_location->equals(check_corner)) {
        OptViaAlgo::opt_plane_or_fanout_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::fr_num(p_trace_pull_tight_accuracy), java::fr_num((p_max_recursion_depth - 1)));
    }
    return java::fr_num(true);
}

geometry::planar::Point* OptViaAlgo::reposition_via(board::RoutingBoard* p_board, board::Via* p_via, geometry::planar::IntPoint* p_to_location, int32_t p_trace_half_width, int32_t p_trace_layer, int32_t p_trace_cl_class) {
    geometry::planar::Point* from_location = java::narrow<geometry::planar::Point*>(p_via->get_center());
    if (from_location->equals(p_to_location)) {
        return nullptr;
    }
    double ok_length = java::fr_num(p_board->check_trace_segment(java::narrow<geometry::planar::Point*>(from_location), java::narrow<geometry::planar::Point*>(p_to_location), java::fr_num(p_trace_layer), p_via->net_no_arr, java::fr_num(p_trace_half_width), java::fr_num(p_trace_cl_class), java::fr_num(false)));
    if ((java::fr_cmp(ok_length, 0) <= 0)) {
        return nullptr;
    }
    geometry::planar::FloatPoint* float_from_location = java::narrow<geometry::planar::FloatPoint*>(from_location->to_float());
    geometry::planar::FloatPoint* float_to_location = java::narrow<geometry::planar::FloatPoint*>(p_to_location->to_float());
    geometry::planar::FloatPoint* new_float_to_location = nullptr;
    if ((java::fr_cmp(ok_length, java::lang::Integer::MAX_VALUE) >= 0)) {
        (java::fr_assign(new_float_to_location, float_to_location));
    } else {
        (java::fr_assign(new_float_to_location, float_from_location->change_length(java::narrow<geometry::planar::FloatPoint*>(float_to_location), java::fr_num(ok_length))));
    }
    geometry::planar::Point* new_to_location = java::narrow<geometry::planar::Point*>(new_float_to_location->round());
    geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(new_to_location->difference_by(from_location));
    bool check_ok = java::fr_num(board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(0), java::fr_num(0), nullptr, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr)));
    if (check_ok) {
        return java::narrow<geometry::planar::Point*>(new_to_location);
    }
    double c_min_length = java::fr_num(((0.3 * p_trace_half_width) + 1));
    (java::fr_assign(ok_length, java::lang::Math::min(ok_length, float_from_location->distance(java::narrow<geometry::planar::FloatPoint*>(float_to_location)))));
    double curr_length = java::fr_num((ok_length / 2));
    (java::fr_assign(ok_length, 0));
    geometry::planar::Point* result = nullptr;
    while ((java::fr_cmp(curr_length, c_min_length) >= 0)) {
            geometry::planar::Point* check_point = java::narrow<geometry::planar::Point*>(float_from_location->change_length(java::narrow<geometry::planar::FloatPoint*>(float_to_location), java::fr_num((ok_length + curr_length)))->round());
            (java::fr_assign(delta, check_point->difference_by(from_location)));
            if (board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(0), java::fr_num(0), nullptr, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr))) {
                (ok_length += curr_length);
                (java::fr_assign(result, check_point));
            }
            (curr_length /= 2);
        }
    return java::narrow<geometry::planar::Point*>(result);
}

bool OptViaAlgo::reposition_via(board::RoutingBoard* p_board, board::Via* p_via, geometry::planar::IntPoint* p_to_location, int32_t p_trace_half_width_1, int32_t p_trace_layer_1, int32_t p_trace_cl_class_1, geometry::planar::IntPoint* p_connect_location, int32_t p_trace_half_width_2, int32_t p_trace_layer_2, int32_t p_trace_cl_class_2) {
    geometry::planar::Point* from_location = java::narrow<geometry::planar::Point*>(p_via->get_center());
    if (from_location->equals(p_to_location)) {
        if (java::fr_eq(p_board->get_test_level(), board::TestLevel::ALL_DEBUGGING_OUTPUT)) {
            java::lang::System::out.println(QString::fromUtf8("\x4f\x70\x74\x56\x69\x61\x41\x6c\x67\x6f\x2e\x72\x65\x70\x6f\x73\x69\x74\x69\x6f\x6e\x5f\x76\x69\x61\x3a\x20\x66\x72\x6f\x6d\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e\x20\x65\x71\x75\x61\x6c\x20\x70\x5f\x74\x6f\x5f\x6c\x6f\x63\x61\x74\x69\x6f\x6e", 60));
        }
        return java::fr_num(false);
    }
    geometry::planar::Vector* delta = java::narrow<geometry::planar::Vector*>(p_to_location->difference_by(from_location));
    if ((java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NONE) && (java::fr_cmp(delta->length_approx(), 1.5) <= 0))) {
        return java::fr_num(false);
    }
    java::Array<int32_t> net_no_arr = p_via->net_no_arr;
    double ok_length = java::fr_num(p_board->check_trace_segment(java::narrow<geometry::planar::Point*>(from_location), java::narrow<geometry::planar::Point*>(p_to_location), java::fr_num(p_trace_layer_1), net_no_arr, java::fr_num(p_trace_half_width_1), java::fr_num(p_trace_cl_class_1), java::fr_num(false)));
    if ((java::fr_cmp(ok_length, java::lang::Integer::MAX_VALUE) < 0)) {
        return java::fr_num(false);
    }
    (java::fr_assign(ok_length, p_board->check_trace_segment(java::narrow<geometry::planar::Point*>(p_to_location), java::narrow<geometry::planar::Point*>(p_connect_location), java::fr_num(p_trace_layer_2), net_no_arr, java::fr_num(p_trace_half_width_2), java::fr_num(p_trace_cl_class_2), java::fr_num(false))));
    if ((java::fr_cmp(ok_length, java::lang::Integer::MAX_VALUE) < 0)) {
        return java::fr_num(false);
    }
    if (!board::MoveDrillItemAlgo::check(java::narrow<board::DrillItem*>(p_via), java::narrow<geometry::planar::Vector*>(delta), java::fr_num(0), java::fr_num(0), nullptr, java::narrow<board::RoutingBoard*>(p_board), java::narrow<datastructures::TimeLimit*>(nullptr))) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::Point* OptViaAlgo::reposition_via(board::RoutingBoard* p_board, board::Via* p_via, int32_t p_first_trace_half_width, int32_t p_first_trace_cl_class, int32_t p_first_trace_layer, autoroute::AutorouteControl_ExpansionCostFactor* p_first_trace_costs, geometry::planar::Point* p_first_trace_from_corner, int32_t p_second_trace_half_width, int32_t p_second_trace_cl_class, int32_t p_second_trace_layer, autoroute::AutorouteControl_ExpansionCostFactor* p_second_trace_costs, geometry::planar::Point* p_second_trace_from_corner) {
    geometry::planar::Point* via_location = java::narrow<geometry::planar::Point*>(p_via->get_center());
    geometry::planar::Vector* first_delta = java::narrow<geometry::planar::Vector*>(p_first_trace_from_corner->difference_by(via_location));
    geometry::planar::Vector* second_delta = java::narrow<geometry::planar::Vector*>(p_second_trace_from_corner->difference_by(via_location));
    double scalar_product = java::fr_num(first_delta->scalar_product(second_delta));
    geometry::planar::FloatPoint* float_via_location = java::narrow<geometry::planar::FloatPoint*>(via_location->to_float());
    geometry::planar::FloatPoint* float_first_trace_from_corner = java::narrow<geometry::planar::FloatPoint*>(p_first_trace_from_corner->to_float());
    geometry::planar::FloatPoint* float_second_trace_from_corner = java::narrow<geometry::planar::FloatPoint*>(p_second_trace_from_corner->to_float());
    double first_trace_from_corner_distance = java::fr_num(float_via_location->distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner)));
    double second_trace_from_corner_distance = java::fr_num(float_via_location->distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner)));
    geometry::planar::IntPoint* rounded_first_trace_from_corner = java::narrow<geometry::planar::IntPoint*>(float_first_trace_from_corner->round());
    geometry::planar::IntPoint* rounded_second_trace_from_corner = java::narrow<geometry::planar::IntPoint*>(float_second_trace_from_corner->round());
    if ((java::fr_eq(via_location->side_of(java::narrow<geometry::planar::Point*>(p_first_trace_from_corner), java::narrow<geometry::planar::Point*>(p_second_trace_from_corner)), geometry::planar::Side::COLLINEAR) && (java::fr_cmp(scalar_product, 0) > 0))) {
        if ((java::fr_cmp(second_trace_from_corner_distance, first_trace_from_corner_distance) < 0)) {
            return java::narrow<geometry::planar::Point*>(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(rounded_second_trace_from_corner), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class)));
        }
        return java::narrow<geometry::planar::Point*>(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(rounded_first_trace_from_corner), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class)));
    }
    geometry::planar::Point* result = nullptr;
    double curr_weighted_distance_1 = java::fr_num(float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical)));
    double curr_weighted_distance_2 = java::fr_num(float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical)));
    if ((java::fr_cmp(curr_weighted_distance_1, curr_weighted_distance_2) > 0)) {
        (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(rounded_first_trace_from_corner), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class))));
        if ((!java::fr_eq(result, nullptr))) {
            return java::narrow<geometry::planar::Point*>(result);
        }
    }
    (java::fr_assign(curr_weighted_distance_1, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
    (java::fr_assign(curr_weighted_distance_2, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
    if ((java::fr_cmp(curr_weighted_distance_1, curr_weighted_distance_2) > 0)) {
        (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(rounded_second_trace_from_corner), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class))));
        if ((!java::fr_eq(result, nullptr))) {
            return java::narrow<geometry::planar::Point*>(result);
        }
    }
    if (((java::fr_cmp(scalar_product, 0) > 0) && (!java::fr_eq(p_board->rules->get_trace_angle_restriction(), board::AngleRestriction::NINETY_DEGREE)))) {
        geometry::planar::IntPoint* to_point_1 = nullptr;
        geometry::planar::IntPoint* to_point_2 = nullptr;
        geometry::planar::FloatPoint* float_to_point_1 = nullptr;
        geometry::planar::FloatPoint* float_to_point_2 = nullptr;
        if ((java::fr_cmp(first_trace_from_corner_distance, second_trace_from_corner_distance) < 0)) {
            (java::fr_assign(to_point_1, rounded_first_trace_from_corner));
            (java::fr_assign(float_to_point_1, float_first_trace_from_corner));
            (java::fr_assign(float_to_point_2, float_via_location->change_length(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(first_trace_from_corner_distance))));
            (java::fr_assign(to_point_2, float_to_point_2->round()));
        } else {
            (java::fr_assign(float_to_point_1, float_via_location->change_length(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(second_trace_from_corner_distance))));
            (java::fr_assign(to_point_1, float_to_point_1->round()));
            (java::fr_assign(to_point_2, rounded_second_trace_from_corner));
            (java::fr_assign(float_to_point_2, float_second_trace_from_corner));
        }
        (java::fr_assign(curr_weighted_distance_1, float_to_point_1->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_to_point_2), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
        (java::fr_assign(curr_weighted_distance_2, float_to_point_1->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_to_point_2), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
        if ((java::fr_cmp(curr_weighted_distance_1, curr_weighted_distance_2) > 0)) {
            (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(to_point_1), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class))));
            if (java::fr_eq(result, nullptr)) {
                (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(to_point_2), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class))));
            }
        } else {
            (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(to_point_2), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class))));
            if (java::fr_eq(result, nullptr)) {
                (java::fr_assign(result, OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(to_point_1), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class))));
            }
        }
        if ((!java::fr_eq(result, nullptr))) {
            return java::narrow<geometry::planar::Point*>(result);
        }
    }
    if (!first_delta->is_orthogonal()) {
        geometry::planar::FloatPoint* float_check_location = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(float_via_location->x, float_first_trace_from_corner->y));
        (java::fr_assign(curr_weighted_distance_1, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
        (java::fr_assign(curr_weighted_distance_2, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_check_location), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
        double curr_weighted_distance_3 = java::fr_num(float_check_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical)));
        if ((java::fr_cmp(curr_weighted_distance_1, (curr_weighted_distance_2 + curr_weighted_distance_3)) > 0)) {
            geometry::planar::IntPoint* check_location = java::narrow<geometry::planar::IntPoint*>(float_check_location->round());
            bool check_ok = java::fr_num(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(check_location), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class), java::narrow<geometry::planar::IntPoint*>(rounded_first_trace_from_corner), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class)));
            if (check_ok) {
                return java::narrow<geometry::planar::Point*>(check_location);
            }
        }
        (java::fr_assign(float_check_location, new geometry::planar::FloatPoint(float_first_trace_from_corner->x, float_via_location->y)));
        (java::fr_assign(curr_weighted_distance_2, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_check_location), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
        (java::fr_assign(curr_weighted_distance_3, float_check_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_first_trace_from_corner), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
        if ((java::fr_cmp(curr_weighted_distance_1, (curr_weighted_distance_2 + curr_weighted_distance_3)) > 0)) {
            geometry::planar::IntPoint* check_location = java::narrow<geometry::planar::IntPoint*>(float_check_location->round());
            bool check_ok = java::fr_num(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(check_location), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class), java::narrow<geometry::planar::IntPoint*>(rounded_first_trace_from_corner), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class)));
            if (check_ok) {
                return java::narrow<geometry::planar::Point*>(check_location);
            }
        }
    }
    if (!second_delta->is_orthogonal()) {
        geometry::planar::FloatPoint* float_check_location = java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(float_via_location->x, float_second_trace_from_corner->y));
        (java::fr_assign(curr_weighted_distance_1, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
        (java::fr_assign(curr_weighted_distance_2, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_check_location), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
        double curr_weighted_distance_3 = java::fr_num(float_check_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical)));
        if ((java::fr_cmp(curr_weighted_distance_1, (curr_weighted_distance_2 + curr_weighted_distance_3)) > 0)) {
            geometry::planar::IntPoint* check_location = java::narrow<geometry::planar::IntPoint*>(float_check_location->round());
            bool check_ok = java::fr_num(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(check_location), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class), java::narrow<geometry::planar::IntPoint*>(rounded_second_trace_from_corner), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class)));
            if (check_ok) {
                return java::narrow<geometry::planar::Point*>(check_location);
            }
        }
        (java::fr_assign(float_check_location, new geometry::planar::FloatPoint(float_second_trace_from_corner->x, float_via_location->y)));
        (java::fr_assign(curr_weighted_distance_2, float_via_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_check_location), java::fr_num(p_first_trace_costs->horizontal), java::fr_num(p_first_trace_costs->vertical))));
        (java::fr_assign(curr_weighted_distance_3, float_check_location->weighted_distance(java::narrow<geometry::planar::FloatPoint*>(float_second_trace_from_corner), java::fr_num(p_second_trace_costs->horizontal), java::fr_num(p_second_trace_costs->vertical))));
        if ((java::fr_cmp(curr_weighted_distance_1, (curr_weighted_distance_2 + curr_weighted_distance_3)) > 0)) {
            geometry::planar::IntPoint* check_location = java::narrow<geometry::planar::IntPoint*>(float_check_location->round());
            bool check_ok = java::fr_num(OptViaAlgo::reposition_via(java::narrow<board::RoutingBoard*>(p_board), java::narrow<board::Via*>(p_via), java::narrow<geometry::planar::IntPoint*>(check_location), java::fr_num(p_first_trace_half_width), java::fr_num(p_first_trace_layer), java::fr_num(p_first_trace_cl_class), java::narrow<geometry::planar::IntPoint*>(rounded_second_trace_from_corner), java::fr_num(p_second_trace_half_width), java::fr_num(p_second_trace_layer), java::fr_num(p_second_trace_cl_class)));
            if (check_ok) {
                return java::narrow<geometry::planar::Point*>(check_location);
            }
        }
    }
    return nullptr;
}
}
