#!/usr/bin/env bash
# Flash out/moonlander-reva.bin, or the file given, from Linux or macOS. Waits up to 15 minutes for reset mode.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
file=${1:-$here/out/moonlander-reva.bin}
serial() {
    if [[ $(uname -s) == Linux ]]; then
        local d
        for d in /sys/bus/usb/devices/*; do
            [[ -r $d/idVendor && -r $d/product && $(<"$d/idVendor") == 3297 && $(<"$d/product") == *'Moonlander Mark I'* ]] &&
                { cat "$d/serial"; return; }
        done
    else
        ioreg -p IOUSB -l -w0 | grep -A25 'Moonlander Mark I' | sed -nE 's/.*"USB Serial Number" = "([^"]+)".*/\1/p' | head -1
    fi
}

for tool in dfu-suffix dfu-util; do
    command -v "$tool" >/dev/null || { echo "$tool is missing, nothing flashed" >&2; exit 2; }
done
dfu-suffix -c "$file" >/dev/null || { echo "$file is not a firmware file, nothing flashed" >&2; exit 2; }
echo "Now: $(serial). Hold Nav and press the top right key, or press the reset button."
for ((i = 0; i < 900; i++)); do
    [[ $(dfu-util -l 2>/dev/null) == *'Found DFU: [0483:df11]'* ]] && break
    sleep 1
done
((i < 900)) || { echo "no keyboard in reset mode, nothing flashed" >&2; exit 2; }
log=$(mktemp)
trap 'rm -f "$log"' EXIT
# :leave can make dfu-util fail after a good download, so its output decides, not its exit status.
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D "$file" 2>&1 | tee "$log" || true
if ! grep -q 'File downloaded successfully' "$log"; then
    # A progress bar means erasing or writing had started.
    if grep -qE '(Erase|Download)[[:blank:]]+\[' "$log"; then
        echo "the flash stopped part way: the keyboard is still in reset mode and flashing again is safe" >&2
        exit 1
    fi
    echo "the flash failed, nothing flashed" >&2
    exit 2
fi
for ((i = 0; i < 30; i++)); do
    now=$(serial || true)
    [[ -n $now ]] && { echo "Keyboard is back: $now"; exit 0; }
    sleep 1
done
echo "the keyboard did not come back" >&2
exit 1
