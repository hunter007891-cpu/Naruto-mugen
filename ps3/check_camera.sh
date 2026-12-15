#!/usr/bin/env bash
set -eo pipefail
bin=$(mktemp)
trap 'unlink "$bin"' EXIT
gcc -Wall -std=c11 -fsanitize=undefined "$(dirname "$0")/test_camera.c" -o "$bin"
cat "${1:?USRDIR required}"/y{0..28} | "$bin"
