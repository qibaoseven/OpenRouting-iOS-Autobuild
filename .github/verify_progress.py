#!/usr/bin/env python3
"""Checks that the --progress stream is parseable NDJSON with usable numbers.

Fails the build when a line is not JSON (for example when some other part of the
program starts writing to stdout again) or when no event carries a percentage.
"""
import json
import sys

path = sys.argv[1] if len(sys.argv) > 1 else "progress.ndjson"
lines = [line for line in open(path, encoding="utf-8", errors="replace").read().splitlines() if line.strip()]
if not lines:
    sys.exit("progress stream is empty")

bad = []
events = []
for number, line in enumerate(lines, 1):
    try:
        events.append(json.loads(line))
    except json.JSONDecodeError:
        bad.append((number, line[:200]))

if bad:
    print("non-JSON lines in the progress stream:")
    for number, line in bad:
        print(f"  {number}: {line}")
    sys.exit(1)

kinds = {}
percent_values = []
for event in events:
    kinds[event.get("event")] = kinds.get(event.get("event"), 0) + 1
    if isinstance(event.get("percent"), (int, float)):
        percent_values.append(event["percent"])

print("events:", kinds)
print("lines:", len(events), "with percent:", len(percent_values))

required = {"start", "done", "ses_written"}
missing = required - set(kinds)
if missing:
    sys.exit(f"missing events: {sorted(missing)}")
if not percent_values:
    sys.exit("no event carried a percent value; the board was probably already routed")
if not any(p > 0 for p in percent_values):
    sys.exit("every percent value is 0; check that an unrouted board is used")

print("progress stream ok")
