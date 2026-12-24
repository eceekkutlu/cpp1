#!/bin/sh
set -eu

cd "$(dirname "$0")"
make

case "$(./harl DEBUG)" in
    "I love having extra bacon"*) ;;
    *) exit 1 ;;
esac
case "$(./harl INFO)" in
    "I cannot believe adding extra bacon"*) ;;
    *) exit 1 ;;
esac
case "$(./harl WARNING)" in
    "I think I deserve to have some extra bacon"*) ;;
    *) exit 1 ;;
esac
case "$(./harl ERROR)" in
    "This is unacceptable!"*) ;;
    *) exit 1 ;;
esac
test -z "$(./harl UNKNOWN)"
test "$(./harl)" = "$(./harl DEBUG INFO WARNING ERROR)"

printf '%s\n' 'ex05 tests passed.'
