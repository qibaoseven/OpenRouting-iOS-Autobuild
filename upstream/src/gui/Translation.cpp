#include "gui/Translation.h"
#include <QtCore/QCoreApplication>
#include <QtCore/QFileInfo>
#include <QtCore/QLocale>
#include <QtCore/QSettings>
#include <QtCore/QTranslator>

namespace gui {

// Accepts the long names of the LayoutEditor setup dialog and the short file suffixes.
static QString short_language(const QString& lang)
{
    const QString l = lang.trimmed().toLower();
    if (l == QLatin1String("auto"))
        return short_language(QLocale::system().name().left(2));
    if (l == QLatin1String("de") || l == QLatin1String("deutsch") || l == QLatin1String("german"))
        return QStringLiteral("de");
    if (l == QLatin1String("ru") || l == QLatin1String("russian"))
        return QStringLiteral("ru");
    if (l == QLatin1String("ja") || l == QLatin1String("jp") || l == QLatin1String("japanese"))
        return QStringLiteral("ja");
    if (l == QLatin1String("fr") || l == QLatin1String("french") || l == QLatin1String("francaise"))
        return QStringLiteral("fr");
    if (l == QLatin1String("zh-cn") || l == QLatin1String("zh") || l == QLatin1String("cn") || l == QLatin1String("chinese"))
        return QStringLiteral("zh-CN");
    if (l == QLatin1String("it") || l == QLatin1String("italian"))
        return QStringLiteral("it");
    if (l == QLatin1String("es") || l == QLatin1String("spanish"))
        return QStringLiteral("es");
    return QStringLiteral("en");
}

QString translation_language(const QStringList& args)
{
    const int i = args.indexOf(QStringLiteral("-l"));
    if (i >= 0 && i + 1 < args.size() && !args[i + 1].startsWith(QLatin1Char('-')))
        return short_language(args[i + 1]);
    const QSettings s(QStringLiteral("juspertor"), QStringLiteral("layout"));
    return short_language(s.value(QStringLiteral("preferedLanguage"), QStringLiteral("en")).toString());
}

void install_translators(const QString& lang)
{
    if (lang == QLatin1String("en"))
        return;
    const QString app = QCoreApplication::applicationDirPath();
    QStringList dirs;
    dirs << app + QStringLiteral("/../translation") << app + QStringLiteral("/translation") << app;
#ifndef WINDOWS
    dirs << QStringLiteral("/opt/layout/translation");
#endif
    for (const QString& name : {QStringLiteral("freeRouting_"), QStringLiteral("qt_")})
    {
        for (const QString& dir : dirs)
        {
            const QString file = dir + QLatin1Char('/') + name + lang + QStringLiteral(".qm");
            if (!QFileInfo::exists(file))
                continue;
            auto* t = new QTranslator(QCoreApplication::instance());
            if (t->load(file))
            {
                QCoreApplication::installTranslator(t);
                break;
            }
            delete t;
        }
    }
}

} // namespace gui
