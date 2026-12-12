#include "interactive/NetIncompletes.h"
#include "interactive/fr_package.h"
#include "datastructures/PlanarDelaunayTriangulation.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "rules/Net.h"
#include "board/Item.h"
#include "board/BasicBoard.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/BasicBoard.h"
#include "board/Pin.h"
#include "board/Item.h"
#include "rules/Net.h"
#include "datastructures/Signum.h"
#include "datastructures/PlanarDelaunayTriangulation.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
NetIncompletes::NetIncompletes(int32_t p_net_no, java::util::Collection<board::Item*>* p_net_items, board::BasicBoard* p_board, java::util::Locale p_locale) {
    this->length_violation = 0;
    (java::fr_assign(this->draw_marker_radius, (p_board->rules->get_min_trace_half_width() * 2)));
    (java::fr_assign(this->incompletes, new java::util::LinkedList<interactive::RatsNest_AirLine*>()));
    (java::fr_assign(this->net, p_board->rules->nets->get(p_net_no)));
    java::Array<interactive::NetIncompletes_NetItem*> net_items = this->calculate_net_items(p_net_items);
    if ((java::fr_cmp(net_items.length, 1) <= 0)) {
        return;
    }
    java::util::Collection<datastructures::PlanarDelaunayTriangulation_Storable*>* triangulation_objects = java::narrow<java::util::Collection<datastructures::PlanarDelaunayTriangulation_Storable*>*>(new java::util::LinkedList<datastructures::PlanarDelaunayTriangulation_Storable*>());
    for (auto* fr_fe_curr_object : java::iterate(net_items)) {
        datastructures::PlanarDelaunayTriangulation_Storable* curr_object = java::narrow<datastructures::PlanarDelaunayTriangulation_Storable*>(fr_fe_curr_object);
{
        triangulation_objects->add(curr_object);
    }
    }
    datastructures::PlanarDelaunayTriangulation* triangulation = java::narrow<datastructures::PlanarDelaunayTriangulation*>(new datastructures::PlanarDelaunayTriangulation(triangulation_objects));
    java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>* triangulation_lines = java::narrow<java::util::Collection<datastructures::PlanarDelaunayTriangulation_ResultEdge*>*>(triangulation->get_edge_lines());
    java::util::TreeSet<interactive::NetIncompletes_Edge*>* sorted_edges = java::narrow<java::util::TreeSet<interactive::NetIncompletes_Edge*>*>(new java::util::TreeSet<interactive::NetIncompletes_Edge*>());
    for (auto* fr_fe_curr_line : java::iterate(triangulation_lines)) {
        datastructures::PlanarDelaunayTriangulation_ResultEdge* curr_line = java::narrow<datastructures::PlanarDelaunayTriangulation_ResultEdge*>(fr_fe_curr_line);
{
        interactive::NetIncompletes_Edge* new_edge = java::narrow<interactive::NetIncompletes_Edge*>(new interactive::NetIncompletes_Edge(java::narrow<interactive::NetIncompletes_NetItem*>(curr_line->start_object), curr_line->start_point->to_float(), java::narrow<interactive::NetIncompletes_NetItem*>(curr_line->end_object), curr_line->end_point->to_float()));
        sorted_edges->add(new_edge);
    }
    }
    rules::Net* curr_net = java::narrow<rules::Net*>(p_board->rules->nets->get(p_net_no));
    java::util::Iterator<interactive::NetIncompletes_Edge*>* it = java::narrow<java::util::Iterator<interactive::NetIncompletes_Edge*>*>(sorted_edges->iterator());
    while (it->hasNext()) {
            interactive::NetIncompletes_Edge* curr_edge = java::narrow<interactive::NetIncompletes_Edge*>(java::narrow<interactive::NetIncompletes_Edge*>(it->next()));
            if (java::fr_eq(curr_edge->from_item->connected_set, curr_edge->to_item->connected_set)) {
                delete curr_edge->from_corner;
                delete curr_edge->to_corner;
                curr_edge->from_corner = nullptr;
                curr_edge->to_corner = nullptr;
                continue;
            }
            this->incompletes->add(new interactive::RatsNest_AirLine(curr_net, curr_edge->from_item->item, curr_edge->from_corner, curr_edge->to_item->item, curr_edge->to_corner, p_locale));
            curr_edge->from_corner = nullptr;
            curr_edge->to_corner = nullptr;
            this->join_connected_sets(net_items, curr_edge->from_item->connected_set, curr_edge->to_item->connected_set);
        }
    this->calc_length_violation();
}

NetIncompletes::~NetIncompletes()
{
    if (incompletes != nullptr) {
        for (auto* line : java::iterate(incompletes))
            delete line;
        delete incompletes;
    }
}

NetIncompletes::NetIncompletes() {
    this->length_violation = 0;
}

int32_t NetIncompletes::count() {
    return java::fr_num(incompletes->size());
}

