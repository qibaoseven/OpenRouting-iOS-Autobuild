#include "datastructures/IdentifierType.h"
#include "datastructures/fr_package.h"

namespace datastructures {
IdentifierType::IdentifierType(java::Array<QString> p_reserved_chars, QString p_string_quote) {
    (java::fr_assign(this->reserved_chars, p_reserved_chars));
    (java::fr_assign(this->string_quote, p_string_quote));
}

void IdentifierType::write(QString p_name, java::io::OutputStreamWriter* p_file) {
    try {
    if (this->is_legal(p_name)) {
        p_file->write(p_name);
    } else {
        p_file->write(this->quote(p_name));
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x64\x65\x6e\x74\x46\x69\x6c\x65\x57\x72\x69\x74\x65\x72\x2e\x6e\x65\x77\x5f\x6c\x69\x6e\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x74\x6f\x20\x66\x69\x6c\x65", 50));
    }
}

bool IdentifierType::is_legal(QString p_string) {
    if (java::fr_eq(p_string, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x64\x65\x6e\x74\x69\x66\x69\x65\x72\x54\x79\x70\x65\x2e\x69\x73\x5f\x6c\x65\x67\x61\x6c\x3a\x20\x70\x5f\x73\x74\x72\x69\x6e\x67\x20\x69\x73\x20\x6e\x75\x6c\x6c", 41));
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, reserved_chars.length) < 0); ++i) {
        if (p_string.contains(this->reserved_chars[i])) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

QString IdentifierType::quote(QString p_string) {
    return ((this->string_quote + p_string) + this->string_quote);
}
}
