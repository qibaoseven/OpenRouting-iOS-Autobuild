#include "datastructures/IndentFileWriter.h"
#include "datastructures/fr_package.h"

namespace datastructures {
QString IndentFileWriter::INDENT_STRING = QString::fromUtf8("\x20\x20", 2);

QString IndentFileWriter::BEGIN_SCOPE = QString::fromUtf8("\x28", 1);

QString IndentFileWriter::END_SCOPE = QString::fromUtf8("\x29", 1);

IndentFileWriter::IndentFileWriter(java::io::OutputStream* p_stream) : java::io::OutputStreamWriter(p_stream) {
    this->current_indent_level = 0;

}

IndentFileWriter::IndentFileWriter() {
    this->current_indent_level = 0;
}

void IndentFileWriter::start_scope() {
    this->new_line();
    try {
    this->write(this->BEGIN_SCOPE);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x64\x65\x6e\x74\x46\x69\x6c\x65\x57\x72\x69\x74\x65\x72\x2e\x73\x74\x61\x72\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x74\x6f\x20\x66\x69\x6c\x65", 53));
    }
    ++this->current_indent_level;
}

void IndentFileWriter::end_scope() {
    --this->current_indent_level;
    this->new_line();
    try {
    this->write(this->END_SCOPE);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x64\x65\x6e\x74\x46\x69\x6c\x65\x57\x72\x69\x74\x65\x72\x2e\x65\x6e\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x74\x6f\x20\x66\x69\x6c\x65", 51));
    }
}

void IndentFileWriter::new_line() {
    try {
    this->write(QString::fromUtf8("\x0a", 1));
    for (int32_t i = 0; (java::fr_cmp(i, this->current_indent_level) < 0); ++i) {
        this->write(this->INDENT_STRING);
    }
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x64\x65\x6e\x74\x46\x69\x6c\x65\x57\x72\x69\x74\x65\x72\x2e\x6e\x65\x77\x5f\x6c\x69\x6e\x65\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x77\x72\x69\x74\x65\x20\x74\x6f\x20\x66\x69\x6c\x65", 50));
    }
}
}
