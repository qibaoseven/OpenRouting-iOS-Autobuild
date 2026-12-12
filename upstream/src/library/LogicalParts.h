#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace library {
class LogicalParts : public virtual java::lang::Object {
public:
    virtual library::LogicalPart* add(QString p_name, java::Array<library::LogicalPart_PartPin*> p_part_pin_arr);
    virtual library::LogicalPart* get(QString p_name);
    virtual library::LogicalPart* get(int32_t p_part_no);
    virtual int32_t count();
    java::util::Vector<library::LogicalPart*>* part_arr = nullptr;
    LogicalParts();
    virtual ~LogicalParts() = default;
};
}
