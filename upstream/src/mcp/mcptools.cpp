/*
 * Copyright (C) 2026 Juergen Thies — MCP tools for the FreeRouting C++/Qt port (GPLv3)
 */
#include "mcp/mcptools.h"

#include "jcompat/jcompat.h"
#include "jcompat/java_util.h"
#include "board/AngleRestriction.h"
#include "board/BoardOutline.h"
#include "board/ClearanceViolation.h"
#include "board/ComponentObstacleArea.h"
#include "board/ComponentOutline.h"
#include "board/ConductionArea.h"
#include "board/CoordinateTransform.h"
#include "board/Item.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/ObstacleArea.h"
#include "board/Pin.h"
#include "board/PolylineTrace.h"
#include "board/RoutingBoard.h"
#include "board/TestLevel.h"
#include "board/Unit.h"
#include "board/Via.h"
#include "board/ViaObstacleArea.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntPoint.h"
#include "gui/BoardFrame.h"
#include "gui/BoardPanel.h"
#include "gui/DesignFile.h"
#include "gui/MainApplication.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/BoardHandling.h"
#include "interactive/InteractiveActionThread.h"
#include "interactive/RatsNest.h"
#include "interactive/Settings.h"
#include "rules/BoardRules.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "rules/NetClasses.h"
#include "rules/Nets.h"

#include <QtCore/QBuffer>
#include <QtCore/QCoreApplication>
#include <QtCore/QDir>
#include <QtCore/QElapsedTimer>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonDocument>
#include <QtCore/QPointer>
#include <QtGui/QGuiApplication>
#include <QtGui/QPixmap>
#include <QtWidgets/QScrollArea>

#include <vector>

namespace mcp {

ToolCall ToolCall::protocolError(int code, const QString& message)
{
    ToolCall c;
    c.ok = false;
    c.errorCode = code;
    c.errorMessage = message;
    return c;
}

ToolCall ToolCall::toolResult(const QJsonObject& result)
{
    ToolCall c;
    c.result = result;
    return c;
}

namespace {

struct Session {
    bool guiVisible = false;
    QPointer<gui::BoardFrame> frame;
    QString designPath;
    interactive::InteractiveActionThread* routeThread = nullptr;
    QElapsedTimer routeTimer;
    bool routeStopRequested = false;
    int32_t incompletesBefore = 0;
};

Session& session()
{
    static Session s;
    return s;
}

interactive::BoardHandling* handling()
{
    Session& s = session();
    if (s.frame.isNull() || s.frame->board_panel == nullptr)
        return nullptr;
    interactive::BoardHandling* h = s.frame->board_panel->board_handling;
    if (h == nullptr || h->get_routing_board() == nullptr)
        return nullptr;
    return h;
}

QJsonObject textContent(const QString& text)
{
    QJsonObject c;
    c.insert(QStringLiteral("type"), QStringLiteral("text"));
    c.insert(QStringLiteral("text"), text);
    return c;
}

ToolCall asText(const QJsonObject& body, bool isError = false)
{
    QJsonArray content;
    content.append(textContent(QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Indented))));
    QJsonObject result;
    result.insert(QStringLiteral("content"), content);
    result.insert(QStringLiteral("isError"), isError);
    if (!isError)
        result.insert(QStringLiteral("structuredContent"), body);
    return ToolCall::toolResult(result);
}

ToolCall fail(const QString& message)
{
    QJsonObject body;
    body.insert(QStringLiteral("error"), message);
    return asText(body, true);
}

QJsonObject prop(const char* type, const char* description)
{
    QJsonObject p;
    p.insert(QStringLiteral("type"), QString::fromLatin1(type));
    p.insert(QStringLiteral("description"), QString::fromUtf8(description));
    return p;
}

QJsonObject tool(const char* name, const char* description, const QJsonObject& properties,
                 const QStringList& required = QStringList(), bool readOnly = false)
{
    QJsonObject schema;
    schema.insert(QStringLiteral("type"), QStringLiteral("object"));
    schema.insert(QStringLiteral("properties"), properties);
    if (!required.isEmpty())
        schema.insert(QStringLiteral("required"), QJsonArray::fromStringList(required));
    QJsonObject annotations;
    annotations.insert(QStringLiteral("readOnlyHint"), readOnly);
    QJsonObject t;
    t.insert(QStringLiteral("name"), QString::fromLatin1(name));
    t.insert(QStringLiteral("description"), QString::fromUtf8(description));
    t.insert(QStringLiteral("inputSchema"), schema);
    t.insert(QStringLiteral("annotations"), annotations);
    return t;
}

