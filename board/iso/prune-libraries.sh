#!/bin/sh
# Remove toolchain runtime libraries only when no installed ELF needs them.
set -eu

target_dir=$1
needed=$(find "$target_dir" -type f -exec readelf -d {} + 2>/dev/null | \
    sed -n 's/.*(NEEDED).*\[\([^]]*\)\].*/\1/p' | sort -u)

for lib in libstdc++.so.6 libgomp.so.1; do
    if printf '%s\n' "$needed" | grep -Fxq "$lib"; then
        echo "Keeping $lib: required by an installed binary"
        continue
    fi
    echo "Removing unused $lib runtime"
    find "$target_dir/lib" "$target_dir/usr/lib" -maxdepth 1 \
        \( -name "$lib" -o -name "$lib.*" \) -delete
done
