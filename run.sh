#!/bin/bash

clear
clear
clear

mkdir -p ./bin
mkdir -p ./results

clang++ -g -Wall -Werror -Wpedantic ./src/main.c++ -o ./bin/out || exit 1

for test in ./tests/*; do
    [ -f "$test" ] || continue

    filename=$(basename "$test")
    name="${filename%.*}"

    echo "Running $filename..."

    ./bin/out "$test" > "./results/${name}_results.txt" 2>&1
done

echo "All tests completed."