bool parseAngle(const QString& text, board::AngleRestriction** out)
{
    if (text == QLatin1String("90"))
        *out = board::AngleRestriction::NINETY_DEGREE;
    else if (text == QLatin1String("45"))
        *out = board::AngleRestriction::FORTYFIVE_DEGREE;
    else if (text == QLatin1String("any"))
        *out = board::AngleRestriction::NONE;
    else
        return false;
    return true;
}

QString angleName(board::AngleRestriction* a)
{
    if (a == board::AngleRestriction::NINETY_DEGREE)
        return QStringLiteral("90");
    if (a == board::AngleRestriction::FORTYFIVE_DEGREE)
        return QStringLiteral("45");
    return QStringLiteral("any");
}

QString itemKind(board::Item* it)
{
    if (dynamic_cast<board::Pin*>(it))
        return QStringLiteral("pin");
    if (dynamic_cast<board::Via*>(it))
        return QStringLiteral("via");
    if (dynamic_cast<board::PolylineTrace*>(it))
        return QStringLiteral("trace");
    if (dynamic_cast<board::BoardOutline*>(it))
        return QStringLiteral("board_outline");
    if (dynamic_cast<board::ComponentOutline*>(it))
        return QStringLiteral("component_outline");
    if (dynamic_cast<board::ConductionArea*>(it))
        return QStringLiteral("conduction_area");
    if (dynamic_cast<board::ViaObstacleArea*>(it))
        return QStringLiteral("via_keepout");
    if (dynamic_cast<board::ComponentObstacleArea*>(it))
        return QStringLiteral("component_keepout");
    if (dynamic_cast<board::ObstacleArea*>(it))
        return QStringLiteral("keepout");
    return QStringLiteral("item");
}

std::vector<board::Item*> boardItems(board::RoutingBoard* board)
{
    std::vector<board::Item*> out;
    auto* items = board->get_items();
    if (items == nullptr)
        return out;
    auto* it = items->iterator();
    while (it != nullptr && it->hasNext()) {
        board::Item* item = it->next();
        if (item != nullptr)
            out.push_back(item);
    }
    delete it;
    delete items;
    std::sort(out.begin(), out.end(), [](board::Item* a, board::Item* b) {
        return a->get_id_no() < b->get_id_no();
    });
    return out;
}

int32_t clearanceViolations(const std::vector<board::Item*>& items)
{
    int32_t cv = 0;
    for (board::Item* item : items) {
        auto* vs = item->clearance_violations();
        if (vs != nullptr)
            cv += vs->size();
        delete vs;
    }
    return cv;
}

double toUser(interactive::BoardHandling* h, double value)
{
    return h->coordinate_transform != nullptr ? h->coordinate_transform->board_to_user(value) : value;
}

QJsonArray boxJson(interactive::BoardHandling* h, geometry::planar::IntBox* bb)
{
    QJsonArray a;
    if (bb == nullptr || bb->ll == nullptr || bb->ur == nullptr)
        return a;
    a.append(toUser(h, bb->ll->x));
    a.append(toUser(h, bb->ll->y));
    a.append(toUser(h, bb->ur->x));
    a.append(toUser(h, bb->ur->y));
    return a;
}

QString netName(board::RoutingBoard* board, int32_t no)
{
    if (board->rules == nullptr || board->rules->nets == nullptr)
        return QString();
    rules::Net* net = board->rules->nets->get(no);
    return net != nullptr ? net->name : QString();
}

int32_t incompletes(interactive::BoardHandling* h)
{
    interactive::RatsNest* rn = h->get_ratsnest();
    return rn != nullptr ? rn->incomplete_count() : 0;
}

