#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "datastructures/IdNoGenerator.h"
namespace board {
class ItemIdNoGenerator : public virtual java::lang::Object, public virtual datastructures::IdNoGenerator {
public:
    ItemIdNoGenerator();
    virtual int32_t new_no();
    virtual int32_t max_generated_no();
    int32_t last_generated_id_no = 0;
    static int32_t c_max_id_no;
    using datastructures::IdNoGenerator::max_generated_no;
    using datastructures::IdNoGenerator::new_no;
    virtual ~ItemIdNoGenerator() = default;
};
}
