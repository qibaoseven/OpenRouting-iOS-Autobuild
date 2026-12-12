#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class IdentifierType : public virtual java::lang::Object {
public:
    IdentifierType(java::Array<QString> p_reserved_chars, QString p_string_quote);
    virtual void write(QString p_name, java::io::OutputStreamWriter* p_file);
    virtual bool is_legal(QString p_string);
    virtual QString quote(QString p_string);
    QString string_quote{};
    java::Array<QString> reserved_chars{};
    IdentifierType() = default;
    virtual ~IdentifierType() = default;
};
}
