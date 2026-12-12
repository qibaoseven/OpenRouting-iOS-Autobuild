#pragma once

/*
 * Machine readable progress reporting for headless autoroute runs.
 *
 * Disabled by default: nothing is printed unless enable(true) was called, so the
 * GUI and the LayoutEditor integration keep their current behaviour. When enabled
 * every event is written as one single line of JSON (NDJSON) to stdout and
 * flushed immediately, which lets a parent process read the progress while the
 * router is still running.
 *
 * Event kinds:
 *   start        session started
 *   stage_start  a routing stage starts (fanout / routing / optimizer)
 *   pass_end     one pass of the current stage finished
 *   ses_written  the session file has been written
 *   done         session finished
 *
 * "percent" is null as long as the number of open connections at session start
 * is unknown, so a consumer must treat it as optional.
 */

#include <cstdint>
#include <functional>

namespace autoroute2 {
namespace progress {

// An in-process consumer, used by the iOS build: it fires for every event even
// when the NDJSON stream is off, so the app never has to parse its own stdout.
// Runs on the routing thread, callers must marshal to the UI thread.
using EventHandler = std::function<void(const char* event, const char* stage, int pass_no,
    int total, int unrouted, const char* message)>;

void set_handler(EventHandler handler);

// Turns the NDJSON stream on or off.
void enable(bool on);

bool enabled();

// Restarts the elapsed time counter, called once at session start.
void reset_clock();

// total < 0 means "unknown", it is reported as null.
void report(const char* event, const char* stage, int pass_no, int total, int unrouted,
    const char* message);

} // namespace progress
} // namespace autoroute2
