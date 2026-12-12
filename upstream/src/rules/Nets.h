#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace rules {
class Nets : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777188LL;
    Nets();
    virtual int32_t max_net_no();
    virtual rules::Net* get(QString p_name, int32_t p_subnet_number);
    virtual java::util::Collection<rules::Net*>* get(QString p_name);
    virtual rules::Net* get(int32_t p_net_no);
    virtual rules::Net* new_net(java::util::Locale p_locale);
    virtual rules::Net* add(QString p_name, int32_t p_subnet_number, bool p_contains_plane);
    static bool is_normal_net_no(int32_t p_net_no);
    virtual void set_board(board::BasicBoard* p_board);
    virtual board::BasicBoard* get_board();
    static constexpr int32_t max_legal_net_no = 9999999;
    static constexpr int32_t hidden_net_no = 10000001;
    java::util::Vector<rules::Net*>* net_arr = nullptr;
    board::BasicBoard* board = nullptr;
    virtual ~Nets() = default;
};
}
