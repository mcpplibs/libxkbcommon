#!/bin/sh
#
# Regenerate the xkbcomp parser from upstream/src/xkbcomp/parser.y.
#
# WHY THE OUTPUT IS CHECKED IN
#
# The parser is bison's, and bison is a build-time program upstream requires
# (>= 3.6). Its output is a pure function of the .y file and the bison version,
# so it is precomputable — same rule as libglvnd's dispatch tables, wayland's
# protocol code and libevdev's event names. Checked in means no bison in a
# consumer's build; CI regenerates and diffs.
#
# THE `-p _xkbcommon_` PREFIX IS NOT OPTIONAL. It renames every generated
# symbol (yyparse -> _xkbcommon_parse and so on). Without it the parser would
# export bison's default names, and any other bison-generated parser in the
# same process would collide with it — the same class of problem as two
# libraries sharing a soname, arriving as a duplicate-symbol link error.
set -eu

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
cd "$ROOT"
bison --defines=mcpp/generated/parser.h \
      -o mcpp/generated/parser.c \
      -p _xkbcommon_ \
      upstream/src/xkbcomp/parser.y
echo "regenerated parser.c ($(wc -l < mcpp/generated/parser.c) lines) + parser.h"
