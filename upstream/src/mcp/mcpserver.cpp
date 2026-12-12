/*
 * Copyright (C) 2026 Juergen Thies — MCP stdio server for the FreeRouting C++/Qt port (GPLv3)
 */
#include "mcp/mcpserver.h"

#include "mcp/mcpstdio.h"
#include "mcp/mcptools.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QEvent>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPointer>
#include <QtCore/QTimer>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

namespace mcp {

namespace {

const char* kModernProtocol = "2026-07-28";
const char* kLegacyPreferred = "2025-06-18";
const QString kVersionKey = QStringLiteral("io.modelcontextprotocol/protocolVersion");
const QString kCapsKey = QStringLiteral("io.modelcontextprotocol/clientCapabilities");
const QString kServerKey = QStringLiteral("io.modelcontextprotocol/serverInfo");

bool isLegacyProtocol(const QString& requested)
{
    return requested == QLatin1String("2025-06-18")
        || requested == QLatin1String("2025-03-26")
        || requested == QLatin1String("2024-11-05");
}

QJsonObject serverInfoObject()
{
    QJsonObject info;
    info.insert(QStringLiteral("name"), QStringLiteral("freerouting"));
    info.insert(QStringLiteral("version"), serverVersion());
    return info;
}

QJsonObject capabilitiesObject()
{
    QJsonObject toolsCap;
    toolsCap.insert(QStringLiteral("listChanged"), false);
    QJsonObject capabilities;
    capabilities.insert(QStringLiteral("tools"), toolsCap);
    return capabilities;
}

// Without --mcpgui no window may reach the screen, including the
// sub-windows that gui_defaults.par opens. Polish comes before the
// first show of a top-level widget.
class hiddenWindows : public QObject {
public:
    using QObject::QObject;
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::Polish) {
            QWidget* w = qobject_cast<QWidget*>(watched);
            if (w != nullptr && w->isWindow())
                w->setAttribute(Qt::WA_DontShowOnScreen, true);
        }
        return false;
    }
};

class dispatcher : public QObject {
public:
    explicit dispatcher(bool guiVisible);
    ~dispatcher() override;

    void onLine(const QByteArray& line);
    void onLineTooLong();
    void onClosed();
    void prepareQuit();

private:
    enum ResultShape { ShapePlain, ShapeModern, ShapeCached };

    void dispatch(const QJsonObject& message);
    void writeMessage(const QJsonObject& message);
    void writeError(const QJsonValue& id, int code, const QString& message,
                    const QJsonObject& data = QJsonObject());
    void writeResult(const QJsonValue& id, const QJsonObject& result, ResultShape shape = ShapePlain);
    void sendCall(const QJsonValue& id, const ToolCall& call, ResultShape shape);
    bool acceptModern(const QJsonValue& id, const QJsonObject& params);
    void respond(const QJsonValue& id, const QString& method, const QJsonObject& params, ResultShape shape);
    void startBackground(const QJsonValue& id, const QJsonObject& args, ResultShape shape);
    void pollBackground();
    void pump();
    void cancel(const QJsonValue& id);
    void shutdownFromStdin();

    bool guiVisible;
    bool clientReady = false;
    bool sessionModern = false;
    bool busy = false;
    bool stdinClosed = false;
    bool hardExitArmed = false;
    stdioReader* reader = nullptr;
    QTimer* poll = nullptr;
    QJsonValue activeId;
    ResultShape activeShape = ShapePlain;
    QList<QJsonObject> pending;
};

