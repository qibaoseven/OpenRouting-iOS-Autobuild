#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace rules {
class DefaultItemClearanceClasses : public virtual java::lang::Object {
public:
    DefaultItemClearanceClasses();
    DefaultItemClearanceClasses(rules::DefaultItemClearanceClasses* p_classes);
    virtual int32_t get(rules::DefaultItemClearanceClasses_ItemClass* p_item_class);
    virtual void set(rules::DefaultItemClearanceClasses_ItemClass* p_item_class, int32_t p_index);
    virtual void set_all(int32_t p_index);
    java::Array<int32_t> arr{};
    virtual ~DefaultItemClearanceClasses() = default;
};
class DefaultItemClearanceClasses_ItemClass : public java::lang::Enum {
public:
    static rules::DefaultItemClearanceClasses_ItemClass* NONE;
    static rules::DefaultItemClearanceClasses_ItemClass* TRACE;
    static rules::DefaultItemClearanceClasses_ItemClass* VIA;
    static rules::DefaultItemClearanceClasses_ItemClass* PIN;
    static rules::DefaultItemClearanceClasses_ItemClass* SMD;
    static rules::DefaultItemClearanceClasses_ItemClass* AREA;
    static java::Array<rules::DefaultItemClearanceClasses_ItemClass*> values();
    DefaultItemClearanceClasses_ItemClass(QString p_name, int32_t p_ord = 0);
    virtual ~DefaultItemClearanceClasses_ItemClass() = default;
};
}
