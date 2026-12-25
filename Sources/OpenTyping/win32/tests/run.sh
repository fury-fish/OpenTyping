#!/bin/sh
# Tests for the Windows switch key code, needs no Windows: sh Sources/OpenTyping/win32/tests/run.sh
set -e
cd "$(dirname "$0")"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
clang++ -std=c++14 -Wall -g -fsanitize=address,undefined test_switch_key.cpp -o "$out/test"
"$out/test"