bool NetIncompletes::calc_length_violation() {
    double old_violation = java::fr_num(this->length_violation);
    double max_length = java::fr_num(this->net->get_class()->get_maximum_trace_length());
    double min_length = java::fr_num(this->net->get_class()->get_minimum_trace_length());
    if (((java::fr_cmp(max_length, 0) <= 0) && (java::fr_cmp(min_length, 0) <= 0))) {
        (java::fr_assign(this->length_violation, 0));
        return java::fr_num(false);
    }
    double new_violation = java::fr_num(0);
    double trace_length = java::fr_num(this->net->get_trace_length());
    if (((java::fr_cmp(max_length, 0) > 0) && (java::fr_cmp(trace_length, max_length) > 0))) {
        (java::fr_assign(new_violation, (trace_length - max_length)));
    }
    if ((((java::fr_cmp(min_length, 0) > 0) && (java::fr_cmp(trace_length, min_length) < 0)) && java::fr_eq(this->incompletes->size(), 0))) {
        (java::fr_assign(new_violation, (trace_length - min_length)));
    }
    (java::fr_assign(this->length_violation, new_violation));
    bool result = java::fr_num((java::fr_cmp(java::lang::Math::abs((new_violation - old_violation)), 0.1) > 0));
    return java::fr_num(result);
}

double NetIncompletes::get_length_violation() {
    return java::fr_num(this->length_violation);
}

void NetIncompletes::draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context, bool p_length_violations_only) {
    if (!p_length_violations_only) {
        java::awt::Color draw_color = p_graphics_context->get_incomplete_color();
        double draw_intensity = java::fr_num(p_graphics_context->get_incomplete_color_intensity());
        if ((java::fr_cmp(draw_intensity, 0) <= 0)) {
            return;
        }
        java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
        int32_t draw_width = java::fr_num(1);
        java::util::Iterator<interactive::RatsNest_AirLine*>* it = java::narrow<java::util::Iterator<interactive::RatsNest_AirLine*>*>(incompletes->iterator());
        while (it->hasNext()) {
                interactive::RatsNest_AirLine* curr_incomplete = java::narrow<interactive::RatsNest_AirLine*>(java::narrow<interactive::RatsNest_AirLine*>(it->next()));
                (java::fr_assign(draw_points[0], curr_incomplete->from_corner));
                (java::fr_assign(draw_points[1], curr_incomplete->to_corner));
                p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
                if (!curr_incomplete->from_item->shares_layer(java::narrow<board::Item*>(curr_incomplete->to_item))) {
                    this->draw_layer_change_marker(java::narrow<geometry::planar::FloatPoint*>(curr_incomplete->from_corner), java::fr_num(this->draw_marker_radius), java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
                    this->draw_layer_change_marker(java::narrow<geometry::planar::FloatPoint*>(curr_incomplete->to_corner), java::fr_num(this->draw_marker_radius), java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
                }
            }
    }
    if (java::fr_eq(this->length_violation, 0)) {
        return;
    }
    java::util::Collection<board::Pin*>* net_pins = java::narrow<java::util::Collection<board::Pin*>*>(this->net->get_pins());
    for (auto* fr_fe_curr_pin : java::iterate(net_pins)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        this->draw_length_violation_marker(java::narrow<geometry::planar::FloatPoint*>(curr_pin->get_center()->to_float()), java::fr_num(this->length_violation), java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context));
    }
    }
}

void NetIncompletes::draw_layer_change_marker(geometry::planar::FloatPoint* p_location, double p_radius, java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    int32_t draw_width = java::fr_num(1);
    java::awt::Color draw_color = p_graphics_context->get_incomplete_color();
    double draw_intensity = java::fr_num(p_graphics_context->get_incomplete_color_intensity());
    java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
    (java::fr_assign(draw_points[0], new geometry::planar::FloatPoint((p_location->x - p_radius), (p_location->y - p_radius))));
    (java::fr_assign(draw_points[1], new geometry::planar::FloatPoint((p_location->x + p_radius), (p_location->y + p_radius))));
    p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
    (java::fr_assign(draw_points[0], new geometry::planar::FloatPoint((p_location->x + p_radius), (p_location->y - p_radius))));
    (java::fr_assign(draw_points[1], new geometry::planar::FloatPoint((p_location->x - p_radius), (p_location->y + p_radius))));
    p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
}

