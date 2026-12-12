#include "datastructures/FileFilter.h"
#include "datastructures/fr_package.h"

namespace datastructures {
FileFilter::FileFilter(java::Array<QString> p_extensions) {
    (java::fr_assign(this->extensions, p_extensions));
}

QString FileFilter::getDescription() {
    QString message = QString::fromUtf8("\x66\x69\x6c\x65\x73\x20\x77\x69\x74\x68\x20\x74\x68\x65\x20\x65\x78\x74\x65\x6e\x73\x69\x6f\x6e\x73", 25);
    for (int32_t i = 0; (java::fr_cmp(i, extensions.length) < 0); ++i) {
        (message += (QString::fromUtf8("\x20\x2e", 2) + this->extensions[i]));
        if (java::fr_eq(i, (extensions.length - 2))) {
            (message += QString::fromUtf8("\x20\x6f\x72\x20", 4));
        } else         if ((java::fr_cmp(i, (extensions.length - 2)) < 0)) {
            (message += QString::fromUtf8("\x2c\x20", 2));
        }
    }
    return message;
}

bool FileFilter::accept(java::io::File* p_file) {
    if (p_file->isDirectory()) {
        return java::fr_num(true);
    }
    QString file_name = p_file->getName();
    java::Array<QString> name_parts = java::lang::str_split(file_name, QString::fromUtf8("\x5c\x2e", 2));
    if ((java::fr_cmp(name_parts.length, 2) < 0)) {
        return java::fr_num(false);
    }
    QString found_extension = name_parts[(name_parts.length - 1)];
    for (int32_t i = 0; (java::fr_cmp(i, extensions.length) < 0); ++i) {
        if (java::fr_eq(found_extension.compare(this->extensions[i], Qt::CaseInsensitive), 0)) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}
}