QJsonObject summaryJson(interactive::BoardHandling* h)
{
    Session& s = session();
    board::RoutingBoard* board = h->get_routing_board();
    const std::vector<board::Item*> items = boardItems(board);

    QJsonObject counts;
    for (board::Item* item : items) {
        const QString kind = itemKind(item);
        counts.insert(kind, counts.value(kind).toInt() + 1);
    }
    QJsonArray layers;
    if (board->layer_structure != nullptr) {
        for (int32_t i = 0; i < board->layer_structure->arr.length; ++i) {
            board::Layer* l = board->layer_structure->arr[i];
            if (l == nullptr)
                continue;
            QJsonObject lo;
            lo.insert(QStringLiteral("name"), l->name);
            lo.insert(QStringLiteral("signal"), l->is_signal);
            layers.append(lo);
        }
    }
    QJsonArray classes;
    if (board->rules != nullptr && board->rules->net_classes != nullptr) {
        for (int32_t ci = 0; ci < board->rules->net_classes->count(); ++ci) {
            rules::NetClass* nc = board->rules->net_classes->get(ci);
            if (nc == nullptr)
                continue;
            QJsonObject co;
            co.insert(QStringLiteral("name"), nc->get_name());
            co.insert(QStringLiteral("trace_width"), toUser(h, nc->get_trace_half_width(0) * 2.0));
            classes.append(co);
        }
    }
    int32_t netCount = 0;
    if (board->rules != nullptr && board->rules->nets != nullptr && board->rules->nets->net_arr != nullptr)
        netCount = board->rules->nets->net_arr->size();

    QJsonObject body;
    body.insert(QStringLiteral("design"), s.designPath);
    if (h->coordinate_transform != nullptr && h->coordinate_transform->user_unit != nullptr)
        body.insert(QStringLiteral("unit"), h->coordinate_transform->user_unit->toString());
    body.insert(QStringLiteral("bbox"), boxJson(h, board->get_bounding_box()));
    body.insert(QStringLiteral("layer_count"), board->get_layer_count());
    body.insert(QStringLiteral("layers"), layers);
    body.insert(QStringLiteral("net_count"), netCount);
    body.insert(QStringLiteral("net_classes"), classes);
    body.insert(QStringLiteral("item_count"), static_cast<int>(items.size()));
    body.insert(QStringLiteral("items_by_type"), counts);
    body.insert(QStringLiteral("incompletes"), incompletes(h));
    body.insert(QStringLiteral("clearance_violations"), clearanceViolations(items));
    if (board->rules != nullptr)
        body.insert(QStringLiteral("angle"), angleName(board->rules->get_trace_angle_restriction()));
    if (h->settings != nullptr && h->settings->autoroute_settings != nullptr)
        body.insert(QStringLiteral("postroute"), h->settings->autoroute_settings->get_with_postroute());
    return body;
}

void closeFrame()
{
    Session& s = session();
    if (s.frame.isNull())
        return;
    gui::BoardFrame* f = s.frame.data();
    s.frame = nullptr;
    s.designPath.clear();
    f->addWindowListener(std::function<void()>());
    f->dispose();
    f->deleteLater();
}

ToolCall sessionInfo()
{
    Session& s = session();
    QJsonObject body;
    body.insert(QStringLiteral("server"), QStringLiteral("freerouting"));
    body.insert(QStringLiteral("version"), serverVersion());
    body.insert(QStringLiteral("window"), s.guiVisible ? QStringLiteral("visible") : QStringLiteral("hidden"));
    body.insert(QStringLiteral("platform"), QGuiApplication::platformName());
    body.insert(QStringLiteral("design"), handling() != nullptr ? QJsonValue(s.designPath) : QJsonValue());
    const bool running = autorouteRunning();
    body.insert(QStringLiteral("autorouting"), running);
    if (running)
        body.insert(QStringLiteral("autoroute_seconds"), s.routeTimer.elapsed() / 1000.0);
    return asText(body);
}

