#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class FileFilter : public virtual java::lang::Object {
public:
    FileFilter(java::Array<QString> p_extensions);
    virtual QString getDescription();
    virtual bool accept(java::io::File* p_file);
    java::Array<QString> extensions{};
    FileFilter() = default;
    virtual ~FileFilter() = default;
};
}
