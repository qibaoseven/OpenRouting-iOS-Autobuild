#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class IndentFileWriter : public java::io::OutputStreamWriter {
public:
    IndentFileWriter(java::io::OutputStream* p_stream);
    virtual void start_scope();
    virtual void end_scope();
    virtual void new_line();
    int32_t current_indent_level = 0;
    static QString INDENT_STRING;
    static QString BEGIN_SCOPE;
    static QString END_SCOPE;
    IndentFileWriter();
    virtual ~IndentFileWriter() = default;
};
}
