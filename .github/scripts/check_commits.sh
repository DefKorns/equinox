#!/bin/sh
set -eu

base=$1
head=$2
status=0

if ! git diff --check "$base" "$head"; then
    echo "::error::whitespace errors in the diff"
    status=1
fi

for file in $(git diff --name-only --diff-filter=AM "$base" "$head"); do
    if git diff --numstat "$base" "$head" -- "$file" | grep -q '^-'; then
        continue
    fi
    if git show "$head:$file" | grep -q "$(printf '\r')"; then
        echo "::error file=$file::CRLF line endings"
        status=1
    fi
done

exit "$status"
