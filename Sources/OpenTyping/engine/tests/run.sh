#!/bin/sh
# Builds the shared engine with sanitizers and runs every tests/test_*.cpp
cd "$(dirname "$0")" || exit 1
out=$(mktemp -d) && trap 'rm -rf "$out"' EXIT
flags="-std=gnu++14 -Wno-deprecated-declarations -g -fsanitize=address,undefined"
for source in ../*.cpp test_*.cpp; do
    clang++ $flags -c "$source" -o "$out/$(basename "$source" .cpp).o" &
done
wait
status=0
for test in test_*.cpp; do
    name=$(basename "$test" .cpp)
    clang++ $flags "$out/$name.o" $(ls "$out"/*.o | grep -v /test_) -o "$out/$name" && "$out/$name" || status=1
done
[ $status = 0 ] && echo "ALL TESTS PASSED" || echo "TESTS FAILED"
exit $status
