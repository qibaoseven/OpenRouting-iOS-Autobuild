/*
 * Copyright (C) 2026 Juergen Thies — MCP stdio server for the FreeRouting C++/Qt port (GPLv3)
 */
#pragma once

#include <QtCore/QString>

namespace mcp {

// JSON-RPC / MCP lifecycle on the GUI thread. main() calls start only
// when --mcp was on the command line. A non-empty design is opened first.
class server {
public:
    static void start(bool guiVisible, const QString& design, const QString& angle);
};

}
