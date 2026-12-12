#!/usr/bin/env bash
mkdir -p build

if [[ "$1" == "?" ]]; then
    ls -l ./tests
    exit
fi

[[ -z "$1" ]] && { echo "usage: $0 <test_name>|?"; exit 1; }

FLAGS="-g -O1 -I. -Wall -Wextra -Wno-missing-field-initializers -fsanitize=address,undefined"

if command -v gcc >/dev/null; then
    CC=gcc; CXX=g++
elif command -v clang >/dev/null; then
    CC=clang; CXX=clang++
else
    echo "no C compiler found"; exit 1
fi

echo "=========="
echo "  C Test"
echo "=========="

$CC $FLAGS tests/$1.c -o build/$1 && build/$1 || exit 1

if command -v $CXX >/dev/null; then
    echo "=========="
    echo " C++ Test"
    echo "=========="
    $CXX $FLAGS -x c++ tests/$1.c -o build/$1_cpp && build/$1_cpp
fi