dispatcher::dispatcher(bool guiVisible_)
    : QObject(QCoreApplication::instance()), guiVisible(guiVisible_)
{
    poll = new QTimer(this);
    poll->setInterval(100);
    QObject::connect(poll, &QTimer::timeout, this, [this]() { pollBackground(); });

    QPointer<dispatcher> self(this);
    reader = new stdioReader();
    reader->onLine = [self](const QByteArray& line) {
        QMetaObject::invokeMethod(QCoreApplication::instance(), [self, line]() {
            if (self)
                self->onLine(line);
        }, Qt::QueuedConnection);
    };
    reader->onLineTooLong = [self]() {
        QMetaObject::invokeMethod(QCoreApplication::instance(), [self]() {
            if (self)
                self->onLineTooLong();
        }, Qt::QueuedConnection);
    };
    reader->onClosed = [self]() {
        QMetaObject::invokeMethod(QCoreApplication::instance(), [self]() {
            if (self)
                self->onClosed();
        }, Qt::QueuedConnection);
    };
    QObject::connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit,
                     this, [this]() { prepareQuit(); }, Qt::DirectConnection);
    reader->start();
}

dispatcher::~dispatcher()
{
    prepareQuit();
    delete reader;
}

void dispatcher::prepareQuit()
{
    stopAutoroute();
    if (reader != nullptr)
        reader->stop();
}

void dispatcher::writeMessage(const QJsonObject& message)
{
    writeRaw(QJsonDocument(message).toJson(QJsonDocument::Compact));
}

void dispatcher::writeError(const QJsonValue& id, int code, const QString& message, const QJsonObject& data)
{
    QJsonObject error;
    error.insert(QStringLiteral("code"), code);
    error.insert(QStringLiteral("message"), message);
    if (!data.isEmpty())
        error.insert(QStringLiteral("data"), data);
    QJsonObject msg;
    msg.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
    msg.insert(QStringLiteral("id"), id);
    msg.insert(QStringLiteral("error"), error);
    writeMessage(msg);
}

void dispatcher::writeResult(const QJsonValue& id, const QJsonObject& result, ResultShape shape)
{
    QJsonObject body = result;
    if (shape != ShapePlain) {
        body.insert(QStringLiteral("resultType"), QStringLiteral("complete"));
        QJsonObject meta = body.value(QStringLiteral("_meta")).toObject();
        meta.insert(kServerKey, serverInfoObject());
        body.insert(QStringLiteral("_meta"), meta);
        if (shape == ShapeCached) {
            body.insert(QStringLiteral("ttlMs"), 3600000);
            body.insert(QStringLiteral("cacheScope"), QStringLiteral("public"));
        }
    }
    QJsonObject msg;
    msg.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
    msg.insert(QStringLiteral("id"), id);
    msg.insert(QStringLiteral("result"), body);
    writeMessage(msg);
}

void dispatcher::sendCall(const QJsonValue& id, const ToolCall& call, ResultShape shape)
{
    if (!call.ok)
        writeError(id, call.errorCode != 0 ? call.errorCode : -32603, call.errorMessage);
    else
        writeResult(id, call.result, shape);
}

void dispatcher::onLineTooLong()
{
    writeError(QJsonValue(QJsonValue::Null), -32700, QStringLiteral("message exceeds 64MiB"));
}

void dispatcher::onLine(const QByteArray& line)
{
    const QByteArray trimmed = line.trimmed();
    if (trimmed.isEmpty())
        return;
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(trimmed, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        writeError(QJsonValue(QJsonValue::Null), -32700, QStringLiteral("Parse error"));
        return;
    }
    const QJsonObject message = doc.object();
    if (message.contains(QStringLiteral("jsonrpc"))
            && message.value(QStringLiteral("jsonrpc")).toString() != QLatin1String("2.0")) {
        writeError(message.value(QStringLiteral("id")), -32600, QStringLiteral("Invalid Request"));
        return;
    }
    if (!message.value(QStringLiteral("method")).isString()) {
        writeError(message.contains(QStringLiteral("id")) ? message.value(QStringLiteral("id"))
                                                          : QJsonValue(QJsonValue::Null),
                   -32600, QStringLiteral("Invalid Request"));
        return;
    }
    const QString method = message.value(QStringLiteral("method")).toString();
    bool immediate = method == QLatin1String("ping") || method == QLatin1String("notifications/cancelled");
    if (method == QLatin1String("tools/call")) {
        const QString name = message.value(QStringLiteral("params")).toObject()
                                 .value(QStringLiteral("name")).toString();
        immediate = answersWhileRouting(name);
    }
    if (busy && !immediate) {
        if (pending.size() >= 64) {
            if (message.contains(QStringLiteral("id")))
                writeError(message.value(QStringLiteral("id")), -32603, QStringLiteral("too many queued requests"));
            return;
        }
        pending.append(message);
        return;
    }
    dispatch(message);
}

