#include "library/LogicalParts.h"
#include "library/fr_package.h"
#include "board/LayerStructure.h"
#include "board/Layer.h"

namespace library {
LogicalParts::LogicalParts() {
    this->part_arr = new java::util::Vector<library::LogicalPart*>();
}

library::LogicalPart* LogicalParts::add(QString p_name, java::Array<library::LogicalPart_PartPin*> p_part_pin_arr) {
    java::util::Arrays::sort(p_part_pin_arr);
    library::LogicalPart* new_part = java::narrow<library::LogicalPart*>(new library::LogicalPart(p_name, (part_arr->size() + 1), p_part_pin_arr));
    part_arr->add(new_part);
    return java::narrow<library::LogicalPart*>(new_part);
}

library::LogicalPart* LogicalParts::get(QString p_name) {
    for (auto* fr_fe_curr_part : java::iterate(this->part_arr)) {
        library::LogicalPart* curr_part = java::narrow<library::LogicalPart*>(fr_fe_curr_part);
{
        if (((!java::fr_eq(curr_part, nullptr)) && java::fr_eq(curr_part->name.compare(p_name, Qt::CaseInsensitive), 0))) {
            return java::narrow<library::LogicalPart*>(curr_part);
        }
    }
    }
    return nullptr;
}

library::LogicalPart* LogicalParts::get(int32_t p_part_no) {
    library::LogicalPart* result = java::narrow<library::LogicalPart*>(part_arr->elementAt((p_part_no - 1)));
    if (((!java::fr_eq(result, nullptr)) && (!java::fr_eq(result->no, p_part_no)))) {
        java::lang::System::out.println(QString::fromUtf8("\x4c\x6f\x67\x69\x63\x61\x6c\x50\x61\x72\x74\x73\x2e\x67\x65\x74\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x70\x61\x72\x74\x20\x6e\x75\x6d\x62\x65\x72", 42));
    }
    return java::narrow<library::LogicalPart*>(result);
}

int32_t LogicalParts::count() {
    return java::fr_num(part_arr->size());
}
}
