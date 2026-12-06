#!/bin/sh
set -eu

out=$1
expectations=$2
release=3.4.113
vermagic="3.4.113 SMP preempt mod_unload ARMv7 p2v8"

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

for module in "$out"/*.ko; do
    [ -e "$module" ] || continue
    found=$(grep -a -o 'vermagic=[^[:cntrl:]]*' "$module" | head -n 1 | sed 's/^vermagic=//; s/ *$//')
    if [ "$found" != "$vermagic" ]; then
        echo "::error file=$(basename "$module")::vermagic is '$found', the console modules need '$vermagic'"
        status=1
    fi
done

exit "$status"
