#pragma once

#include <QtCore/QString>
#include <QtCore/QStringList>

namespace gui {

// "-l <lang>" wins; otherwise LayoutEditor's preferedLanguage. Settings are never written.
QString translation_language(const QStringList& args);
void install_translators(const QString& lang);

} // namespace gui
