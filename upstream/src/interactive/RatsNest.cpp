#include "interactive/RatsNest.h"
#include "interactive/fr_package.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/FloatPoint.h"
#include "rules/Net.h"
#include "board/BasicBoard.h"
#include "board/Item.h"
#include "board/Connectable.h"
#include "boardgraphics/GraphicsContext.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/BasicBoard.h"
#include "board/Connectable.h"
#include "board/ConductionArea.h"
#include "board/Pin.h"
#include "board/Trace.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "rules/Net.h"
#include "datastructures/UndoableObjects.h"
#include "geometry/planar/FloatPoint.h"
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

#include <memory>

namespace interactive {
RatsNest::RatsNest(board::BasicBoard* p_board, java::util::Locale p_locale) {
    this->hidden = false;
    (java::fr_assign(this->locale, p_locale));
    int32_t max_net_no = java::fr_num(p_board->rules->nets->max_net_no());
    java::util::Vector<java::util::Collection<board::Item*>*>* net_item_lists = java::narrow<java::util::Vector<java::util::Collection<board::Item*>*>*>(new java::util::Vector<java::util::Collection<board::Item*>*>(max_net_no));
    for (int32_t i = 0; (java::fr_cmp(i, max_net_no) < 0); ++i) {
        net_item_lists->add(new java::util::LinkedList<board::Item*>());
    }
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(p_board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(p_board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
            for (int32_t i = 0; (java::fr_cmp(i, curr_item->net_count()) < 0); ++i) {
                net_item_lists->get((curr_item->get_net_no(java::fr_num(i)) - 1))->add(curr_item);
            }
        }
    }
    (java::fr_assign(this->net_incompletes, java::Array<interactive::NetIncompletes*>(max_net_no)));
    (java::fr_assign(this->is_filtered, java::Array<bool>(max_net_no)));
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        (java::fr_assign(this->net_incompletes[i], new interactive::NetIncompletes((i + 1), net_item_lists->get(i), p_board, p_locale)));
        (java::fr_assign(this->is_filtered[i], false));
    }
}

RatsNest::RatsNest() {
    this->hidden = false;
}

RatsNest::~RatsNest()
{
    for (int32_t i = 0; i < net_incompletes.length; ++i)
        delete net_incompletes[i];
}

RatsNest_AirLine::~RatsNest_AirLine()
{
    delete from_corner;
    delete to_corner;
}

void RatsNest::recalculate(int32_t p_net_no, board::BasicBoard* p_board) {
    if (((java::fr_cmp(p_net_no, 1) >= 0) && (java::fr_cmp(p_net_no, net_incompletes.length) <= 0))) {
        java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(p_board->get_connectable_items(java::fr_num(p_net_no)));
        delete this->net_incompletes[(p_net_no - 1)];
        (java::fr_assign(this->net_incompletes[(p_net_no - 1)], new interactive::NetIncompletes(p_net_no, item_list, p_board, this->locale)));
    }
}

void RatsNest::recalculate(int32_t p_net_no, java::util::Collection<board::Item*>* p_item_list, board::BasicBoard* p_board) {
    if (((java::fr_cmp(p_net_no, 1) >= 0) && (java::fr_cmp(p_net_no, net_incompletes.length) <= 0))) {
        java::util::Collection<board::Item*>* item_list = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>(p_item_list));
        delete this->net_incompletes[(p_net_no - 1)];
        (java::fr_assign(this->net_incompletes[(p_net_no - 1)], new interactive::NetIncompletes(p_net_no, item_list, p_board, this->locale)));
    }
}

int32_t RatsNest::incomplete_count() {
    int32_t result = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        (result += this->net_incompletes[i]->count());
    }
    return java::fr_num(result);
}

int32_t RatsNest::incomplete_count(int32_t p_net_no) {
    if (((java::fr_cmp(p_net_no, 0) <= 0) || (java::fr_cmp(p_net_no, net_incompletes.length) > 0))) {
        return java::fr_num(0);
    }
    return java::fr_num(this->net_incompletes[(p_net_no - 1)]->count());
}

int32_t RatsNest::length_violation_count() {
    int32_t result = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        if ((!java::fr_eq(this->net_incompletes[i]->get_length_violation(), 0))) {
            ++result;
        }
    }
    return java::fr_num(result);
}

double RatsNest::get_length_violation(int32_t p_net_no) {
    if (((java::fr_cmp(p_net_no, 0) <= 0) || (java::fr_cmp(p_net_no, net_incompletes.length) > 0))) {
        return java::fr_num(0);
    }
    return java::fr_num(this->net_incompletes[(p_net_no - 1)]->get_length_violation());
}

