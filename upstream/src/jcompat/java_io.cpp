/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 *
 * Versioned C++ snapshot (.bin). Not Java serialization; DSN remains the
 * interchange format with the JAR / LayoutEditor.
 */
#include "java_io.h"
#include "board/RoutingBoard.h"
#include "interactive/BoardHandling.h"
#include "gui/BoardSavableSubWindow.h"
#include "designformats/specctra/DsnFile.h"

namespace java {
namespace io {

namespace {
constexpr quint8 TAG_NULL = 0;
constexpr quint8 TAG_POINT = 1;
constexpr quint8 TAG_RECT = 2;
constexpr quint8 TAG_COLOR = 3;
constexpr quint8 TAG_UTF = 4;
constexpr quint8 TAG_SAVED = 5;
constexpr quint8 TAG_DSN = 6;
constexpr quint8 TAG_SKIP = 7;
constexpr quint8 TAG_INT = 8;
constexpr quint8 TAG_BOOL = 9;
constexpr quint8 TAG_DOUBLE = 10;
constexpr char kMagic[] = { 'F', 'R', '2', 'B' };
constexpr quint32 kVersion = 1;
}

ObjectOutputStream::ObjectOutputStream(OutputStream* o)
    : wrapped(o)
    , ds(&buf, QIODevice::WriteOnly)
{
    ds.setByteOrder(QDataStream::BigEndian);
}

void ObjectOutputStream::ensure_header()
{
    if (header_written)
        return;
    header_written = true;
    ds.writeRawData(kMagic, 4);
    ds << kVersion;
}

void ObjectOutputStream::write_u8(quint8 v)
{
    ensure_header();
    ds << v;
}

void ObjectOutputStream::write_i32(int32_t v)
{
    ensure_header();
    ds << qint32(v);
}

void ObjectOutputStream::write_bytes(const QByteArray& a)
{
    ensure_header();
    ds << quint32(a.size());
    ds.writeRawData(a.constData(), a.size());
}

void ObjectOutputStream::writeInt(int32_t v)
{
    write_u8(TAG_INT);
    write_i32(v);
}

void ObjectOutputStream::writeBoolean(bool v)
{
    write_u8(TAG_BOOL);
    write_u8(v ? 1 : 0);
}

void ObjectOutputStream::writeDouble(double v)
{
    write_u8(TAG_DOUBLE);
    ensure_header();
    ds << v;
}

void ObjectOutputStream::writeUTF(const QString& s)
{
    write_u8(TAG_UTF);
    write_bytes(s.toUtf8());
}

void ObjectOutputStream::writeObject(const java::awt::Point& p)
{
    write_u8(TAG_POINT);
    write_i32(p.x);
    write_i32(p.y);
}

void ObjectOutputStream::writeObject(const java::awt::Rectangle& r)
{
    write_u8(TAG_RECT);
    write_i32(r.x());
    write_i32(r.y());
    write_i32(r.width());
    write_i32(r.height());
}

void ObjectOutputStream::writeObject(const QRect& r)
{
    writeObject(java::awt::Rectangle(r));
}

void ObjectOutputStream::writeObject(const QPoint& p)
{
    writeObject(java::awt::Point(p));
}

void ObjectOutputStream::writeObject(const QString& s)
{
    writeUTF(s);
}

void ObjectOutputStream::writeObject(java::lang::Object* o)
{
    ensure_header();
    if (!o) {
        write_u8(TAG_NULL);
        return;
    }
    if (dynamic_cast<board::RoutingBoard*>(o)) {
        auto* hdlg = static_cast<interactive::BoardHandling*>(snapshot_hdlg);
        if (hdlg) {
            ByteArrayOutputStream dsn;
            if (hdlg->export_to_dsn_file(&dsn, QStringLiteral("snapshot"), false)) {
                write_u8(TAG_DSN);
                write_bytes(dsn.buf);
                return;
            }
        }
        write_u8(TAG_SKIP);
        return;
    }
    if (auto* sa = dynamic_cast<gui::BoardSavableSubWindow_SavedAttributes*>(o)) {
        write_u8(TAG_SAVED);
        write_i32(sa->bounds.x());
        write_i32(sa->bounds.y());
        write_i32(sa->bounds.width());
        write_i32(sa->bounds.height());
        write_u8(sa->is_visible ? 1 : 0);
        return;
    }
    if (auto* cb = dynamic_cast<java::awt::ColorBox*>(o)) {
        write_u8(TAG_COLOR);
        write_i32(static_cast<int32_t>(cb->color.rgba()));
        return;
    }
    if (auto* pb = dynamic_cast<java::awt::PointBox*>(o)) {
        write_u8(TAG_POINT);
        write_i32(pb->x);
        write_i32(pb->y);
        return;
    }
    if (auto* rb = dynamic_cast<java::awt::RectBox*>(o)) {
        write_u8(TAG_RECT);
        write_i32(rb->x);
        write_i32(rb->y);
        write_i32(rb->w);
        write_i32(rb->h);
        return;
    }
    write_u8(TAG_SKIP);
}

void ObjectOutputStream::flush()
{
    ensure_header();
    if (wrapped) {
        for (; flushed_ < buf.size(); ++flushed_)
            wrapped->write(static_cast<uint8_t>(static_cast<unsigned char>(buf.at(flushed_))));
        wrapped->flush();
    }
}

void ObjectOutputStream::close()
{
    flush();
    if (wrapped)
        wrapped->close();
}

ObjectInputStream::ObjectInputStream(InputStream* o)
    : wrapped(o)
    , ds(&qbuf)
{
    ds.setByteOrder(QDataStream::BigEndian);
    if (o) {
        for (;;) {
            const int32_t b = o->read();
            if (b < 0)
                break;
            buf.append(static_cast<char>(b));
        }
    }
    qbuf.setData(buf);
    qbuf.open(QIODevice::ReadOnly);
    char mag[4] = {};
    if (ds.readRawData(mag, 4) != 4 || mag[0] != kMagic[0] || mag[1] != kMagic[1]
        || mag[2] != kMagic[2] || mag[3] != kMagic[3])
        return;
    quint32 ver = 0;
    ds >> ver;
    header_ok = (ver == kVersion);
}

quint8 ObjectInputStream::read_u8()
{
    quint8 v = 0;
    ds >> v;
    return v;
}

int32_t ObjectInputStream::read_i32()
{
    qint32 v = 0;
    ds >> v;
    return v;
}

QByteArray ObjectInputStream::read_bytes()
{
    quint32 n = 0;
    ds >> n;
    QByteArray a(int(n), Qt::Uninitialized);
    if (n)
        ds.readRawData(a.data(), int(n));
    return a;
}

java::lang::Object* ObjectInputStream::readObject()
{
    if (!header_ok || ds.atEnd())
        return nullptr;
    const quint8 tag = read_u8();
    switch (tag) {
    case TAG_NULL:
    case TAG_SKIP:
        return nullptr;
    case TAG_POINT: {
        auto* b = new java::awt::PointBox(read_i32(), read_i32());
        return b;
    }
    case TAG_RECT: {
        auto* b = new java::awt::RectBox(read_i32(), read_i32(), read_i32(), read_i32());
        return b;
    }
    case TAG_COLOR: {
        QColor c;
        c.setRgba(static_cast<QRgb>(static_cast<uint32_t>(read_i32())));
        return java::awt::box_color(c);
    }
    case TAG_UTF:
        return java::lang::box_string(QString::fromUtf8(read_bytes()));
    case TAG_SAVED: {
        const int x = read_i32();
        const int y = read_i32();
        const int w = read_i32();
        const int h = read_i32();
        const bool vis = read_u8() != 0;
        return new gui::BoardSavableSubWindow_SavedAttributes(
            java::awt::Rectangle(x, y, w, h), vis);
    }
    case TAG_DSN: {
        auto* b = new Fr2DsnBlob();
        b->bytes = read_bytes();
        return b;
    }
    case TAG_INT:
        return java::lang::Integer::valueOf(read_i32());
    case TAG_BOOL:
        return java::lang::Boolean::valueOf(read_u8() != 0);
    case TAG_DOUBLE: {
        double v = 0;
        ds >> v;
        return java::lang::Double::valueOf(v);
    }
    default:
        return nullptr;
    }
}

int32_t ObjectInputStream::readInt()
{
    auto* o = readObject();
    if (auto* i = dynamic_cast<java::lang::Integer*>(o))
        return i->intValue();
    return 0;
}

bool ObjectInputStream::readBoolean()
{
    auto* o = readObject();
    if (auto* b = dynamic_cast<java::lang::Boolean*>(o))
        return b->booleanValue();
    return false;
}

double ObjectInputStream::readDouble()
{
    auto* o = readObject();
    if (auto* d = dynamic_cast<java::lang::Double*>(o))
        return d->doubleValue();
    return 0;
}

QString ObjectInputStream::readUTF()
{
    auto* o = readObject();
    return o ? o->toString() : QString();
}

void ObjectInputStream::close()
{
    if (wrapped)
        wrapped->close();
}

} // namespace io
} // namespace java
