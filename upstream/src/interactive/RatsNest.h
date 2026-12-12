#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace interactive {
class RatsNest : public virtual java::lang::Object {
public:
    RatsNest(board::BasicBoard* p_board, java::util::Locale p_locale);
    virtual void recalculate(int32_t p_net_no, board::BasicBoard* p_board);
    virtual void recalculate(int32_t p_net_no, java::util::Collection<board::Item*>* p_item_list, board::BasicBoard* p_board);
    virtual int32_t incomplete_count();
    virtual int32_t incomplete_count(int32_t p_net_no);
    virtual int32_t length_violation_count();
    virtual double get_length_violation(int32_t p_net_no);
    virtual java::Array<interactive::RatsNest_AirLine*> get_airlines();
    virtual void hide();
    virtual void show();
    virtual bool recalculate_length_violations();
    virtual bool is_hidden();
    virtual void set_filter(int32_t p_net_no, bool p_value);
    virtual void draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context);
    java::Array<interactive::NetIncompletes*> net_incompletes{};
    java::Array<int8_t> is_filtered{};
    bool hidden = false;
    java::util::Locale locale{};
    RatsNest();
    virtual ~RatsNest();
};
class RatsNest_AirLine : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    RatsNest_AirLine(rules::Net* p_net, board::Item* p_from_item, geometry::planar::FloatPoint* p_from_corner, board::Item* p_to_item, geometry::planar::FloatPoint* p_to_corner, java::util::Locale p_locale);
    virtual int32_t compareTo(interactive::RatsNest_AirLine* p_other);
    QString toString() override;
    virtual QString item_info(board::Item* p_item);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    rules::Net* net = nullptr;
    board::Item* from_item = nullptr;
    geometry::planar::FloatPoint* from_corner = nullptr;
    board::Item* to_item = nullptr;
    geometry::planar::FloatPoint* to_corner = nullptr;
    java::util::Locale locale{};
    RatsNest_AirLine() = default;
    virtual ~RatsNest_AirLine();
};
}
