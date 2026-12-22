#!/usr/bin/env bash
# Flash out/moonlander-reva.bin, or the file given, from macOS. Waits up to 15 minutes for reset mode.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
file=${1:-$here/out/moonlander-reva.bin}
serial() { ioreg -p IOUSB -l -w0 | grep -A25 'Moonlander Mark I' | sed -nE 's/.*"USB Serial Number" = "([^"]+)".*/\1/p' | head -1; }

dfu-suffix -c "$file" >/dev/null
echo "Now: $(serial). Hold Nav and press the top right key, or press the reset button."
for ((i = 0; i < 900; i++)); do
    dfu-util -l 2>/dev/null | grep -q 'Found DFU: \[0483:df11\]' && break
    sleep 1
done
((i < 900)) || { echo "no keyboard in reset mode, nothing flashed" >&2; exit 2; }
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D "$file" || true
for ((i = 0; i < 30; i++)); do
    now=$(serial || true)
    [[ -n $now ]] && { echo "Keyboard is back: $now"; exit 0; }
    sleep 1
done
echo "the keyboard did not come back" >&2
exit 1
