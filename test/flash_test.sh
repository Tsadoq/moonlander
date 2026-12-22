#!/usr/bin/env bash
# Run flash.sh against fake tools and a fake sysfs. Nothing real is flashed: PATH holds no real dfu-util.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd)
w=$(mktemp -d "${TMPDIR:-/tmp}/flash.XXXXXX")
trap 'rm -rf "$w"' EXIT
sys=$w/sys fakes=$w/fakes
mkdir "$fakes"
for tool in cat dirname grep head mkdir mktemp rm sed tee; do ln -s "$(command -v "$tool")" "$fakes/$tool"; done
sed "s|/sys/bus/usb/devices|$sys|g" "$here/../flash.sh" >"$w/flash.sh"
grep -qF "$sys" "$w/flash.sh" || { echo "flash.sh no longer reads the sysfs path this test replaces" >&2; exit 1; }
echo firmware >"$w/good.bin"
echo junk >"$w/junk.bin"

cat >"$fakes/uname" <<'F'
#!/bin/sh
echo "$FAKE_OS"
F
cat >"$fakes/sleep" <<'F'
#!/bin/sh
F
cat >"$fakes/dfu-suffix" <<'F'
#!/bin/sh
grep -q firmware "$2"
F
cat >"$fakes/ioreg" <<'F'
#!/bin/sh
[ -d "$FAKE_SYS/2-4" ] && printf '  +-o Moonlander Mark I@01\n      "USB Serial Number" = "tsadoq/1"\n'
F
# Prints what dfu-util 0.11 prints. The keyboard leaves USB when the download starts.
cat >"$fakes/dfu-util" <<'F'
#!/bin/sh
if [ "$1" = -l ]; then
    [ "$FAKE_MODE" = noreset ] || echo 'Found DFU: [0483:df11] ver=2200'
    exit 0
fi
echo "$*" >>"$FAKE_CALLS"
rm -rf "$FAKE_SYS/2-4"
back() {
    mkdir "$FAKE_SYS/2-4"
    echo 3297 >"$FAKE_SYS/2-4/idVendor"; echo 'Moonlander Mark I' >"$FAKE_SYS/2-4/product"; echo tsadoq/1 >"$FAKE_SYS/2-4/serial"
}
bar() { printf '\r%s\t[=====     ] %s%%  100 bytes' "$1" "$2"; }
start() { echo 'Downloading element to address = 0x08000000, size = 61492'; }
written() {
    start; bar 'Erase   ' 100; printf '\nErase    done.\n'; bar Download 100; printf '\nDownload done.\n'
    echo 'File downloaded successfully'
}
failed() { echo "dfu-util: $1" >&2; exit 74; }
case $FAKE_MODE in
    good) written; back ;;
    leave) written; back; failed 'Error during download get_status' ;;
    lost) written ;;
    refused) failed 'Cannot set alternate interface' ;;
    replugged) back; failed 'Cannot set alternate interface' ;;
    erasing) start; bar 'Erase   ' 40; back; failed 'Error during special command "ERASE_PAGE" download' ;;
    writing) start; bar Download 40; back; failed 'Failed to write whole chunk' ;;
esac
F
chmod +x "$fakes/uname" "$fakes/sleep" "$fakes/dfu-suffix" "$fakes/ioreg" "$fakes/dfu-util"

device() {
    mkdir -p "$sys/$1"
    echo "$2" >"$sys/$1/idVendor"; echo "$3" >"$sys/$1/product"; echo "$4" >"$sys/$1/serial"
}
failures=0
# run <name> <os> <mode> <exit> <downloads> <text in the output> [file]
run() {
    local out got calls
    rm -rf "$sys"
    mkdir -p "$sys/1-1:1.0"
    device 1-1 046d Mouse other
    # A second ZSA keyboard is always plugged in, and listed first.
    device 1-2 3297 Voyager voyager/1
    device 2-4 3297 'Moonlander Mark I' tsadoq/1
    : >"$w/calls"
    out=$(env -i PATH="$fakes" FAKE_OS="$2" FAKE_MODE="$3" FAKE_SYS="$sys" FAKE_CALLS="$w/calls" \
        /bin/bash "$w/flash.sh" "${7:-$w/good.bin}" 2>&1)
    got=$?
    calls=$(grep -c -- '-D ' "$w/calls")
    if [[ $got == "$4" && $calls == "$5" && $out == *"$6"* ]]; then
        echo "ok   $2: $1"
    else
        echo "FAIL $2: $1: exit $got (want $4), downloads $calls (want $5), want text: $6"
        tr '\r' '\n' <<<"$out" | sed 's/^/     /'
        failures=$((failures + 1))
    fi
}

for os in Linux Darwin; do
    run "names the keyboard before flashing" $os good 0 1 "Now: tsadoq/1."
    run "good flash" $os good 0 1 "Keyboard is back: tsadoq/1"
    run "dfu-util's output stays visible" $os good 0 1 "Download done."
    run "leave request fails after a good download" $os leave 0 1 "Keyboard is back: tsadoq/1"
    run "keyboard does not come back" $os lost 1 1 "did not come back"
    run "download fails" $os refused 2 1 "the flash failed, nothing flashed"
    run "download fails, then a replug" $os replugged 2 1 "the flash failed, nothing flashed"
    run "stops while erasing" $os erasing 1 1 "still in reset mode and flashing again is safe"
    run "stops while writing" $os writing 1 1 "still in reset mode and flashing again is safe"
done
run "nothing in reset mode" Linux noreset 2 0 "no keyboard in reset mode, nothing flashed"
run "not a firmware file" Linux good 2 0 "is not a firmware file, nothing flashed" "$w/junk.bin"
for tool in dfu-util dfu-suffix; do
    mv "$fakes/$tool" "$w/hidden"
    run "$tool is missing" Linux good 2 0 "$tool is missing, nothing flashed"
    mv "$w/hidden" "$fakes/$tool"
done

((failures == 0)) || { echo "$failures failed" >&2; exit 1; }
