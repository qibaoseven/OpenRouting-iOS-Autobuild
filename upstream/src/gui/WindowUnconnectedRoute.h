#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
namespace gui {
class WindowUnconnectedRoute : public gui::WindowObjectListWithFilter {
public:
    WindowUnconnectedRoute(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    java::util::ResourceBundle resources{};
    int32_t max_unconnected_route_info_id_no = 0;
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowUnconnectedRoute();
    virtual ~WindowUnconnectedRoute() = default;
};
class WindowUnconnectedRoute_UnconnectedRouteInfo : public virtual java::lang::Object {
public:
    gui::WindowUnconnectedRoute* this$0 = nullptr;
    WindowUnconnectedRoute_UnconnectedRouteInfo(gui::WindowUnconnectedRoute* p_this$0, rules::Net* p_net, java::util::Collection<board::Item*>* p_item_list);
    QString toString() override;
    virtual int32_t compareTo(gui::WindowUnconnectedRoute_UnconnectedRouteInfo* p_other);
    rules::Net* net = nullptr;
    java::util::Collection<board::Item*>* item_list = nullptr;
    int32_t id_no = 0;
    java::lang::Integer* trace_count = nullptr;
    java::lang::Integer* via_count = nullptr;
    WindowUnconnectedRoute_UnconnectedRouteInfo() = default;
    virtual ~WindowUnconnectedRoute_UnconnectedRouteInfo() = default;
};
}
