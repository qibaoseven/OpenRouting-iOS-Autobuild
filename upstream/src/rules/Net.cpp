#include "rules/Net.h"
#include "rules/fr_package.h"
#include "board/Item.h"
#include "board/ObjectInfoPanel.h"
#include "datastructures/UndoableObjects.h"
#include "board/BasicBoard.h"
#include "board/Connectable.h"
#include "board/Pin.h"
#include "board/Trace.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ObjectInfoPanel.h"
#include "board/ObjectInfoPanel.h"
#include "datastructures/UndoableObjects.h"
#include "board/Item.h"
#include "board/Pin.h"
#include "board/BasicBoard.h"

#include <memory>

namespace rules {
Net::Net(QString p_name, int32_t p_subnet_number, int32_t p_no, rules::Nets* p_net_list, bool p_contains_plane) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->subnet_number, p_subnet_number));
    (java::fr_assign(this->net_number, p_no));
    (java::fr_assign(this->contains_plane_, p_contains_plane));
    (java::fr_assign(this->net_list, p_net_list));
    (java::fr_assign(this->net_class, p_net_list->get_board()->rules->get_default_net_class()));
}

QString Net::toString() {
    return this->name;
}

int32_t Net::compareTo(rules::Net* p_other) {
    return java::fr_num(this->name.compare(p_other->name, Qt::CaseInsensitive));
}

rules::NetClass* Net::get_class() {
    return java::narrow<rules::NetClass*>(this->net_class);
}

void Net::set_class(rules::NetClass* p_rule) {
    (java::fr_assign(this->net_class, p_rule));
}

java::util::Collection<board::Item*>* Net::get_terminal_items() {
    java::util::Collection<board::Item*>* result = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(this->net_list->get_board());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Connectable*>(curr_item) != nullptr)) {
            if ((curr_item->contains_net(java::fr_num(this->net_number)) && !curr_item->is_route())) {
                result->add(curr_item);
            }
        }
    }
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

java::util::Collection<board::Pin*>* Net::get_pins() {
    java::util::Collection<board::Pin*>* result = java::narrow<java::util::Collection<board::Pin*>*>(new java::util::LinkedList<board::Pin*>());
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(this->net_list->get_board());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if ((java::narrow<board::Pin*>(curr_item) != nullptr)) {
            if (curr_item->contains_net(java::fr_num(this->net_number))) {
                result->add(java::narrow<board::Pin*>(curr_item));
            }
        }
    }
    return java::narrow<java::util::Collection<board::Pin*>*>(result);
}

java::util::Collection<board::Item*>* Net::get_items() {
    java::util::Collection<board::Item*>* result = java::narrow<java::util::Collection<board::Item*>*>(new java::util::LinkedList<board::Item*>());
    board::BasicBoard* board = java::narrow<board::BasicBoard*>(this->net_list->get_board());
    java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>* it = java::narrow<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>*>(board->item_list->start_read_object());
    std::unique_ptr<java::util::Iterator<datastructures::UndoableObjects_UndoableObjectNode*>> it_owner(it);
    for (; ; ) {
        board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(board->item_list->read_object(it)));
        if (java::fr_eq(curr_item, nullptr)) {
            break;
        }
        if (curr_item->contains_net(java::fr_num(this->net_number))) {
            result->add(curr_item);
        }
    }
    return java::narrow<java::util::Collection<board::Item*>*>(result);
}

double Net::get_trace_length() {
    double cumulative_trace_length = java::fr_num(0);
    java::util::Collection<board::Item*>* net_items = java::narrow<java::util::Collection<board::Item*>*>(net_list->get_board()->get_connectable_items(java::fr_num(this->net_number)));
    for (auto* fr_fe_curr_item : java::iterate(net_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Trace*>(curr_item) != nullptr)) {
            (cumulative_trace_length += java::narrow<board::Trace*>(curr_item)->get_length());
        }
    }
    }
    return java::fr_num(cumulative_trace_length);
}

int32_t Net::get_via_count() {
    int32_t result = java::fr_num(0);
    java::util::Collection<board::Item*>* net_items = java::narrow<java::util::Collection<board::Item*>*>(net_list->get_board()->get_connectable_items(java::fr_num(this->net_number)));
    for (auto* fr_fe_curr_item : java::iterate(net_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        if ((java::narrow<board::Via*>(curr_item) != nullptr)) {
            ++result;
        }
    }
    }
    return java::fr_num(result);
}

void Net::set_contains_plane(bool p_value) {
    (java::fr_assign(this->contains_plane_, p_value));
}

bool Net::contains_plane() {
    return java::fr_num(this->contains_plane_);
}

void Net::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::lang::Integer* via_count = java::lang::Integer::valueOf(java::fr_num(this->get_via_count()));
    double cumulative_trace_length = java::fr_num(this->get_trace_length());
    java::util::Collection<board::Item*>* terminal_items = java::narrow<java::util::Collection<board::Item*>*>(this->get_terminal_items());
    java::util::Collection<board::ObjectInfoPanel_Printable*>* terminals = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    terminals->addAll(terminal_items);
    java::lang::Integer* terminal_item_count = java::lang::Integer::valueOf(java::fr_num(terminals->size()));
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x6e\x65\x74", 3)) + QString::fromUtf8("\x20", 1)));
    p_window->append_bold(this->name);
    p_window->append_bold(QString::fromUtf8("\x3a\x20", 2));
    p_window->append((resources.getString(QString::fromUtf8("\x63\x6c\x61\x73\x73", 5)) + QString::fromUtf8("\x20", 1)));
    p_window->append(net_class->get_name(), resources.getString(QString::fromUtf8("\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73", 9)), java::narrow<board::ObjectInfoPanel_Printable*>(this->net_class));
    p_window->append(QString::fromUtf8("\x2c\x20", 2));
    p_window->append_objects(terminal_item_count->toString(), resources.getString(QString::fromUtf8("\x74\x65\x72\x6d\x69\x6e\x61\x6c\x5f\x69\x74\x65\x6d\x73\x5f\x32", 16)), terminals);
    p_window->append((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x74\x65\x72\x6d\x69\x6e\x61\x6c\x5f\x69\x74\x65\x6d\x73", 14))));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x63\x6f\x75\x6e\x74", 9))) + QString::fromUtf8("\x20", 1)));
    p_window->append(via_count->toString());
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x6c\x65\x6e\x67\x74\x68", 12))) + QString::fromUtf8("\x20", 1)));
    p_window->append(cumulative_trace_length);
    p_window->newline();
}
}
