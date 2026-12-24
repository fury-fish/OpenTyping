#!/bin/sh
# Tests for the macOS settings code: sh Sources/OpenTyping/macOS/tests/run.sh
set -e
cd "$(dirname "$0")"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
swiftc -parse-as-library -swift-version 5 ../ModernKey/SwitchKey.swift test_switch_key.swift -o "$out/test"
"$out/test"
