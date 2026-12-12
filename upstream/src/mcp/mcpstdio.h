/*
 * Copyright (C) 2026 Juergen Thies — MCP stdio for the FreeRouting C++/Qt port (GPLv3)
 */
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QThread>
#include <atomic>
#include <functional>

namespace mcp {

// Captures the real stdout and points fd 1 at stderr.
// Call only when --mcp is set, before QApplication, so router output
// cannot break the JSON-RPC stream. Does nothing unless called.
class stdioGuard {
public:
    static void install();
};

// One JSON-RPC message, UTF-8, without the trailing newline.
// Thread-safe. Drops the message if install() was not called.
void writeRaw(const QByteArray& utf8);

// Blocking stdin reader. The callbacks run on the reader thread; the
// server queues them to the GUI thread. A wake pipe (Unix) or a flag
// (Windows) lets stop() return while a read is in progress.
class stdioReader : public QThread {
public:
    stdioReader();
    ~stdioReader() override;
    void stop();

    std::function<void(const QByteArray&)> onLine;
    std::function<void()> onLineTooLong;
    std::function<void()> onClosed;

protected:
    void run() override;

private:
    int wakeRd;
    int wakeWr;
    std::atomic<bool> stopRequested;
};

}
