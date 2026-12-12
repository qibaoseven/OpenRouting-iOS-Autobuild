/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#ifndef FR_JAVA_IO_H
#define FR_JAVA_IO_H

#include "java_lang.h"
#include "java_awt.h"
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QDir>
#include <QtCore/QIODevice>
#include <QtCore/QDataStream>
#include <QtCore/QTextStream>
#include <QtCore/QBuffer>

namespace java {
namespace io {

class FileNotFoundException : public IOException {
public:
    using IOException::IOException;
};

class File {
public:
    QString path;
    File() = default;
    explicit File(const QString& p) : path(p) {}
    File(const File& parent, const QString& child)
        : path(QDir(parent.path).filePath(child))
    {
    }
    File(const QString& parent, const QString& child)
        : path(QDir(parent).filePath(child))
    {
    }
    QString getName() const { return QFileInfo(path).fileName(); }
    QString getParent() const { return QFileInfo(path).absolutePath(); }
    File* getParentFile() const { return new File(getParent()); }
    QString getPath() const { return path; }
    QString getAbsolutePath() const { return QFileInfo(path).absoluteFilePath(); }
    bool exists() const { return QFileInfo::exists(path); }
    bool isDirectory() const { return QFileInfo(path).isDir(); }
    bool isFile() const { return QFileInfo(path).isFile(); }
    bool delete_() { return QFile::remove(path); }
    bool renameTo(File* dest)
    {
        if (!dest)
            return false;
        return QFile::rename(path, dest->path);
    }
    int64_t length() const { return QFileInfo(path).size(); }
};

class InputStream {
public:
    virtual ~InputStream() = default;
    virtual int32_t read() = 0;
    virtual int32_t read(Array<int8_t>& buf, int32_t off, int32_t len)
    {
        int32_t i = 0;
        for (; i < len; ++i)
        {
            int32_t b = read();
            if (b < 0)
                return i == 0 ? -1 : i;
            buf[off + i] = static_cast<int8_t>(b);
        }
        return i;
    }
    virtual void close() {}
    virtual int32_t available() { return 0; }
};

class OutputStream {
public:
    virtual ~OutputStream() = default;
    virtual void write(int32_t b) = 0;
    virtual void write(const Array<int8_t>& buf, int32_t off, int32_t len)
    {
        for (int32_t i = 0; i < len; ++i)
            write(static_cast<uint8_t>(buf[off + i]));
    }
    virtual void write(const char* s)
    {
        if (!s)
            return;
        for (const char* p = s; *p; ++p)
            write(static_cast<uint8_t>(*p));
    }
    virtual void flush() {}
    virtual void close() {}
};

class FileInputStream : public InputStream {
public:
    QFile file;
    explicit FileInputStream(File* f) : FileInputStream(f ? f->path : QString()) {}
    explicit FileInputStream(const QString& p) : file(p)
    {
        if (!file.open(QIODevice::ReadOnly))
            throw new FileNotFoundException("cannot open " + p);
    }
    int32_t read() override
    {
        char c;
        if (file.read(&c, 1) != 1)
            return -1;
        return static_cast<uint8_t>(c);
    }
    void close() override { file.close(); }
};

class FileOutputStream : public OutputStream {
public:
    QFile file;
    explicit FileOutputStream(File* f) : FileOutputStream(f ? f->path : QString()) {}
    explicit FileOutputStream(const QString& p) : file(p)
    {
        if (!file.open(QIODevice::WriteOnly))
            throw new IOException("cannot write " + p);
    }
    void write(int32_t b) override
    {
        char c = static_cast<char>(b);
        file.write(&c, 1);
    }
    void flush() override { file.flush(); }
    void close() override { file.close(); }
};

class OutputStreamWriter {
public:
    OutputStream* out = nullptr;
    OutputStreamWriter() = default;
    explicit OutputStreamWriter(OutputStream* o) : out(o) {}
    virtual ~OutputStreamWriter() = default;
    virtual void write(const QString& s)
    {
        QByteArray b = s.toUtf8();
        for (int i = 0; i < b.size(); ++i)
            out->write(static_cast<uint8_t>(b[i]));
    }
    virtual void write(const char* s) { write(QString::fromUtf8(s)); }
    virtual void flush() { if (out) out->flush(); }
    virtual void close() { if (out) out->close(); }
};

class FileWriter : public OutputStreamWriter {
public:
    explicit FileWriter(File* f) : OutputStreamWriter(new FileOutputStream(f)) {}
    explicit FileWriter(const QString& p) : OutputStreamWriter(new FileOutputStream(p)) {}
};

class Reader {
public:
    virtual ~Reader() = default;
    virtual int32_t read() { return -1; }
    virtual int32_t read(java::Array<int32_t>& buf, int32_t off, int32_t len)
    {
        int32_t n = 0;
        for (; n < len; ++n)
        {
            int32_t c = read();
            if (c < 0)
                return n == 0 ? -1 : n;
            buf[off + n] = c;
        }
        return n;
    }
    virtual int32_t read(java::Array<QChar>& buf, int32_t off, int32_t len)
    {
        int32_t n = 0;
        for (; n < len; ++n)
        {
            int32_t c = read();
            if (c < 0)
                return n == 0 ? -1 : n;
            buf[off + n] = QChar(static_cast<ushort>(c));
        }
        return n;
    }
    virtual void close() {}
};

class InputStreamReader : public Reader {
public:
    InputStream* in;
    explicit InputStreamReader(InputStream* i) : in(i) {}
    int32_t read() override { return in ? in->read() : -1; }
};

class Fr2DsnBlob : public java::lang::Object {
public:
    QByteArray bytes;
};

class ObjectOutputStream {
public:
    OutputStream* wrapped = nullptr;
    void* snapshot_hdlg = nullptr;
    QByteArray buf;
    QDataStream ds;
    bool header_written = false;
    int flushed_ = 0;
    explicit ObjectOutputStream(OutputStream* o);
    void writeObject(java::lang::Object* o);
    void writeObject(const java::awt::Point& p);
    void writeObject(const java::awt::Rectangle& r);
    void writeObject(const QRect& r);
    void writeObject(const QPoint& p);
    void writeObject(const QString& s);
    void writeObject(const void*) { writeObject(static_cast<java::lang::Object*>(nullptr)); }
    template<typename T>
    void writeObject(T* p)
    {
        writeObject(dynamic_cast<java::lang::Object*>(p));
    }
    template<typename T>
    void writeObject(const T&)
    {
        writeObject(static_cast<java::lang::Object*>(nullptr));
    }
    void defaultWriteObject() {}
    void writeInt(int32_t v);
    void writeBoolean(bool v);
    void writeDouble(double v);
    void writeUTF(const QString& s);
    void flush();
    void close();
    void ensure_header();
    void write_u8(quint8 v);
    void write_i32(int32_t v);
    void write_bytes(const QByteArray& a);
};

class ObjectInputStream {
public:
    InputStream* wrapped = nullptr;
    QByteArray buf;
    QBuffer qbuf;
    QDataStream ds;
    bool header_ok = false;
    explicit ObjectInputStream(InputStream* o);
    java::lang::Object* readObject();
    void defaultReadObject() {}
    int32_t readInt();
    bool readBoolean();
    double readDouble();
    QString readUTF();
    void close();
    quint8 read_u8();
    int32_t read_i32();
    QByteArray read_bytes();
};

class ByteArrayOutputStream : public OutputStream {
public:
    QByteArray buf;
    void write(int32_t b) override { buf.append(static_cast<char>(b)); }
    java::Array<int8_t> toByteArray() const
    {
        java::Array<int8_t> a(buf.size());
        for (int i = 0; i < buf.size(); ++i)
            a[i] = static_cast<int8_t>(buf[i]);
        return a;
    }
};

class ByteArrayInputStream : public InputStream {
public:
    QByteArray buf;
    int pos = 0;
    explicit ByteArrayInputStream(const java::Array<int8_t>& a)
    {
        if (a.is_null)
            return;
        buf.resize(a.length);
        for (int i = 0; i < a.length; ++i)
            buf[i] = static_cast<char>(a[i]);
    }
    explicit ByteArrayInputStream(const QByteArray& a) : buf(a) {}
    int32_t read() override
    {
        if (pos >= buf.size())
            return -1;
        return static_cast<uint8_t>(buf[pos++]);
    }
};

} // namespace io
} // namespace java

#endif