ToolCall openDesign(const QJsonObject& args)
{
    Session& s = session();
    const QString path = args.value(QStringLiteral("path")).toString();
    if (path.isEmpty())
        return ToolCall::protocolError(-32602, QStringLiteral("path is required"));
    board::AngleRestriction* angle = nullptr;
    if (args.contains(QStringLiteral("angle"))
            && !parseAngle(args.value(QStringLiteral("angle")).toString(), &angle))
        return ToolCall::protocolError(-32602, QStringLiteral("angle must be 90, 45 or any"));
    QFileInfo fi(path);
    if (!fi.isFile())
        return fail(QStringLiteral("file not found: ") + path);
    const QString abs = fi.absoluteFilePath();
    gui::DesignFile* df = gui::DesignFile::get_instance(abs);
    if (df == nullptr)
        return fail(QStringLiteral("cannot open ") + abs);

    closeFrame();
    gui::BoardFrame* frame = gui::MainApplication::createBoardFrame(
        df, false, false, java::util::Locale::getDefault(), false);
    if (frame == nullptr || frame->board_panel == nullptr
            || frame->board_panel->board_handling == nullptr
            || frame->board_panel->board_handling->get_routing_board() == nullptr)
        return fail(QStringLiteral("design could not be read: ") + abs);
    // A hidden frame that stays "visible" repaints on every router step
    // and holds the board lock while it paints. fr_screenshot shows it
    // for the grab only.
    if (!s.guiVisible)
        frame->hide();
    if (angle != nullptr) {
        frame->board_panel->board_handling->set_current_snap_angle(angle);
        frame->refresh_windows();
    }
    frame->addWindowListener([]() {
        session().frame = nullptr;
        session().designPath.clear();
    });
    s.frame = frame;
    s.designPath = abs;
    return asText(summaryJson(frame->board_panel->board_handling));
}

ToolCall closeDesign()
{
    const bool had = handling() != nullptr;
    closeFrame();
    QJsonObject body;
    body.insert(QStringLiteral("closed"), had);
    return asText(body);
}

ToolCall boardSummary()
{
    interactive::BoardHandling* h = handling();
    if (h == nullptr)
        return fail(QStringLiteral("no design open; call fr_open_design first"));
    return asText(summaryJson(h));
}

ToolCall boardItems(const QJsonObject& args)
{
    interactive::BoardHandling* h = handling();
    if (h == nullptr)
        return fail(QStringLiteral("no design open; call fr_open_design first"));
    board::RoutingBoard* board = h->get_routing_board();
    const QString type = args.value(QStringLiteral("type")).toString();
    const QString net = args.value(QStringLiteral("net")).toString();
    const int offset = qMax(0, args.value(QStringLiteral("offset")).toInt(0));
    const int limit = qBound(1, args.value(QStringLiteral("limit")).toInt(200), 5000);

    QJsonArray list;
    int matched = 0;
    for (board::Item* item : boardItems(board)) {
        const QString kind = itemKind(item);
        if (!type.isEmpty() && kind != type)
            continue;
        QJsonArray nets;
        bool netHit = net.isEmpty();
        for (int32_t n = 0; n < item->net_count(); ++n) {
            const QString name = netName(board, item->get_net_no(n));
            nets.append(name);
            if (name == net)
                netHit = true;
        }
        if (!netHit)
            continue;
        ++matched;
        if (matched <= offset || list.size() >= limit)
            continue;
        QJsonObject o;
        o.insert(QStringLiteral("id"), item->get_id_no());
        o.insert(QStringLiteral("type"), kind);
        o.insert(QStringLiteral("nets"), nets);
        if (board->layer_structure != nullptr) {
            const int32_t first = item->first_layer();
            const int32_t last = item->last_layer();
            if (first >= 0 && last < board->layer_structure->arr.length) {
                QJsonArray ls;
                for (int32_t l = first; l <= last; ++l)
                    ls.append(board->layer_structure->arr[l]->name);
                o.insert(QStringLiteral("layers"), ls);
            }
        }
        o.insert(QStringLiteral("bbox"), boxJson(h, item->bounding_box()));
        o.insert(QStringLiteral("fixed"), item->is_user_fixed());
        list.append(o);
    }
    QJsonObject body;
    body.insert(QStringLiteral("total"), matched);
    body.insert(QStringLiteral("offset"), offset);
    body.insert(QStringLiteral("items"), list);
    return asText(body);
}

