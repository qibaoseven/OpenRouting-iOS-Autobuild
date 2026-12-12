#include "rules/DefaultItemClearanceClasses.h"
#include "rules/fr_package.h"
#include "board/Item.h"
#include "board/Pin.h"
#include "board/BasicBoard.h"

namespace rules {
DefaultItemClearanceClasses::DefaultItemClearanceClasses() {
    this->arr = java::Array<int32_t>(rules::DefaultItemClearanceClasses_ItemClass::values()->length);
    for (int32_t i = 1; (java::fr_cmp(i, rules::DefaultItemClearanceClasses_ItemClass::values()->length) < 0); ++i) {
        (java::fr_assign(this->arr[i], 1));
    }
}

DefaultItemClearanceClasses::DefaultItemClearanceClasses(rules::DefaultItemClearanceClasses* p_classes) {
    this->arr = java::Array<int32_t>(rules::DefaultItemClearanceClasses_ItemClass::values()->length);
    for (int32_t i = 1; (java::fr_cmp(i, rules::DefaultItemClearanceClasses_ItemClass::values()->length) < 0); ++i) {
        (java::fr_assign(this->arr[i], p_classes->arr[i]));
    }
}

int32_t DefaultItemClearanceClasses::get(rules::DefaultItemClearanceClasses_ItemClass* p_item_class) {
    return java::fr_num(this->arr[p_item_class->ordinal()]);
}

void DefaultItemClearanceClasses::set(rules::DefaultItemClearanceClasses_ItemClass* p_item_class, int32_t p_index) {
    (java::fr_assign(this->arr[p_item_class->ordinal()], p_index));
}

void DefaultItemClearanceClasses::set_all(int32_t p_index) {
    for (int32_t i = 1; (java::fr_cmp(i, this->arr.length) < 0); ++i) {
        (java::fr_assign(this->arr[i], p_index));
    }
}

DefaultItemClearanceClasses_ItemClass::DefaultItemClearanceClasses_ItemClass(QString p_name, int32_t p_ord) { this->name = p_name; this->ord = p_ord; }

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::NONE = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("NONE"), 0);

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::TRACE = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("TRACE"), 1);

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::VIA = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("VIA"), 2);

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::PIN = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("PIN"), 3);

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::SMD = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("SMD"), 4);

rules::DefaultItemClearanceClasses_ItemClass* DefaultItemClearanceClasses_ItemClass::AREA = new DefaultItemClearanceClasses_ItemClass(QString::fromUtf8("AREA"), 5);

java::Array<rules::DefaultItemClearanceClasses_ItemClass*> DefaultItemClearanceClasses_ItemClass::values() {
    java::Array<rules::DefaultItemClearanceClasses_ItemClass*> a(6);
    a[0] = NONE;
    a[1] = TRACE;
    a[2] = VIA;
    a[3] = PIN;
    a[4] = SMD;
    a[5] = AREA;
    return a;
}
}
