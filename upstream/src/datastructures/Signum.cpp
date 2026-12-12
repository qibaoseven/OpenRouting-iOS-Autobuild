#include "datastructures/Signum.h"
#include "datastructures/fr_package.h"

namespace datastructures {
datastructures::Signum* Signum::POSITIVE = new datastructures::Signum(QString::fromUtf8("\x70\x6f\x73\x69\x74\x69\x76\x65", 8));

datastructures::Signum* Signum::NEGATIVE = new datastructures::Signum(QString::fromUtf8("\x6e\x65\x67\x61\x74\x69\x76\x65", 8));

datastructures::Signum* Signum::ZERO = new datastructures::Signum(QString::fromUtf8("\x7a\x65\x72\x6f", 4));

Signum::Signum(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

datastructures::Signum* Signum::of(double p_value) {
    datastructures::Signum* result = nullptr;
    if ((java::fr_cmp(p_value, 0) > 0)) {
        (java::fr_assign(result, Signum::POSITIVE));
    } else     if ((java::fr_cmp(p_value, 0) < 0)) {
        (java::fr_assign(result, Signum::NEGATIVE));
    } else {
        (java::fr_assign(result, Signum::ZERO));
    }
    return java::narrow<datastructures::Signum*>(result);
}

int32_t Signum::as_int(double p_value) {
    int32_t result;
    if ((java::fr_cmp(p_value, 0) > 0)) {
        (java::fr_assign(result, 1));
    } else     if ((java::fr_cmp(p_value, 0) < 0)) {
        (java::fr_assign(result, -1));
    } else {
        (java::fr_assign(result, 0));
    }
    return java::fr_num(result);
}

QString Signum::to_string() {
    return this->name;
}

datastructures::Signum* Signum::negate() {
    datastructures::Signum* result = nullptr;
    if (java::fr_eq(this, this->POSITIVE)) {
        (java::fr_assign(result, this->NEGATIVE));
    } else     if (java::fr_eq(this, this->NEGATIVE)) {
        (java::fr_assign(result, this->POSITIVE));
    } else {
        (java::fr_assign(result, this));
    }
    return java::narrow<datastructures::Signum*>(result);
}
}
