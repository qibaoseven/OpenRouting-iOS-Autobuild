#include "gui/WindowAbout.h"
#include "gui/fr_package.h"

namespace gui {
WindowAbout::WindowAbout(java::util::Locale p_locale)
{
    auto resources = bundle("gui.resources.WindowAbout", p_locale);
    setTitle(resources.getString(QStringLiteral("title")));
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 12, 16, 12);
    auto add_lab = [&](const QString& t) {
        auto* lab = new QLabel(t);
        lab->setWordWrap(true);
        lay->addWidget(lab);
    };
    add_lab(resources.getString(QStringLiteral("description")));
    add_lab(resources.getString(QStringLiteral("version")) + QLatin1Char(' ') + MainApplication::VERSION_NUMBER_STRING);
    add_lab(resources.getString(QStringLiteral("LayoutEditorBuild")));
    add_lab(resources.getString(QStringLiteral("based")));
    add_lab(resources.getString(QStringLiteral("ported")));
    add_lab(resources.getString(QStringLiteral("warranty")));
    pack();
}
}
