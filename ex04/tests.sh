#!/bin/sh
set -eu

cd "$(dirname "$0")"
program="$(pwd)/replace"
make

test_directory="$(mktemp -d)"
trap 'rm -f "$test_directory"/input "$test_directory"/input.replace "$test_directory"/expected; rmdir "$test_directory"' EXIT
cd "$test_directory"

printf 'catcat\ncat dog\nlast cat' > input
printf 'birdbird\nbird dog\nlast bird' > expected
"$program" input cat bird
cmp expected input.replace
printf 'catcat\ncat dog\nlast cat' > expected
cmp expected input

"$program" input cat ''
printf '\n dog\nlast ' > expected
cmp expected input.replace

"$program" input missing word
cmp input input.replace

: > input
"$program" input missing word
cmp input input.replace

if "$program" input '' word; then
    exit 1
fi
if "$program" absent.txt old new; then
    exit 1
fi
if "$program" input old; then
    exit 1
fi

printf '%s\n' 'ex04 tests passed.'
