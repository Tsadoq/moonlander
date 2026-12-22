#!/usr/bin/env bash
# Build the firmware for both Moonlander versions into out/. Never flashes.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
fw=${QMK_HOME:-$HOME/gits/zsa-qmk-firmware}
# ZSA's firmware25 branch on 2026-01-29.
pin=2f7463bddd017600910958528a2632f26bd67a70

[[ $(git -C "$fw" rev-parse HEAD) == "$pin" ]] || { echo "$fw is not at $pin" >&2; exit 1; }
map=$fw/keyboards/zsa/moonlander/keymaps/tsadoq
mkdir -p "$here/out"
rm -rf "$map"
cp -R "$here/keymap" "$map"
for rev in reva revb; do
    log=$here/out/$rev.log
    (cd "$fw" && QMK_HOME=$fw qmk compile -kb "zsa/moonlander/$rev" -km tsadoq -j 8 >"$log" 2>&1) ||
        { grep -i error "$log" >&2; exit 1; }
    mv "$fw/zsa_moonlander_${rev}_tsadoq.bin" "$here/out/moonlander-$rev.bin"
done
ls -l "$here"/out/*.bin
