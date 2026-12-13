#!/usr/bin/env python3
"""Quiet the one Xcode 15+ warning qmake still generates.

Qt 6 does not emit ALWAYS_SEARCH_USER_PATHS at all, so "not present" is fine;
when present with YES it is the deprecated headermap style that Xcode warns
about. Must never fail: earlier a `grep -c` returning 0 killed the whole job
under `bash -e`.
"""
import re
import sys

path = sys.argv[1] if len(sys.argv) > 1 else "upstream/freeRouting.xcodeproj/project.pbxproj"
text = open(path).read()
patched, n = re.subn(r"ALWAYS_SEARCH_USER_PATHS\s*=\s*YES\s*;",
                     "ALWAYS_SEARCH_USER_PATHS = NO;", text)
if n:
    open(path, "w").write(patched)
print(f"ALWAYS_SEARCH_USER_PATHS rewritten: {n}")
