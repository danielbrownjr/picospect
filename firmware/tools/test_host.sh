#!/bin/sh
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT HUP INT TERM
for source in "$root"/firmware/tests/test_*.c; do
    name=$(basename "$source" .c)
    "${CC:-cc}" -std=c11 -Wall -Wextra -Werror -I"$root/firmware/tests/stubs" "$source" -o "$scratch/$name"
    "$scratch/$name"
    printf '%s PASS\n' "$name"
done
python3 -m unittest discover -s "$root/firmware/tests" -p 'test_*.py'
