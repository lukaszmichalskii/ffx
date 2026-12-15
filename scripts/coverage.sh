#!/usr/bin/env bash
# Usage: scripts/coverage.sh <build-dir>   (build must be configured with --coverage and tests already run)
set -euo pipefail
cd "$(dirname "$0")/.."

build=${1:?usage: $0 <build-dir>}
GCOVR=${GCOVR:-gcovr}
GCOV=${GCOV:-gcov-$("${CXX:-c++}" -dumpversion | cut -d. -f1)}

"$GCOVR" -r . \
  --gcov-executable "$GCOV" \
  --exclude-directories '.*/CMakeFiles/[0-9][0-9.]*/.*' \
  --filter 'include/ffx/' \
  --exclude-throw-branches \
  --print-summary \
  --xml "$build/coverage.xml" \
  --html-details "$build/coverage.html" \
  ${COV_FAIL_UNDER_LINE:+--fail-under-line "$COV_FAIL_UNDER_LINE"} \
  "$build"