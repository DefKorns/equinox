#!/bin/sh
set -eu

out=$1
expectations=$2
release=3.4.113

status=0

actual=$(cat "$out/kernel.release")
if [ "$actual" != "$release" ]; then
    echo "::error::kernel release is '$actual', the console modules need '$release'"
    status=1
fi

while IFS= read -r line; do
    [ -n "$line" ] || continue
    if ! grep -qxF -- "$line" "$out/config"; then
        echo "::error::.config is missing: $line"
        status=1
    fi
done < "$expectations"

exit "$status"
