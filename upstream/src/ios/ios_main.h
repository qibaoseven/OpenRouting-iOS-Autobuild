#ifndef FR_IOS_MAIN_H
#define FR_IOS_MAIN_H

#ifdef FR_IOS

#include <QString>

// Routing entry, implemented in main.cpp. Must be called with a QApplication
// already alive; runs the same code path as the --autoroute command line.
int fr_ios_autoroute(const QString& dsn, const QString& ses_out);

namespace ios {

// Builds the one-screen UI (pick a .dsn, route it, get a .ses) and runs the
// event loop. There is no board editor on the iPad build.
int fr_ios_main(int argc, char** argv);

} // namespace ios

#endif // FR_IOS
#endif // FR_IOS_MAIN_H
