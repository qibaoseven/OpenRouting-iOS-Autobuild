#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/PlanarDelaunayTriangulation.h"
namespace interactive {
class NetIncompletes : public virtual java::lang::Object {
public:
    NetIncompletes(int32_t p_net_no, java::util::Collection<board::Item*>* p_net_items, board::BasicBoard* p_board, java::util::Locale p_locale);
    virtual int32_t count();
    virtual bool calc_length_violation();
    virtual double get_length_violation();
    virtual void draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context, bool p_length_violations_only);
    static void draw_layer_change_marker(geometry::planar::FloatPoint* p_location, double p_radius, java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    static void draw_length_violation_marker(geometry::planar::FloatPoint* p_location, double p_diameter, java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    virtual java::Array<interactive::NetIncompletes_NetItem*> calculate_net_items(java::util::Collection<board::Item*>* p_item_list);
    virtual void join_connected_sets(java::Array<interactive::NetIncompletes_NetItem*> p_net_items, java::util::Collection<board::Item*>* p_from_connected_set, java::util::Collection<board::Item*>* p_to_connected_set);
    java::util::Collection<interactive::RatsNest_AirLine*>* incompletes = nullptr;
    double length_violation = 0;
    rules::Net* net = nullptr;
    double draw_marker_radius = 0;
    NetIncompletes();
    virtual ~NetIncompletes();
};
class NetIncompletes_Edge : public virtual java::lang::Object {
public:
    NetIncompletes_Edge(interactive::NetIncompletes_NetItem* p_from_item, geometry::planar::FloatPoint* p_from_corner, interactive::NetIncompletes_NetItem* p_to_item, geometry::planar::FloatPoint* p_to_corner);
    interactive::NetIncompletes_NetItem* from_item = nullptr;
    geometry::planar::FloatPoint* from_corner = nullptr;
    interactive::NetIncompletes_NetItem* to_item = nullptr;
    geometry::planar::FloatPoint* to_corner = nullptr;
    double length_square = 0;
    virtual int32_t compareTo(interactive::NetIncompletes_Edge* p_other);
    NetIncompletes_Edge() = default;
    virtual ~NetIncompletes_Edge() = default;
};
class NetIncompletes_NetItem : public virtual java::lang::Object, public virtual datastructures::PlanarDelaunayTriangulation_Storable {
public:
    NetIncompletes_NetItem(board::Item* p_item, java::util::Collection<board::Item*>* p_connected_set);
    virtual java::Array<geometry::planar::Point*> get_triangulation_corners();
    board::Item* item = nullptr;
    java::util::Collection<board::Item*>* connected_set = nullptr;
    NetIncompletes_NetItem() = default;
    virtual ~NetIncompletes_NetItem() = default;
};
}
