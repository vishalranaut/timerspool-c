#!/usr/bin/env bash
set -euo pipefail
mkdir -p build
gcc -std=c17 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie engine.c checks.c -o build/checks
./build/checks
