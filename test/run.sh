#!/usr/bin/env bash
# Run the layout in QMK's simulator.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
fw=${QMK_HOME:-$HOME/gits/zsa-qmk-firmware}
dir=$fw/tests/tsadoq_layout
rm -rf "$dir"
cp -R "$here" "$dir"
cp -R "$here/../keymap" "$dir/keymap"
: >"$dir/keymap/version.h"
cd "$fw"
mkdir -p "$here/../out"
make test:tsadoq_layout ALLOW_WARNINGS=yes -j 8 >"$here/../out/test.log" 2>&1 || true
.build/test/tsadoq_layout.elf