ToolCall writeSes(const QJsonObject& args)
{
    Session& s = session();
    interactive::BoardHandling* h = handling();
    if (h == nullptr)
        return fail(QStringLiteral("no design open; call fr_open_design first"));
    QString out = args.value(QStringLiteral("path")).toString();
    if (out.isEmpty()) {
        QFileInfo fi(s.designPath);
        out = fi.dir().filePath(fi.completeBaseName() + QStringLiteral(".ses"));
    }
    out = QFileInfo(out).absoluteFilePath();
    java::io::FileOutputStream* stream = nullptr;
    try {
        stream = new java::io::FileOutputStream(out);
    } catch (const java::io::IOException&) {
        return fail(QStringLiteral("cannot write ") + out);
    } catch (java::io::IOException*) {
        return fail(QStringLiteral("cannot write ") + out);
    }
    const bool ok = h->export_specctra_session_file(QFileInfo(s.designPath).fileName(), stream);
    stream->close();
    delete stream;
    if (!ok)
        return fail(QStringLiteral("session export failed"));
    QJsonObject body;
    body.insert(QStringLiteral("path"), out);
    body.insert(QStringLiteral("bytes"), static_cast<double>(QFileInfo(out).size()));
    return asText(body);
}

ToolCall screenshot(const QJsonObject& args)
{
    Session& s = session();
    if (handling() == nullptr)
        return fail(QStringLiteral("no design open; call fr_open_design first"));
    gui::BoardFrame* frame = s.frame.data();
    if (!s.guiVisible && (args.contains(QStringLiteral("width")) || args.contains(QStringLiteral("height")))) {
        const int w = args.value(QStringLiteral("width")).toInt(frame->width());
        const int h = args.value(QStringLiteral("height")).toInt(frame->height());
        if (w < 64 || h < 64 || w > 4096 || h > 4096)
            return ToolCall::protocolError(-32602, QStringLiteral("width and height must be from 64 to 4096"));
        frame->resize(w, h);
    }
    if (!s.guiVisible)
        frame->show();
    QCoreApplication::processEvents();
    if (args.value(QStringLiteral("fit")).toBool(false) && !autorouteRunning())
        frame->zoom_all();
    QCoreApplication::processEvents();
    QWidget* view = frame->scroll_pane != nullptr ? frame->scroll_pane->viewport() : frame->board_panel;
    const QPixmap pm = view->grab();
    if (!s.guiVisible)
        frame->hide();
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    pm.save(&buffer, "PNG");
    if (bytes.isEmpty())
        return fail(QStringLiteral("screenshot was empty"));

    QJsonObject body;
    body.insert(QStringLiteral("width"), pm.width());
    body.insert(QStringLiteral("height"), pm.height());
    body.insert(QStringLiteral("design"), s.designPath);
    QJsonObject image;
    image.insert(QStringLiteral("type"), QStringLiteral("image"));
    image.insert(QStringLiteral("mimeType"), QStringLiteral("image/png"));
    image.insert(QStringLiteral("data"), QString::fromLatin1(bytes.toBase64()));
    QJsonArray content;
    content.append(textContent(QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Indented))));
    content.append(image);
    QJsonObject result;
    result.insert(QStringLiteral("content"), content);
    result.insert(QStringLiteral("structuredContent"), body);
    result.insert(QStringLiteral("isError"), false);
    return ToolCall::toolResult(result);
}

ToolCall stopTool()
{
    const bool running = autorouteRunning();
    if (running)
        stopAutoroute();
    QJsonObject body;
    body.insert(QStringLiteral("stopping"), running);
    return asText(body);
}

} // namespace

QString serverVersion()
{
    return gui::MainApplication::VERSION_NUMBER_STRING;
}

QString instructions()
{
    return QString::fromLatin1(
        "You control FreeRouting, a printed circuit board autorouter. A design is a "
        "Specctra .dsn file written by a board editor, or a FreeRouting .bin file. "
        "Open it with fr_open_design, read fr_board_summary, then run fr_autoroute. "
        "fr_autoroute runs the batch autorouter and, unless postroute is false, the "
        "route optimizer. It answers when the router is done; fr_stop or "
        "notifications/cancelled ends it early and keeps the routes found so far. "
        "fr_write_ses writes the Specctra session file that the board editor reads "
        "back. Coordinates are in the design unit named in the summary. "
        "fr_screenshot returns a PNG of the board view.");
}

