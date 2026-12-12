/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#include "java_util.h"
#include <QtCore/QCoreApplication>
#include <QtCore/QFile>
#include <QtCore/QTextStream>
#include <QtCore/QtGlobal>

namespace java {
namespace util {

static bool is_properties_space(QChar c)
{
    return c == QLatin1Char(' ') || c == QLatin1Char('\t') || c == QLatin1Char('\f');
}

static QString properties_unescape(const QString& s)
{
    QString out;
    out.reserve(s.size());
    for (int i = 0; i < s.size(); ++i)
    {
        QChar c = s[i];
        if (c != QLatin1Char('\\') || i + 1 >= s.size())
        {
            out += c;
            continue;
        }
        c = s[++i];
        if (c == QLatin1Char('n'))
            out += QLatin1Char('\n');
        else if (c == QLatin1Char('t'))
            out += QLatin1Char('\t');
        else if (c == QLatin1Char('r'))
            out += QLatin1Char('\r');
        else if (c == QLatin1Char('f'))
            out += QLatin1Char('\f');
        else if (c == QLatin1Char('u') && i + 4 < s.size())
        {
            bool ok = false;
            const ushort u = s.mid(i + 1, 4).toUShort(&ok, 16);
            if (ok)
            {
                out += QChar(u);
                i += 4;
            }
            else
                out += c;
        }
        else
            out += c;
    }
    return out;
}

// Same rules as java.util.Properties.load; tools/freeRouting2/translation_sources.py
// must split and unescape identically, otherwise the .qm lookups miss.
static void properties_entry(const QString& line, QMap<QString, QString>& map)
{
    const int n = line.size();
    int end = 0;
    while (end < n)
    {
        const QChar c = line[end];
        if (c == QLatin1Char('\\'))
        {
            end += 2;
            continue;
        }
        if (c == QLatin1Char('=') || c == QLatin1Char(':') || is_properties_space(c))
            break;
        ++end;
    }
    if (end > n)
        end = n;
    int v = end;
    while (v < n && is_properties_space(line[v]))
        ++v;
    if (v < n && (line[v] == QLatin1Char('=') || line[v] == QLatin1Char(':')))
    {
        ++v;
        while (v < n && is_properties_space(line[v]))
            ++v;
    }
    map.insert(properties_unescape(line.left(end)), properties_unescape(line.mid(v)));
}

static QMap<QString, QString> properties_load(QFile& f)
{
    QMap<QString, QString> map;
    QTextStream in(&f);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    in.setEncoding(QStringConverter::Utf8);
#else
    in.setCodec("UTF-8");
#endif
    QString logical;
    bool continued = false;
    while (!in.atEnd())
    {
        QString line = in.readLine();
        int start = 0;
        while (start < line.size() && is_properties_space(line[start]))
            ++start;
        line = line.mid(start);
        if (!continued && (line.isEmpty() || line.startsWith(QLatin1Char('#')) || line.startsWith(QLatin1Char('!'))))
            continue;
        int slashes = 0;
        while (slashes < line.size() && line[line.size() - 1 - slashes] == QLatin1Char('\\'))
            ++slashes;
        if (slashes % 2 == 1)
        {
            logical += line.left(line.size() - 1);
            continued = true;
            continue;
        }
        logical += line;
        properties_entry(logical, map);
        logical.clear();
        continued = false;
    }
    if (continued)
        properties_entry(logical, map);
    return map;
}

// The English bundle is the translation source; other languages come from
// translation/freeRouting_<lang>.qm (context = bundle base, disambiguation = key).
ResourceBundle ResourceBundle::getBundle(const QString& base, const Locale&)
{
    ResourceBundle b;
    QString path = QString(":/%1_en.properties").arg(QString(base).replace('.', '/'));
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        path = QString(":/%1.properties").arg(QString(base).replace('.', '/'));
        f.setFileName(path);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
            return b;
    }
    const QByteArray context = base.toUtf8();
    const QMap<QString, QString> source = properties_load(f);
    for (auto it = source.cbegin(); it != source.cend(); ++it)
    {
        if (it.value().isEmpty())
            b.map.insert(it.key(), it.value());
        else
            b.map.insert(it.key(), QCoreApplication::translate(context.constData(), it.value().toUtf8().constData(), it.key().toUtf8().constData()));
    }
    return b;
}

} // namespace util
} // namespace java
