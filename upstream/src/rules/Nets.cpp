#include "rules/Nets.h"
#include "rules/fr_package.h"
#include "board/BasicBoard.h"
#include "board/Item.h"
#include "board/Pin.h"
#include "board/BasicBoard.h"

namespace rules {
Nets::Nets() {
    (java::fr_assign(this->net_arr, new java::util::Vector<rules::Net*>()));
}

int32_t Nets::max_net_no() {
    return java::fr_num(net_arr->size());
}

rules::Net* Nets::get(QString p_name, int32_t p_subnet_number) {
    for (auto* fr_fe_curr_net : java::iterate(this->net_arr)) {
        rules::Net* curr_net = java::narrow<rules::Net*>(fr_fe_curr_net);
{
        if (((!java::fr_eq(curr_net, nullptr)) && java::fr_eq(curr_net->name.compare(p_name, Qt::CaseInsensitive), 0))) {
            if (java::fr_eq(curr_net->subnet_number, p_subnet_number)) {
                return java::narrow<rules::Net*>(curr_net);
            }
        }
    }
    }
    return nullptr;
}

java::util::Collection<rules::Net*>* Nets::get(QString p_name) {
    java::util::Collection<rules::Net*>* result = java::narrow<java::util::Collection<rules::Net*>*>(new java::util::LinkedList<rules::Net*>());
    for (auto* fr_fe_curr_net : java::iterate(this->net_arr)) {
        rules::Net* curr_net = java::narrow<rules::Net*>(fr_fe_curr_net);
{
        if (((!java::fr_eq(curr_net, nullptr)) && java::fr_eq(curr_net->name.compare(p_name, Qt::CaseInsensitive), 0))) {
            result->add(curr_net);
        }
    }
    }
    return java::narrow<java::util::Collection<rules::Net*>*>(result);
}

rules::Net* Nets::get(int32_t p_net_no) {
    if (((java::fr_cmp(p_net_no, 1) < 0) || (java::fr_cmp(p_net_no, net_arr->size()) > 0))) {
        return nullptr;
    }
    rules::Net* result = java::narrow<rules::Net*>(net_arr->elementAt((p_net_no - 1)));
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(result->net_number, p_net_no)))) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x73\x2e\x67\x65\x74\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x6e\x65\x74\x5f\x6e\x6f", 29));
    }
    return java::narrow<rules::Net*>(result);
}

rules::Net* Nets::new_net(java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x72\x75\x6c\x65\x73\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 23), p_locale);
    QString net_name = (resources.getString(QString::fromUtf8("\x6e\x65\x74\x23", 4)) + java::lang::Integer::valueOf((net_arr->size() + 1))->toString());
    return java::narrow<rules::Net*>(this->add(net_name, java::fr_num(1), java::fr_num(false)));
}

rules::Net* Nets::add(QString p_name, int32_t p_subnet_number, bool p_contains_plane) {
    int32_t new_net_no = java::fr_num((net_arr->size() + 1));
    if ((java::fr_cmp(new_net_no, this->max_legal_net_no) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x73\x2e\x61\x64\x64\x5f\x6e\x65\x74\x3a\x20\x6d\x61\x78\x5f\x6e\x65\x74\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 37));
    }
    rules::Net* new_net = java::narrow<rules::Net*>(new rules::Net(p_name, p_subnet_number, new_net_no, this, p_contains_plane));
    net_arr->add(new_net);
    return java::narrow<rules::Net*>(new_net);
}

bool Nets::is_normal_net_no(int32_t p_net_no) {
    return java::fr_num(((java::fr_cmp(p_net_no, 0) > 0) && (java::fr_cmp(p_net_no, Nets::max_legal_net_no) <= 0)));
}

void Nets::set_board(board::BasicBoard* p_board) {
    (java::fr_assign(this->board, p_board));
}

board::BasicBoard* Nets::get_board() {
    return java::narrow<board::BasicBoard*>(this->board);
}
}
