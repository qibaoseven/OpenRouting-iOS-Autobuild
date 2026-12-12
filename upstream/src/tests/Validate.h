#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace tests {
class Validate : public virtual java::lang::Object {
public:
    static bool check(QString p_s, board::BasicBoard* p_board);
    static bool check(QString p_s, board::BasicBoard* p_board, geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type);
    static void orthogonal(QString p_s, board::BasicBoard* p_board);
    static void multiple_of_45_degree(QString p_s, board::BasicBoard* p_board);
    static bool corners_on_grid(QString p_s, geometry::planar::Polyline* p_polyline);
    static int32_t stub_count(QString p_s, board::BasicBoard* p_board, int32_t p_net_no);
    static bool has_cycles(QString p_s, board::BasicBoard* p_board);
    static bool trace_count_exceeded(QString p_s, board::BasicBoard* p_board, int32_t p_net_no, int32_t p_max_count);
    static bool unconnnected_routing_items(QString p_s, board::BasicBoard* p_board);
    static java::Array<int32_t> last_violation_count;
    static bool first_time;
    static int32_t prev_stub_count;
    Validate() = default;
    virtual ~Validate() = default;
};
}
