#!/bin/bash

SOURCE="submissions"
BACKUP="backup"
REPORT="report.txt"
ERRORS="errors.log"
HASHES="hashes.txt"

processed=0
duplicates=0
backedup=0

mkdir -p "$BACKUP"

> "$HASHES"
> "$ERRORS"

for file in "$SOURCE"/*; do
    [ -f "$file" ] || continue

    processed=$((processed + 1))

    hash=$(sha256sum "$file" 2>> "$ERRORS" | awk '{print $1}')

    if grep -q "$hash" "$HASHES"; then
        echo "Duplicate: $(basename "$file")"
        duplicates=$((duplicates + 1))
    else
        echo "$hash" >> "$HASHES"
        cp "$file" "$BACKUP/" 2>> "$ERRORS"
        echo "Backed up: $(basename "$file")"
        backedup=$((backedup + 1))
    fi
done

{
    echo "Files processed: $processed"
    echo "Duplicate files: $duplicates"
    echo "Files backed up: $backedup"
} > "$REPORT"

rm "$HASHES"

echo "Completed"