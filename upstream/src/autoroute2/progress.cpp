#include "autoroute2/progress.h"

#include <chrono>
#include <cstdio>
#include <string>

namespace autoroute2 {
namespace progress {

namespace {

bool g_enabled = false;
EventHandler g_handler;
std::chrono::steady_clock::time_point g_start = std::chrono::steady_clock::now();

std::string escape(const char* text)
{
    std::string out;
    if (text == nullptr)
        return out;
    for (const char* p = text; *p != '\0'; ++p)
    {
        const unsigned char c = static_cast<unsigned char>(*p);
        switch (c)
        {
        case '"':
            out += "\\\"";
            break;
        case '\\':
            out += "\\\\";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\r':
            out += "\\r";
            break;
        case '\t':
            out += "\\t";
            break;
        default:
            if (c < 0x20)
            {
                char hex[8];
                std::snprintf(hex, sizeof(hex), "\\u%04x", c);
                out += hex;
            }
            else
            {
                out += static_cast<char>(c);
            }
            break;
        }
    }
    return out;
}

} // namespace

void set_handler(EventHandler handler)
{
    g_handler = std::move(handler);
}

void enable(bool on)
{
    g_enabled = on;
}

bool enabled()
{
    return g_enabled;
}

void reset_clock()
{
    g_start = std::chrono::steady_clock::now();
}

void report(const char* event, const char* stage, int pass_no, int total, int unrouted,
    const char* message)
{
    if (g_handler)
        g_handler(event, stage, pass_no, total, unrouted, message);
    if (!g_enabled)
        return;
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_start).count();
    // A progress bar needs to know how much is left, so report both the raw count
    // and a percentage whenever the session size is known.
    const bool has_percent = total > 0;
    const double percent = has_percent ? (100.0 * static_cast<double>(total - unrouted) / static_cast<double>(total)) : 0.0;
    char line[1024];
    if (has_percent)
    {
        std::snprintf(line, sizeof(line),
            "{\"event\":\"%s\",\"stage\":\"%s\",\"pass\":%d,\"total\":%d,\"unrouted\":%d,\"percent\":%.1f,\"elapsed_seconds\":%.3f",
            event != nullptr ? event : "", stage != nullptr ? stage : "", pass_no, total, unrouted, percent, elapsed);
    }
    else
    {
        std::snprintf(line, sizeof(line),
            "{\"event\":\"%s\",\"stage\":\"%s\",\"pass\":%d,\"total\":null,\"unrouted\":%d,\"percent\":null,\"elapsed_seconds\":%.3f",
            event != nullptr ? event : "", stage != nullptr ? stage : "", pass_no, unrouted, elapsed);
    }
    std::fputs(line, stdout);
    if (message != nullptr && message[0] != '\0')
    {
        const std::string escaped = escape(message);
        std::fputs(",\"message\":\"", stdout);
        std::fputs(escaped.c_str(), stdout);
        std::fputc('"', stdout);
    }
    std::fputs("}\n", stdout);
    std::fflush(stdout);
}

} // namespace progress
} // namespace autoroute2