void dispatcher::pump()
{
    while (!pending.isEmpty() && !busy && !stdinClosed)
        dispatch(pending.takeFirst());
}

void dispatcher::cancel(const QJsonValue& id)
{
    if (busy && activeId == id) {
        stopAutoroute();
        return;
    }
    for (int i = 0; i < pending.size(); ++i) {
        if (pending.at(i).contains(QStringLiteral("id"))
                && pending.at(i).value(QStringLiteral("id")) == id) {
            const QJsonValue queuedId = pending.at(i).value(QStringLiteral("id"));
            pending.removeAt(i);
            writeError(queuedId, -32800, QStringLiteral("Request cancelled"));
            return;
        }
    }
}

void dispatcher::startBackground(const QJsonValue& id, const QJsonObject& args, ResultShape shape)
{
    const ToolCall started = startAutoroute(args);
    if (!started.ok || !started.result.isEmpty()) {
        sendCall(id, started, shape);
        return;
    }
    activeId = id;
    activeShape = shape;
    busy = true;
    poll->start();
}

void dispatcher::pollBackground()
{
    if (autorouteRunning())
        return;
    poll->stop();
    busy = false;
    sendCall(activeId, autorouteResult(), activeShape);
    if (stdinClosed)
        shutdownFromStdin();
    else
        pump();
}

void dispatcher::onClosed()
{
    stdinClosed = true;
    stopAutoroute();
    if (busy)
        return;
    shutdownFromStdin();
}

void dispatcher::shutdownFromStdin()
{
    prepareQuit();
    // With --mcpgui the window stays for the user. Without a design window
    // nothing is left to show, so the process ends as in hidden mode.
    if (guiVisible && designWindowVisible())
        return;
    if (!hardExitArmed) {
        hardExitArmed = true;
        std::thread([]() {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            std::_Exit(0);
        }).detach();
    }
    QCoreApplication::exit(0);
}

bool dispatcher::acceptModern(const QJsonValue& id, const QJsonObject& params)
{
    const QJsonValue metaVal = params.value(QStringLiteral("_meta"));
    if (!metaVal.isObject()) {
        writeError(id, -32602, kVersionKey + QStringLiteral(" is required"));
        return false;
    }
    const QJsonObject meta = metaVal.toObject();
    const QJsonValue version = meta.value(kVersionKey);
    if (!version.isString()) {
        writeError(id, -32602, kVersionKey + QStringLiteral(" is required"));
        return false;
    }
    if (version.toString() != QLatin1String(kModernProtocol)) {
        QJsonObject data;
        data.insert(QStringLiteral("supported"), QJsonArray() << QString::fromLatin1(kModernProtocol));
        data.insert(QStringLiteral("requested"), version.toString());
        writeError(id, -32022, QStringLiteral("Unsupported protocol version"), data);
        return false;
    }
    if (!meta.value(kCapsKey).isObject()) {
        writeError(id, -32602, kCapsKey + QStringLiteral(" is required"));
        return false;
    }
    return true;
}

