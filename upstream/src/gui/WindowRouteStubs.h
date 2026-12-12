#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/WindowObjectListWithFilter.h"
namespace gui {
class WindowRouteStubs : public gui::WindowObjectListWithFilter {
public:
    WindowRouteStubs(gui::BoardFrame* p_board_frame);
    virtual void fill_list();
    virtual void select_instances();
    java::util::ResourceBundle resources{};
    using gui::WindowObjectList::select_instances;
    using gui::WindowObjectList::fill_list;
    WindowRouteStubs() = default;
    virtual ~WindowRouteStubs() = default;
};
class WindowRouteStubs_RouteStubInfo : public virtual java::lang::Object {
public:
    gui::WindowRouteStubs* this$0 = nullptr;
    WindowRouteStubs_RouteStubInfo(gui::WindowRouteStubs* p_this$0, board::Item* p_stub, geometry::planar::FloatPoint* p_location, int32_t p_layer_no);
    QString toString() override;
    virtual int32_t compareTo(gui::WindowRouteStubs_RouteStubInfo* p_other);
    board::Item* stub_item = nullptr;
    rules::Net* net = nullptr;
    geometry::planar::FloatPoint* location = nullptr;
    int32_t layer_no = 0;
    WindowRouteStubs_RouteStubInfo() = default;
    virtual ~WindowRouteStubs_RouteStubInfo() = default;
};
}
