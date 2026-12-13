#include "ios/ios_main.h"

#ifdef FR_IOS

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QGuiApplication>
#include <QStringList>
#include <QLabel>
#include <QMetaObject>
#include <QProgressBar>
#include <QPushButton>
#include <QStandardPaths>
#include <QVBoxLayout>
#include <QWidget>

#include <cstdio>
#include <unistd.h>
#include <thread>

#include "autoroute2/progress.h"

namespace {

// Everything the app prints goes to Documents/freerouting-ios.log, which is
// visible in the Files app because UIFileSharingEnabled is set. On a device
// there is no console to read, so this file is the only way to see what
// happened when something goes wrong.
QString docs_dir()
{
    // QStandardPaths::writableLocation(DocumentsLocation) returns a nested,
    // non-existent path when the app runs inside a LiveContainer style sandbox
    // wrapper, so derive it from the home directory the process actually got.
    return QDir::homePath() + QStringLiteral("/Documents");
}

QString log_path()
{
    return docs_dir() + QStringLiteral("/freerouting-ios.log");
}

void log_line(const QString& text)
{
    QFile f(log_path());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;
    f.write(QDateTime::currentDateTime().toString(Qt::ISODate).toUtf8().constData());
    f.write(" ");
    f.write(text.toUtf8());
    f.write("\n");
    f.flush();
}

void message_handler(QtMsgType type, const QMessageLogContext&, const QString& msg)
{
    Q_UNUSED(type);
    log_line(QStringLiteral("qt: ") + msg);
}

// Human readable stage names for the progress stream.
QString stage_text(const QString& event, const QString& stage, int pass_no, int total, int unrouted)
{
    if (event == QLatin1String("start"))
        return QStringLiteral("正在读取板子…");
    if (event == QLatin1String("stage_start"))
        return QStringLiteral("阶段：%1").arg(stage);
    if (event == QLatin1String("ses_written"))
        return QStringLiteral("正在写 ses…");
    if (event == QLatin1String("done"))
        return QStringLiteral("完成");
    if (total > 0)
        return QStringLiteral("%1  第 %2 轮  剩 %3 / %4").arg(stage).arg(pass_no).arg(unrouted).arg(total);
    return stage;
}

class RouteScreen : public QWidget
{
public:
    RouteScreen()
    {
        setWindowTitle(QStringLiteral("FreeRouting"));
        setStyleSheet(QStringLiteral("QWidget { background: #111; color: #eee; }"
                                     "QPushButton { background: #2d6cdf; color: white; border-radius: 10px;"
                                     " padding: 18px; font-size: 20px; }"
                                     "QPushButton:disabled { background: #444; color: #999; }"
                                     "QLabel#path { color: #9ad; font-size: 15px; }"));

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(24, 40, 24, 40);
        layout->setSpacing(18);

        auto* title = new QLabel(QStringLiteral("FreeRouting 2.0.2"), this);
        QFont tf = title->font();
        tf.setPointSize(30);
        tf.setBold(true);
        title->setFont(tf);
        layout->addWidget(title);

        auto* hint = new QLabel(QStringLiteral("选一个 .dsn，自动布线，存成 .ses"), this);
        hint->setStyleSheet(QStringLiteral("color: #aaa; font-size: 17px;"));
        layout->addWidget(hint);

        pick_ = new QPushButton(QStringLiteral("① 选择 DSN 文件"), this);
        pick_->setMinimumHeight(70);
        connect(pick_, &QPushButton::clicked, this, [this] { choose_file(); });
        layout->addWidget(pick_);

        path_ = new QLabel(QStringLiteral("还没有选择文件"), this);
        path_->setObjectName(QStringLiteral("path"));
        path_->setWordWrap(true);
        layout->addWidget(path_);

        start_ = new QPushButton(QStringLiteral("② 开始布线"), this);
        start_->setMinimumHeight(70);
        start_->setEnabled(false);
        connect(start_, &QPushButton::clicked, this, [this] { start_route(); });
        layout->addWidget(start_);

        bar_ = new QProgressBar(this);
        bar_->setRange(0, 100);
        bar_->setValue(0);
        bar_->setTextVisible(false);
        bar_->setMinimumHeight(16);
        layout->addWidget(bar_);

        status_ = new QLabel(QStringLiteral(""), this);
        status_->setWordWrap(true);
        status_->setStyleSheet(QStringLiteral("font-size: 16px; color: #ccc;"));
        layout->addWidget(status_);

        result_ = new QLabel(QStringLiteral(""), this);
        result_->setWordWrap(true);
        result_->setStyleSheet(QStringLiteral("font-size: 16px; color: #6f6;"));
        layout->addWidget(result_);

        layout->addStretch(1);
        log_line(QStringLiteral("screen built"));
    }

private:
    void choose_file()
    {
        const QString start_dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
        const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("选择 DSN 文件"),
            start_dir, QStringLiteral("Specctra 设计 (*.dsn);;所有文件 (*)"));
        if (file.isEmpty())
        {
            log_line(QStringLiteral("pick cancelled"));
            return;
        }
        // A file chosen through the document picker lives in the provider's
        // container and needs a security scoped resource to be read; copying it
        // in once avoids that whole class of failures during routing.
        const QFileInfo info(file);
        log_line(QStringLiteral("picked %1 (%2 bytes, readable=%3)")
                     .arg(file).arg(info.size()).arg(info.isReadable() ? "yes" : "no"));
        QString local = file;
        if (!info.absolutePath().startsWith(QDir::homePath()))
        {
            const QString target = docs_dir() + QLatin1Char('/') + info.fileName();
            QFile::remove(target);
            if (QFile::copy(file, target))
            {
                local = target;
                log_line(QStringLiteral("copied to %1").arg(target));
            }
            else
            {
                log_line(QStringLiteral("copy failed, routing the picked file in place"));
            }
        }
        dsn_ = local;
        path_->setText(file);
        start_->setEnabled(true);
        status_->clear();
        result_->clear();
        log_line(QStringLiteral("picked ") + file);
    }