java::Array<interactive::RatsNest_AirLine*> RatsNest::get_airlines() {
    java::Array<interactive::RatsNest_AirLine*> result = java::Array<interactive::RatsNest_AirLine*>(this->incomplete_count());
    int32_t curr_index = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        java::util::Collection<interactive::RatsNest_AirLine*>* curr_list = java::narrow<java::util::Collection<interactive::RatsNest_AirLine*>*>(this->net_incompletes[i]->incompletes);
        for (auto* fr_fe_curr_line : java::iterate(curr_list)) {
            interactive::RatsNest_AirLine* curr_line = java::narrow<interactive::RatsNest_AirLine*>(fr_fe_curr_line);
{
            (java::fr_assign(result[curr_index], curr_line));
            ++curr_index;
        }
        }
    }
    return result;
}

void RatsNest::hide() {
    (java::fr_assign(this->hidden, true));
}

void RatsNest::show() {
    (java::fr_assign(this->hidden, false));
}

bool RatsNest::recalculate_length_violations() {
    bool result = java::fr_num(false);
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        if (this->net_incompletes[i]->calc_length_violation()) {
            (java::fr_assign(result, true));
        }
    }
    return java::fr_num(result);
}

bool RatsNest::is_hidden() {
    return java::fr_num(this->hidden);
}

void RatsNest::set_filter(int32_t p_net_no, bool p_value) {
    if (((java::fr_cmp(p_net_no, 1) < 0) || (java::fr_cmp(p_net_no, is_filtered.length) > 0))) {
        return;
    }
    (java::fr_assign(this->is_filtered[(p_net_no - 1)], p_value));
}

void RatsNest::draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    bool draw_length_violations_only = java::fr_num(this->hidden);
    for (int32_t i = 0; (java::fr_cmp(i, net_incompletes.length) < 0); ++i) {
        if (!this->is_filtered[i]) {
            this->net_incompletes[i]->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(p_graphics_context), java::fr_num(draw_length_violations_only));
        }
    }
}

RatsNest_AirLine::RatsNest_AirLine(rules::Net* p_net, board::Item* p_from_item, geometry::planar::FloatPoint* p_from_corner, board::Item* p_to_item, geometry::planar::FloatPoint* p_to_corner, java::util::Locale p_locale) {
    (java::fr_assign(this->net, p_net));
    (java::fr_assign(this->from_item, p_from_item));
    (java::fr_assign(this->from_corner, p_from_corner));
    (java::fr_assign(this->to_item, p_to_item));
    (java::fr_assign(this->to_corner, p_to_corner));
    (java::fr_assign(this->locale, p_locale));
}

int32_t RatsNest_AirLine::compareTo(interactive::RatsNest_AirLine* p_other) {
    return java::fr_num(this->net->name.compare(p_other->net->name));
}

QString RatsNest_AirLine::toString() {
    QString result = ((((this->net->name + QString::fromUtf8("\x3a\x20", 2)) + this->item_info(java::narrow<board::Item*>(this->from_item))) + QString::fromUtf8("\x20\x2d\x20", 3)) + this->item_info(java::narrow<board::Item*>(this->to_item)));
    return result;
}

QString RatsNest_AirLine::item_info(board::Item* p_item) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x52\x61\x74\x73\x4e\x65\x73\x74", 30), this->locale);
    QString result;
    if ((java::narrow<board::Pin*>(p_item) != nullptr)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(p_item));
        (java::fr_assign(result, ((curr_pin->component_name() + QString::fromUtf8("\x2c\x20", 2)) + curr_pin->name())));
    } else     if ((java::narrow<board::Via*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x76\x69\x61", 3))));
    } else     if ((java::narrow<board::Trace*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65", 5))));
    } else     if ((java::narrow<board::ConductionArea*>(p_item) != nullptr)) {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x63\x6f\x6e\x64\x75\x63\x74\x69\x6f\x6e\x5f\x61\x72\x65\x61", 15))));
    } else {
        (java::fr_assign(result, resources.getString(QString::fromUtf8("\x75\x6e\x6b\x6e\x6f\x77\x6e", 7))));
    }
    return result;
}

void RatsNest_AirLine::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x52\x61\x74\x73\x4e\x65\x73\x74", 30), p_locale);
    p_window->append_bold(resources.getString(QString::fromUtf8("\x69\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65", 10)));
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6e\x65\x74", 3))) + QString::fromUtf8("\x20", 1)));
    p_window->append(net->name);
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x66\x72\x6f\x6d", 4))) + QString::fromUtf8("\x20", 1)), QString::fromUtf8("\x49\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x20\x53\x74\x61\x72\x74\x20\x49\x74\x65\x6d", 21), java::narrow<board::ObjectInfoPanel_Printable*>(this->from_item));
    p_window->append(this->from_corner);
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x74\x6f", 2))) + QString::fromUtf8("\x20", 1)), QString::fromUtf8("\x49\x6e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x20\x45\x6e\x64\x20\x49\x74\x65\x6d", 19), java::narrow<board::ObjectInfoPanel_Printable*>(this->to_item));
    p_window->append(this->to_corner);
    p_window->newline();
}
}
