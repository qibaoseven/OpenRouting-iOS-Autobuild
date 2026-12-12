/*
 * Copyright (C) 2026 Juergen Thies — MCP tools for the FreeRouting C++/Qt port (GPLv3)
 */
#pragma once

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QtCore/QString>

namespace mcp {

// Result of one tool call. ok=false is a JSON-RPC error; a failed tool
// is ok=true with isError set inside result.
struct ToolCall {
    bool ok = true;
    int errorCode = 0;
    QString errorMessage;
    QJsonObject result;

    static ToolCall protocolError(int code, const QString& message);
    static ToolCall toolResult(const QJsonObject& result);
};

// The registry knows neither stdio nor JSON-RPC.
void bindSession(bool guiVisible);
QJsonArray listTools();
ToolCall callTool(const QString& name, const QJsonObject& args);

// fr_autoroute runs on the router thread. startAutoroute returns ok=false
// or an isError result when it did not start, and an empty result when
// it did; poll autorouteRunning() and then collect autorouteResult().
bool isBackgroundTool(const QString& name);
bool answersWhileRouting(const QString& name);
ToolCall startAutoroute(const QJsonObject& args);
bool autorouteRunning();
void stopAutoroute();
ToolCall autorouteResult();

bool designWindowVisible();
QString instructions();
QString serverVersion();

}