    void start_route()
    {
        if (dsn_.isEmpty() || running_)
            return;
        running_ = true;
        pick_->setEnabled(false);
        start_->setEnabled(false);
        bar_->setValue(0);
        status_->setText(QStringLiteral("准备中…"));
        result_->clear();

        const QString base = QFileInfo(dsn_).completeBaseName();
        QDir().mkpath(docs_dir());
        const QString out = docs_dir() + QLatin1Char('/') + base + QStringLiteral(".ses");
        log_line(QStringLiteral("route %1 -> %2 (out dir writable=%3)")
                     .arg(dsn_, out)
                     .arg(QFileInfo(docs_dir()).isWritable() ? "yes" : "no"));

        autoroute2::progress::set_handler([this](const char* event, const char* stage, int pass_no,
                                                    int total, int unrouted, const char* message) {
            const QString ev = QString::fromUtf8(event != nullptr ? event : "");
            const QString st = QString::fromUtf8(stage != nullptr ? stage : "");
            const QString msg = QString::fromUtf8(message != nullptr ? message : "");
            int percent = -1;
            if (total > 0)
                percent = static_cast<int>(100.0 * (total - unrouted) / total);
            else if (ev == QLatin1String("done") || ev == QLatin1String("ses_written"))
                percent = 100;
            const QString text = stage_text(ev, st, pass_no, total, unrouted);
            QMetaObject::invokeMethod(this, [this, percent, text, msg] {
                if (percent >= 0)
                    bar_->setValue(qBound(0, percent, 100));
                status_->setText(msg.isEmpty() ? text : text + QStringLiteral(" ") + msg);
            }, Qt::QueuedConnection);
        });

        std::thread([this, out] {
            const QString target = out;
            int rc = 1;
            try
            {
                rc = fr_ios_autoroute(dsn_, target);
            }
            catch (...)
            {
                rc = 1;
            }
            autoroute2::progress::set_handler(nullptr);
            QMetaObject::invokeMethod(this, [this, rc, target] {
                running_ = false;
                pick_->setEnabled(true);
                start_->setEnabled(true);
                log_line(QStringLiteral("router returned %1, ses exists=%2 size=%3")
                             .arg(rc)
                             .arg(QFileInfo::exists(target) ? "yes" : "no")
                             .arg(QFileInfo(target).size()));
                if (rc == 0 && QFileInfo::exists(target))
                {
                    bar_->setValue(100);
                    status_->setText(QStringLiteral("布线完成"));
                    result_->setText(QStringLiteral("已保存到「文件」App → 我的 iPad → FreeRouting\n") + target);
                    log_line(QStringLiteral("done ") + target);
                }
                else
                {
                    status_->setText(QStringLiteral("失败，退出码 %1，日志在 Documents/freerouting-ios.log").arg(rc));
                    log_line(QStringLiteral("failed rc=%1").arg(rc));
                }
            }, Qt::QueuedConnection);
        }).detach();
    }

    QPushButton* pick_ = nullptr;
    QPushButton* start_ = nullptr;
    QProgressBar* bar_ = nullptr;
    QLabel* path_ = nullptr;
    QLabel* status_ = nullptr;
    QLabel* result_ = nullptr;
    QString dsn_;
    bool running_ = false;
};

} // namespace

namespace ios {

int fr_ios_main(int argc, char** argv)
{
    QDir().mkpath(docs_dir());
    QFile::remove(log_path());
    // The router explains itself on stderr and that stream would otherwise end
    // up nowhere on a device, so fold it into the same log.
    if (std::FILE* f = std::fopen(log_path().toUtf8().constData(), "a"))
    {
        dup2(fileno(f), fileno(stderr));
        dup2(fileno(f), fileno(stdout));
    }
    log_line(QStringLiteral("=== start"));
    QStringList argv_list;
    for (int i = 0; i < argc; ++i)
        argv_list << QString::fromLocal8Bit(argv[i]);
    log_line(QStringLiteral("argv: %1").arg(argv_list.join(QLatin1Char(' '))));

    qInstallMessageHandler(message_handler);
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("FreeRouting"));
    log_line(QStringLiteral("QApplication up, platform = %1")
                 .arg(QGuiApplication::platformName()));

    RouteScreen screen;
    screen.resize(1024, 768);
    screen.show();
    log_line(QStringLiteral("screen shown, visible = %1")
                 .arg(screen.isVisible() ? QStringLiteral("true") : QStringLiteral("false")));

    const int rc = app.exec();
    log_line(QStringLiteral("exec returned %1").arg(rc));
    return rc;
}

} // namespace ios

#endif // FR_IOS