void NetIncompletes::draw_length_violation_marker(geometry::planar::FloatPoint* p_location, double p_diameter, java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    int32_t draw_width = java::fr_num(1);
    java::awt::Color draw_color = p_graphics_context->get_incomplete_color();
    double draw_intensity = java::fr_num(p_graphics_context->get_incomplete_color_intensity());
    double circle_radius = java::fr_num((0.5 * java::lang::Math::abs(p_diameter)));
    p_graphics_context->draw_circle(java::narrow<geometry::planar::FloatPoint*>(p_location), java::fr_num(circle_radius), java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
    java::Array<geometry::planar::FloatPoint*> draw_points = java::Array<geometry::planar::FloatPoint*>(2);
    (java::fr_assign(draw_points[0], new geometry::planar::FloatPoint((p_location->x - circle_radius), p_location->y)));
    (java::fr_assign(draw_points[1], new geometry::planar::FloatPoint((p_location->x + circle_radius), p_location->y)));
    p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
    if ((java::fr_cmp(p_diameter, 0) > 0)) {
        (java::fr_assign(draw_points[0], new geometry::planar::FloatPoint(p_location->x, (p_location->y - circle_radius))));
        (java::fr_assign(draw_points[1], new geometry::planar::FloatPoint(p_location->x, (p_location->y + circle_radius))));
        p_graphics_context->draw(draw_points, java::fr_num(draw_width), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(draw_intensity));
    }
}

java::Array<interactive::NetIncompletes_NetItem*> NetIncompletes::calculate_net_items(java::util::Collection<board::Item*>* p_item_list) {
    java::Array<interactive::NetIncompletes_NetItem*> result = java::Array<interactive::NetIncompletes_NetItem*>(p_item_list->size());
    java::util::Collection<board::Item*>* handeled_items = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    int32_t curr_index = java::fr_num(0);
    while (!p_item_list->isEmpty()) {
            board::Item* start_item = java::narrow<board::Item*>(java::narrow<board::Item*>(p_item_list->iterator()->next()));
            java::util::Collection<board::Item*>* curr_connected_set = java::narrow<java::util::Collection<board::Item*>*>(start_item->get_connected_set(java::fr_num(this->net->net_number)));
            handeled_items->addAll(curr_connected_set);
            p_item_list->removeAll(curr_connected_set);
            java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(curr_connected_set->iterator());
            while (it->hasNext()) {
                    board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                    if ((java::fr_cmp(curr_index, result.length) >= 0)) {
                        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x49\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73\x2e\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x5f\x6e\x65\x74\x5f\x69\x74\x65\x6d\x73\x3a\x20\x74\x6f\x20\x6d\x61\x6e\x79\x20\x69\x74\x65\x6d\x73", 49));
                        return result;
                    }
                    (java::fr_assign(result[curr_index], new interactive::NetIncompletes_NetItem(curr_item, curr_connected_set)));
                    ++curr_index;
                }
        }
    if ((java::fr_cmp(curr_index, result.length) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x49\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x73\x2e\x63\x61\x6c\x63\x75\x6c\x61\x74\x65\x5f\x6e\x65\x74\x5f\x69\x74\x65\x6d\x73\x3a\x20\x74\x6f\x20\x66\x65\x77\x20\x69\x74\x65\x6d\x73", 48));
    }
    return result;
}

void NetIncompletes::join_connected_sets(java::Array<interactive::NetIncompletes_NetItem*> p_net_items, java::util::Collection<board::Item*>* p_from_connected_set, java::util::Collection<board::Item*>* p_to_connected_set) {
    for (int32_t i = 0; (java::fr_cmp(i, p_net_items.length) < 0); ++i) {
        interactive::NetIncompletes_NetItem* curr_item = java::narrow<interactive::NetIncompletes_NetItem*>(p_net_items[i]);
        if (java::fr_eq(curr_item->connected_set, p_from_connected_set)) {
            p_to_connected_set->add(curr_item->item);
            (java::fr_assign(curr_item->connected_set, p_to_connected_set));
        }
    }
}

NetIncompletes_Edge::NetIncompletes_Edge(interactive::NetIncompletes_NetItem* p_from_item, geometry::planar::FloatPoint* p_from_corner, interactive::NetIncompletes_NetItem* p_to_item, geometry::planar::FloatPoint* p_to_corner) {
    (java::fr_assign(this->from_item, p_from_item));
    (java::fr_assign(this->from_corner, p_from_corner));
    (java::fr_assign(this->to_item, p_to_item));
    (java::fr_assign(this->to_corner, p_to_corner));
    (java::fr_assign(this->length_square, p_to_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_from_corner))));
}

int32_t NetIncompletes_Edge::compareTo(interactive::NetIncompletes_Edge* p_other) {
    double result = java::fr_num((this->length_square - p_other->length_square));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, (this->from_corner->x - p_other->from_corner->x)));
        if (java::fr_eq(result, 0)) {
            (java::fr_assign(result, (this->from_corner->y - p_other->from_corner->y)));
        }
        if (java::fr_eq(result, 0)) {
            (java::fr_assign(result, (this->to_corner->x - p_other->to_corner->x)));
        }
        if (java::fr_eq(result, 0)) {
            (java::fr_assign(result, (this->to_corner->y - p_other->to_corner->y)));
        }
    }
    return java::fr_num(datastructures::Signum::as_int(result));
}

NetIncompletes_NetItem::NetIncompletes_NetItem(board::Item* p_item, java::util::Collection<board::Item*>* p_connected_set) {
    (java::fr_assign(this->item, p_item));
    (java::fr_assign(this->connected_set, p_connected_set));
}

java::Array<geometry::planar::Point*> NetIncompletes_NetItem::get_triangulation_corners() {
    return this->item->get_ratsnest_corners();
}
}
