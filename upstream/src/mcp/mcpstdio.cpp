/*
 * Copyright (C) 2026 Juergen Thies — MCP stdio for the FreeRouting C++/Qt port (GPLv3)
 */
#include "mcp/mcpstdio.h"

#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>

#include <cerrno>
#include <cstdio>
#include <cstdlib>

#ifdef Q_OS_WIN
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <io.h>
#  include <fcntl.h>
#else
#  include <unistd.h>
#  include <poll.h>
#endif

namespace mcp {

namespace {

enum { kMaxLine = 64 * 1024 * 1024 };

struct Io {
    int jsonFd = -1;
    QMutex* mutex = nullptr;
#ifdef Q_OS_WIN
    HANDLE out = INVALID_HANDLE_VALUE;
    HANDLE in = INVALID_HANDLE_VALUE;
#endif
};

Io& io()
{
    // Constructed on the first call. install() is that call, and only
    // runs when --mcp was passed, so this never runs in a normal session.
    static Io state;
    return state;
}

void failInstall(const char* message)
{
    fprintf(stderr, "freeRouting --mcp: %s\n", message);
    fflush(stderr);
#ifdef Q_OS_WIN
    HANDLE err = GetStdHandle(STD_ERROR_HANDLE);
    if (err == NULL || err == INVALID_HANDLE_VALUE)
        MessageBoxA(NULL, message, "FreeRouting", MB_OK | MB_ICONERROR);
#endif
    exit(1);
}

} // namespace

void stdioGuard::install()
{
    Io& state = io();
    if (state.mutex == nullptr)
        state.mutex = new QMutex();

#ifdef Q_OS_WIN
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    if (out == NULL || out == INVALID_HANDLE_VALUE
            || in == NULL || in == INVALID_HANDLE_VALUE)
        failInstall("stdin/stdout is not a pipe (start freeRouting --mcp from the MCP host)");
    // _dup2 closes the CRT stdout fd and, with it, the pipe write handle.
    // Duplicate first so JSON still reaches the parent after that close.
    HANDLE savedOut = INVALID_HANDLE_VALUE;
    HANDLE savedIn = INVALID_HANDLE_VALUE;
    HANDLE self = GetCurrentProcess();
    if (!DuplicateHandle(self, out, self, &savedOut, 0, FALSE, DUPLICATE_SAME_ACCESS)
            || !DuplicateHandle(self, in, self, &savedIn, 0, FALSE, DUPLICATE_SAME_ACCESS))
        failInstall("cannot capture stdout");
    state.out = savedOut;
    state.in = savedIn;
    int fd1 = _fileno(stdout);
    int fd2 = _fileno(stderr);
    if (fd1 >= 0 && fd2 >= 0)
        _dup2(fd2, fd1);
    if (fd1 >= 0)
        _setmode(fd1, _O_BINARY);
    int fd0 = _fileno(stdin);
    if (fd0 >= 0)
        _setmode(fd0, _O_BINARY);
    SetStdHandle(STD_OUTPUT_HANDLE, GetStdHandle(STD_ERROR_HANDLE));
    setvbuf(stderr, NULL, _IONBF, 0);
#else
    int saved = ::dup(1);
    if (saved < 0)
        failInstall("cannot capture stdout");
    if (::dup2(2, 1) < 0)
        failInstall("cannot redirect stdout to stderr");
    state.jsonFd = saved;
#endif
    setvbuf(stdout, NULL, _IONBF, 0);
}

void writeRaw(const QByteArray& utf8)
{
    Io& state = io();
    if (state.mutex == nullptr)
        return;
    QByteArray line = utf8;
    if (!line.endsWith('\n'))
        line.append('\n');
    QMutexLocker lock(state.mutex);
    const char* data = line.constData();
    qsizetype left = line.size();
#ifdef Q_OS_WIN
    if (state.out == NULL || state.out == INVALID_HANDLE_VALUE)
        return;
    while (left > 0) {
        DWORD wrote = 0;
        if (!WriteFile(state.out, data, static_cast<DWORD>(left), &wrote, NULL) || wrote == 0)
            return;
        data += wrote;
        left -= static_cast<qsizetype>(wrote);
    }
#else
    if (state.jsonFd < 0)
        return;
    while (left > 0) {
        ssize_t n = ::write(state.jsonFd, data, static_cast<size_t>(left));
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return;
        }
        if (n == 0)
            return;
        data += n;
        left -= static_cast<qsizetype>(n);
    }
#endif
}

