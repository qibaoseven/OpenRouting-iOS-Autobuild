#ifndef FR_JCOMPAT_H
#define FR_JCOMPAT_H

#include "java_lang.h"
#include "java_math.h"
#include "java_util.h"
#include "java_io.h"
#include "java_awt.h"
#include "java_swing.h"

#ifdef NULL
#undef NULL
#endif
#ifdef TRUE
#undef TRUE
#endif
#ifdef FALSE
#undef FALSE
#endif
#ifdef ERROR
#undef ERROR
#endif

namespace java {
namespace text {
class NumberFormat {
public:
    int maxFrac = 6;
    int minFrac = 0;
    static NumberFormat* getInstance(const java::util::Locale& = java::util::Locale())
    {
        return new NumberFormat();
    }
    static NumberFormat* getIntegerInstance(const java::util::Locale& = java::util::Locale())
    {
        auto* n = new NumberFormat();
        n->maxFrac = 0;
        return n;
    }
    QString format(double v) const
    {
        const int maxf = maxFrac < 0 ? 0 : maxFrac;
        const int minf = minFrac < 0 ? 0 : (minFrac > maxf ? maxf : minFrac);
        QString s = QString::number(v, 'f', maxf);
        const int dot = s.indexOf(QLatin1Char('.'));
        if (dot >= 0)
        {
            int end = s.size();
            while (end - dot - 1 > minf && s.at(end - 1) == QLatin1Char('0'))
                --end;
            if (end == dot + 1)
                --end; // drop the trailing '.'
            s.truncate(end);
        }
        return s;
    }
    QString format(int32_t v) const { return QString::number(v); }
    QString format(int64_t v) const { return QString::number(v); }
    QString format(java::lang::Integer* v) const { return format(v ? v->intValue() : 0); }
    QString format(java::lang::Long* v) const { return format(v ? v->longValue() : 0); }
    QString format(java::lang::Float* v) const { return format(v ? static_cast<double>(v->floatValue()) : 0.0); }
    QString format(java::lang::Number* v) const { return format(v ? v->doubleValue() : 0.0); }
    QString format(java::lang::Object* v) const { return v ? v->toString() : QString(); }
    void setMaximumFractionDigits(int32_t n) { maxFrac = n; }
    void setMinimumFractionDigits(int32_t n) { minFrac = n; }
    void setGroupingUsed(bool) {}
    double parse(const QString& s) const { return s.toDouble(); }
};
}
}

#include <thread>
#include <atomic>
#include <QtCore/QThread>
#include <QtCore/QObject>
#include <QtCore/QPointer>

namespace java {
namespace lang {

class Thread {
public:
    virtual ~Thread() = default;
    virtual void run() = 0;
    void start()
    {
        if (qt_ && qt_->isRunning())
            return;
        auto* qt = QThread::create([this]() { run(); });
        qt_ = qt;
        QObject::connect(qt, &QThread::finished, qt, &QObject::deleteLater);
        qt->start();
    }
    void join()
    {
        if (qt_)
            qt_->wait();
    }
    bool isAlive() const { return qt_ && qt_->isRunning(); }
    static void sleep(int64_t ms) { QThread::msleep(static_cast<unsigned long>(ms < 0 ? 0 : ms)); }
private:
    QPointer<QThread> qt_;
};

class StringBuilder {
public:
    QString s;
    StringBuilder& append(const QString& x) { s += x; return *this; }
    StringBuilder& append(int32_t x) { s += QString::number(x); return *this; }
    StringBuilder& append(double x) { s += QString::number(x, 'g', 17); return *this; }
    StringBuilder& append(QChar x) { s += x; return *this; }
    StringBuilder& setLength(int32_t n) { s.truncate(n > 0 ? n : 0); return *this; }
    QString toString() const { return s; }
};
using StringBuffer = StringBuilder;

}

namespace net {
struct URI {
    QUrl url;
    static URI create(const QString& s)
    {
        URI u;
        u.url = QUrl(s);
        return u;
    }
};
}

}

inline void java::awt::Desktop::browse(const java::net::URI& u)
{
    java::awt::Desktop::browse(u.url);
}

using java::lang::String;
using java::lang::Object;
using java::lang::Math;
using java::lang::System;
using java::lang::Integer;
using java::lang::Long;
using java::lang::Double;
using java::lang::Boolean;
using java::lang::Character;
using java::lang::Number;
using java::math::BigInteger;
using java::Array;

#endif
