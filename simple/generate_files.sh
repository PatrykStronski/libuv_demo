#!/bin/bash

MOTHER_DIR="./to_read"

for n in $(seq 10); do
    echo "File $n opened" > "$MOTHER_DIR/$n.txt"
done
