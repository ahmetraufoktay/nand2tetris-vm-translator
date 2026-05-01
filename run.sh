#!/usr/bin/env bash
set -e

if [ -z "$1"]; then
    echo "Usage: $0 <file>"
    exit 1
fi

file="$1"

CC=clang cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
./build/translate "$file"
