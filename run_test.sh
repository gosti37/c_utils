if [[ "$1" == "?" ]]; then
    ls -l ./tests
    if [[ "$?" -ne 0 ]]; then
        dir ./tests
    fi
else
    if command -v gcc >/dev/null 2>&1; then
        gcc -I. tests/$1.c -o build/$1 && build/$1
    elif command -v clang >/dev/null 2>&1; then
        clang -I. tests/$1.c -o build/$1 && build/$1
    fi
fi
