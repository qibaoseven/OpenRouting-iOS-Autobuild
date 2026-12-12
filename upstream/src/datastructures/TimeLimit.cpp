#include "datastructures/TimeLimit.h"
#include "datastructures/fr_package.h"

namespace datastructures {
TimeLimit::TimeLimit(int32_t p_milli_seconds) {
    (java::fr_assign(this->time_limit, p_milli_seconds));
    (java::fr_assign(this->time_stamp, java::util::Date().getTime()));
}

bool TimeLimit::limit_exceeded() {
    int64_t curr_time = java::fr_num(java::util::Date().getTime());
    return java::fr_num((java::fr_cmp((curr_time - this->time_stamp), this->time_limit) > 0));
}

void TimeLimit::muultiply(double p_factor) {
    if ((java::fr_cmp(p_factor, 0) <= 0)) {
        return;
    }
    double new_limit = java::fr_num((p_factor * this->time_limit));
    (java::fr_assign(new_limit, java::lang::Math::min(new_limit, java::lang::Integer::MAX_VALUE)));
    (java::fr_assign(this->time_limit, static_cast<int32_t>(new_limit)));
}
}