void bindSession(bool guiVisible)
{
    session().guiVisible = guiVisible;
}

QJsonArray listTools()
{
    QJsonArray tools;
    tools.append(tool("fr_session_info",
        "Server version, window mode, Qt platform, open design and whether the autorouter runs.",
        QJsonObject(), QStringList(), true));

    QJsonObject open;
    open.insert(QStringLiteral("path"), prop("string", "Path of a Specctra .dsn or FreeRouting .bin file."));
    open.insert(QStringLiteral("angle"), prop("string", "Trace angle: 90, 45 or any. Default from the design."));
    tools.append(tool("fr_open_design",
        "Open a design and replace the one that is open. Returns the board summary.",
        open, QStringList() << QStringLiteral("path")));

    tools.append(tool("fr_close_design", "Close the open design without saving.", QJsonObject()));

    tools.append(tool("fr_board_summary",
        "Unit, bounding box, layers, nets, net classes, item counts by type, unrouted "
        "connections (incompletes), clearance violations, trace angle and postroute setting.",
        QJsonObject(), QStringList(), true));

    QJsonObject items;
    items.insert(QStringLiteral("type"), prop("string",
        "Only this type: pin, via, trace, board_outline, component_outline, conduction_area, keepout, via_keepout, component_keepout."));
    items.insert(QStringLiteral("net"), prop("string", "Only items on this net."));
    items.insert(QStringLiteral("offset"), prop("integer", "Skip this many matches. Default 0."));
    items.insert(QStringLiteral("limit"), prop("integer", "At most this many items, 1 to 5000. Default 200."));
    tools.append(tool("fr_board_items",
        "List board items with id, type, nets, layers, bounding box and fixed flag, sorted by id.",
        items, QStringList(), true));

    QJsonObject ar;
    ar.insert(QStringLiteral("angle"), prop("string", "Trace angle: 90, 45 or any. Default: keep the current one."));
    ar.insert(QStringLiteral("postroute"), prop("boolean", "Run the route optimizer after routing. Default: keep the current setting."));
    tools.append(tool("fr_autoroute",
        "Run the batch autorouter on the open design and wait until it is done. Returns "
        "seconds, incompletes before and after, clearance violations and whether it was stopped.",
        ar));

    tools.append(tool("fr_stop", "Stop a running fr_autoroute. Routes found so far stay.", QJsonObject()));

    QJsonObject ses;
    ses.insert(QStringLiteral("path"), prop("string", "Output path. Default: the design name with .ses next to the design."));
    tools.append(tool("fr_write_ses", "Write the Specctra session file (.ses) of the open design.", ses));

    QJsonObject shot;
    shot.insert(QStringLiteral("fit"), prop("boolean", "Zoom to the whole board first."));
    shot.insert(QStringLiteral("width"), prop("integer", "Window width, 64 to 4096. Only when the window is hidden."));
    shot.insert(QStringLiteral("height"), prop("integer", "Window height, 64 to 4096. Only when the window is hidden."));
    tools.append(tool("fr_screenshot", "PNG of the visible board view.", shot, QStringList(), true));
    return tools;
}

bool isBackgroundTool(const QString& name)
{
    return name == QLatin1String("fr_autoroute");
}

bool answersWhileRouting(const QString& name)
{
    return name == QLatin1String("fr_session_info") || name == QLatin1String("fr_stop")
        || name == QLatin1String("fr_screenshot");
}

ToolCall callTool(const QString& name, const QJsonObject& args)
{
    if (name == QLatin1String("fr_session_info"))
        return sessionInfo();
    if (name == QLatin1String("fr_stop"))
        return stopTool();
    if (name == QLatin1String("fr_screenshot"))
        return screenshot(args);
    if (isBackgroundTool(name))
        return ToolCall::protocolError(-32603, name + QStringLiteral(" runs in the background"));
    if (name != QLatin1String("fr_open_design") && name != QLatin1String("fr_close_design")
            && name != QLatin1String("fr_board_summary") && name != QLatin1String("fr_board_items")
            && name != QLatin1String("fr_write_ses"))
        return ToolCall::protocolError(-32602, QStringLiteral("unknown tool: ") + name);
    if (autorouteRunning())
        return fail(QStringLiteral("the autorouter is running; call fr_stop or wait"));
    if (name == QLatin1String("fr_open_design"))
        return openDesign(args);
    if (name == QLatin1String("fr_close_design"))
        return closeDesign();
    if (name == QLatin1String("fr_board_summary"))
        return boardSummary();
    if (name == QLatin1String("fr_board_items"))
        return boardItems(args);
    return writeSes(args);
}

