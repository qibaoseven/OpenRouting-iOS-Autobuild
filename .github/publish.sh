#!/usr/bin/env bash
# Pushes build results to a dedicated branch so they can be fetched without the
# Actions artifacts API. Usage: publish.sh <branch> <file>...
set -euo pipefail

BRANCH="${1:?branch name required}"
shift

git config user.name "github-actions[bot]"
git config user.email "41898282+github-actions[bot]@users.noreply.github.com"

mkdir -p /tmp/publish
# GitHub rejects any single file over 100 MB (GH001), and a debug build of this
# binary blows past that. Compress anything large instead of failing the push,
# and say which file it was so the limit is never a mystery again.
for f in "$@"; do
  if [ ! -e "$f" ]; then
    echo "missing: $f"
    continue
  fi
  size=$(stat -c%s "$f" 2>/dev/null || stat -f%z "$f")
  if [ "$size" -gt 50000000 ]; then
    echo "compressing $(basename "$f") (${size} bytes, over the 50 MB publish limit)"
    gzip -9 -c "$f" > "/tmp/publish/$(basename "$f").gz"
  else
    cp -v "$f" /tmp/publish/
  fi
done

if [ -z "$(ls -A /tmp/publish 2>/dev/null)" ]; then
  echo "nothing to publish"
  exit 0
fi

# A build report is handy when reading the branch on GitHub.
{
  echo "# build $(date -u '+%Y-%m-%dT%H:%M:%SZ')"
  echo
  echo "commit: ${GITHUB_SHA:-local}"
  echo "job: ${GITHUB_JOB:-local}"
  echo "runner: ${RUNNER_OS:-unknown}"
  echo
  echo "files:"
  for f in /tmp/publish/*; do
    printf -- "- %s (%s bytes)\n" "$(basename "$f")" "$(stat -c%s "$f" 2>/dev/null || stat -f%z "$f")"
  done
} > /tmp/publish/BUILD.md

git checkout --orphan "$BRANCH" >/dev/null 2>&1
git rm -rf --cached . >/dev/null 2>&1
find . -mindepth 1 -maxdepth 1 ! -name .git -exec rm -rf {} +
cp -r /tmp/publish/. .
git add -A
git commit -q -m "build ${GITHUB_SHA:-local}" || echo "nothing new to commit"
# A silent push failure used to be invisible: the trailing echo made the
# script exit 0, so the step went green while the branch never moved.
if ! git push -f origin "$BRANCH" 2>&1 | tail -5; then
  echo "push to $BRANCH failed" >&2
  exit 1
fi
git ls-remote --heads origin "refs/heads/$BRANCH"