void dispatcher::respond(const QJsonValue& id, const QString& method, const QJsonObject& params, ResultShape shape)
{
    const ResultShape cached = shape == ShapePlain ? ShapePlain : ShapeCached;
    if (method == QLatin1String("ping")) {
        writeResult(id, QJsonObject(), shape);
        return;
    }
    if (method == QLatin1String("server/discover")) {
        QJsonObject result;
        result.insert(QStringLiteral("supportedVersions"), QJsonArray() << QString::fromLatin1(kModernProtocol));
        result.insert(QStringLiteral("capabilities"), capabilitiesObject());
        result.insert(QStringLiteral("instructions"), instructions());
        writeResult(id, result, ShapeCached);
        return;
    }
    if (method == QLatin1String("tools/list")) {
        QJsonObject result;
        result.insert(QStringLiteral("tools"), listTools());
        writeResult(id, result, cached);
        return;
    }
    if (method == QLatin1String("tools/call")) {
        if (!params.value(QStringLiteral("name")).isString()) {
            writeError(id, -32602, QStringLiteral("tool name must be a string"));
            return;
        }
        const QString name = params.value(QStringLiteral("name")).toString();
        QJsonObject args;
        if (params.contains(QStringLiteral("arguments"))) {
            if (!params.value(QStringLiteral("arguments")).isObject()) {
                writeError(id, -32602, QStringLiteral("arguments must be an object"));
                return;
            }
            args = params.value(QStringLiteral("arguments")).toObject();
        }
        if (isBackgroundTool(name)) {
            startBackground(id, args, shape);
            return;
        }
        sendCall(id, callTool(name, args), shape);
        return;
    }
    writeError(id, -32601, QStringLiteral("Method not found"));
}

void dispatcher::dispatch(const QJsonObject& message)
{
    const QString method = message.value(QStringLiteral("method")).toString();
    const bool isRequest = message.contains(QStringLiteral("id"));
    const QJsonValue id = message.value(QStringLiteral("id"));
    const QJsonObject params = message.value(QStringLiteral("params")).toObject();

    if (method == QLatin1String("notifications/cancelled")) {
        cancel(params.value(QStringLiteral("requestId")));
        return;
    }
    if (method == QLatin1String("notifications/initialized") || !isRequest)
        return;

    const QJsonValue metaVal = params.value(QStringLiteral("_meta"));
    const bool hasVersion = metaVal.isObject() && metaVal.toObject().contains(kVersionKey);

    if (method == QLatin1String("initialize")) {
        if (clientReady) {
            writeError(id, -32600, QStringLiteral("already initialized"));
            return;
        }
        const QString requested = params.value(QStringLiteral("protocolVersion")).toString();
        const bool modern = requested == QLatin1String(kModernProtocol);
        const QString protocol = modern || isLegacyProtocol(requested)
            ? requested : QString::fromLatin1(kLegacyPreferred);
        QJsonObject result;
        result.insert(QStringLiteral("protocolVersion"), protocol);
        result.insert(QStringLiteral("capabilities"), capabilitiesObject());
        result.insert(QStringLiteral("serverInfo"), serverInfoObject());
        result.insert(QStringLiteral("instructions"), instructions());
        sessionModern = modern;
        clientReady = true;
        writeResult(id, result);
        return;
    }
    if (hasVersion || method == QLatin1String("server/discover")) {
        if (!acceptModern(id, params))
            return;
        respond(id, method, params, ShapeModern);
        return;
    }
    if (!clientReady) {
        writeError(id, -32002, QStringLiteral("Server not initialized"));
        return;
    }
    respond(id, method, params, sessionModern ? ShapeModern : ShapePlain);
}

} // namespace

void server::start(bool guiVisible, const QString& design, const QString& angle)
{
    if (!guiVisible) {
        qApp->setQuitOnLastWindowClosed(false);
        qApp->installEventFilter(new hiddenWindows(qApp));
    }
    bindSession(guiVisible);
    if (!design.isEmpty()) {
        QJsonObject args;
        args.insert(QStringLiteral("path"), design);
        if (!angle.isEmpty())
            args.insert(QStringLiteral("angle"), angle);
        const ToolCall opened = callTool(QStringLiteral("fr_open_design"), args);
        if (!opened.ok || opened.result.value(QStringLiteral("isError")).toBool())
            fprintf(stderr, "freeRouting --mcp: cannot open %s\n", design.toLocal8Bit().constData());
    }
    new dispatcher(guiVisible);
    fprintf(stderr, "freeRouting --mcp: stdio server ready (%s, protocol %s)\n",
            guiVisible ? "window visible" : "window hidden", kModernProtocol);
    fflush(stderr);
}

}