stdioReader::stdioReader()
    : wakeRd(-1), wakeWr(-1), stopRequested(false)
{
#ifndef Q_OS_WIN
    int fds[2] = {-1, -1};
    if (::pipe(fds) == 0) {
        wakeRd = fds[0];
        wakeWr = fds[1];
    }
#endif
}

stdioReader::~stdioReader()
{
    stop();
#ifndef Q_OS_WIN
    if (wakeRd >= 0)
        ::close(wakeRd);
    if (wakeWr >= 0)
        ::close(wakeWr);
#endif
}

void stdioReader::stop()
{
    stopRequested = true;
#ifndef Q_OS_WIN
    if (wakeWr >= 0) {
        char b = 1;
        ssize_t n = ::write(wakeWr, &b, 1);
        (void)n;
    }
#endif
    if (isRunning())
        wait(5000);
}

void stdioReader::run()
{
    auto closed = [this]() {
        if (onClosed)
            onClosed();
    };
#ifdef Q_OS_WIN
    HANDLE in = io().in;
    if (in == NULL || in == INVALID_HANDLE_VALUE) {
        closed();
        return;
    }
#endif
    QByteArray buf;
    buf.reserve(4096);
    bool discarding = false;
    char tmp[8192];

    while (!stopRequested.load()) {
        int n = 0;
#ifdef Q_OS_WIN
        DWORD avail = 0;
        if (!PeekNamedPipe(in, NULL, 0, NULL, &avail, NULL)) {
            closed();
            return;
        }
        if (avail == 0) {
            Sleep(20);
            continue;
        }
        DWORD want = avail;
        if (want > sizeof(tmp))
            want = sizeof(tmp);
        DWORD got = 0;
        if (!ReadFile(in, tmp, want, &got, NULL) || got == 0) {
            closed();
            return;
        }
        n = static_cast<int>(got);
#else
        struct pollfd pfd[2];
        pfd[0].fd = 0;
        pfd[0].events = POLLIN;
        pfd[0].revents = 0;
        pfd[1].fd = wakeRd;
        pfd[1].events = POLLIN;
        pfd[1].revents = 0;
        int rc = ::poll(pfd, wakeRd >= 0 ? 2 : 1, -1);
        if (rc < 0) {
            if (errno == EINTR)
                continue;
            closed();
            return;
        }
        if (stopRequested.load() || (wakeRd >= 0 && (pfd[1].revents & POLLIN)))
            break;
        n = static_cast<int>(::read(0, tmp, sizeof(tmp)));
        if (n == 0) {
            closed();
            return;
        }
        if (n < 0) {
            if (errno == EINTR)
                continue;
            closed();
            return;
        }
#endif
        for (int i = 0; i < n; ++i) {
            char c = tmp[i];
            if (c == '\n') {
                if (discarding) {
                    discarding = false;
                    if (onLineTooLong)
                        onLineTooLong();
                } else {
                    if (buf.endsWith('\r'))
                        buf.chop(1);
                    if (onLine)
                        onLine(buf);
                    buf.clear();
                    if (buf.capacity() > 1024 * 1024)
                        buf.squeeze();
                }
            } else if (!discarding) {
                buf.append(c);
                if (buf.size() > kMaxLine) {
                    discarding = true;
                    buf.clear();
                }
            }
        }
    }
    if (!stopRequested.load())
        closed();
}

}