ToolCall startAutoroute(const QJsonObject& args)
{
    Session& s = session();
    interactive::BoardHandling* h = handling();
    if (h == nullptr)
        return fail(QStringLiteral("no design open; call fr_open_design first"));
    if (autorouteRunning())
        return fail(QStringLiteral("the autorouter is already running"));
    board::AngleRestriction* angle = nullptr;
    if (args.contains(QStringLiteral("angle"))
            && !parseAngle(args.value(QStringLiteral("angle")).toString(), &angle))
        return ToolCall::protocolError(-32602, QStringLiteral("angle must be 90, 45 or any"));
    if (args.contains(QStringLiteral("postroute")) && !args.value(QStringLiteral("postroute")).isBool())
        return ToolCall::protocolError(-32602, QStringLiteral("postroute must be a boolean"));
    if (s.frame->routing_blocks_gui() || h->is_board_read_only())
        return fail(QStringLiteral("the board is busy"));
    if (angle != nullptr)
        h->set_current_snap_angle(angle);
    if (args.contains(QStringLiteral("postroute")) && h->settings != nullptr
            && h->settings->autoroute_settings != nullptr)
        h->settings->autoroute_settings->set_with_postroute(args.value(QStringLiteral("postroute")).toBool());

    s.incompletesBefore = incompletes(h);
    s.routeStopRequested = false;
    h->interactive_action_thread = nullptr;
    h->start_batch_autorouter();
    if (h->interactive_action_thread == nullptr || !h->interactive_action_thread->isAlive())
        return fail(QStringLiteral("the autorouter did not start"));
    s.routeThread = h->interactive_action_thread;
    s.routeTimer.start();
    return ToolCall::toolResult(QJsonObject());
}

bool autorouteRunning()
{
    Session& s = session();
    return s.routeThread != nullptr && s.routeThread->isAlive();
}

void stopAutoroute()
{
    Session& s = session();
    if (autorouteRunning()) {
        s.routeStopRequested = true;
        s.routeThread->request_stop();
    }
}

ToolCall autorouteResult()
{
    Session& s = session();
    const double seconds = s.routeTimer.isValid() ? s.routeTimer.elapsed() / 1000.0 : 0.0;
    s.routeThread = nullptr;
    interactive::BoardHandling* h = handling();
    if (h == nullptr)
        return fail(QStringLiteral("the design was closed while routing"));
    const std::vector<board::Item*> items = boardItems(h->get_routing_board());
    int32_t traces = 0;
    int32_t vias = 0;
    for (board::Item* item : items) {
        if (dynamic_cast<board::PolylineTrace*>(item))
            ++traces;
        else if (dynamic_cast<board::Via*>(item))
            ++vias;
    }
    QJsonObject body;
    body.insert(QStringLiteral("seconds"), seconds);
    body.insert(QStringLiteral("stopped"), s.routeStopRequested);
    body.insert(QStringLiteral("incompletes_before"), s.incompletesBefore);
    body.insert(QStringLiteral("incompletes"), incompletes(h));
    body.insert(QStringLiteral("clearance_violations"), clearanceViolations(items));
    body.insert(QStringLiteral("traces"), traces);
    body.insert(QStringLiteral("vias"), vias);
    if (h->get_routing_board()->rules != nullptr)
        body.insert(QStringLiteral("angle"), angleName(h->get_routing_board()->rules->get_trace_angle_restriction()));
    if (h->settings != nullptr && h->settings->autoroute_settings != nullptr)
        body.insert(QStringLiteral("postroute"), h->settings->autoroute_settings->get_with_postroute());
    return asText(body);
}

bool designWindowVisible()
{
    Session& s = session();
    return s.guiVisible && !s.frame.isNull() && s.frame->isVisible();
}

}
