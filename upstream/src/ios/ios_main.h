#ifndef FR_IOS_MAIN_H
#define FR_IOS_MAIN_H

#ifdef FR_IOS

#include <QString>

#include <functional>

// Routing entry, implemented in main.cpp. Must be called with a QApplication
// already alive; runs the same code path as the --autoroute command line.
int fr_ios_autoroute(const QString& dsn, const QString& ses_out);

namespace ios {

// Opens the native document picker, imports the chosen file into dest_dir and
// calls back with the local copy (empty when cancelled). QFileDialog cannot be
// used here: its URLs are security scoped and read as zero bytes without an
// explicit startAccessingSecurityScopedResource().
void pick_dsn(const QString& dest_dir, const std::function<void(QString)>& done);

// Builds the one-screen UI (pick a .dsn, route it, get a .ses) and runs the
// event loop. There is no board editor on the iPad build.
int fr_ios_main(int argc, char** argv);

} // namespace ios

#endif // FR_IOS
#endif // FR_IOS_MAIN_H
