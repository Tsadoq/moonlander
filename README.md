# Moonlander

One keyboard layout for Linux and macOS, on a [ZSA Moonlander](https://www.zsa.io/moonlander). The keyboard detects which system it is plugged into and changes its modifiers to match, so the same keys move windows, copy and paste on both.

![Typing layer](layout/typing.svg)
![Symbols and numbers layer](layout/symbols.svg)
![Navigation and media layer](layout/navigation.svg)
![Accents layer](layout/accents.svg)

## What changes per system

| Key | Linux | macOS |
| --- | --- | --- |
| `Super` (left red) | `Super`, for Sway | `Ctrl+Option`, for the window manager |
| `App` (right red) | `Ctrl` | `Cmd`, and `Ctrl+Tab` when used with `Tab` |
| `Alt` | `Alt` | `Option` |
| `Word ←` `Word →` | `Ctrl+←` `Ctrl+→` | `Option+←` `Option+→` |
| `Line start` `Line end` | `Home` `End` | `Cmd+←` `Cmd+→` |
| `Print` | `Print` | `Super+Shift+S` |
| Accents | `us(altgr-intl)` layout | Option dead keys of the U.S. and ABC layouts |

The left red key lights up orange on a Mac, blue on Linux and red when the system isn't recognised, which counts as Linux. The right red key is white while a system is forced with `Force Mac` or `Force Ubuntu`; `Auto mode` goes back to detection.

In [Ghostty](https://ghostty.org) on macOS, `ghostty-mac.conf` turns the right `Cmd` into `Ctrl`, so the right red key works in the terminal as on Linux. Load it with `config-file = <path>` in Ghostty's config.

## Build

Needs `arm-none-eabi-gcc` 12, GNU `make` 4, `dfu-util` and the `qmk` Python package, plus ZSA's firmware at the version the build expects:

```sh
git clone -b firmware25 https://github.com/zsa/qmk_firmware ~/gits/zsa-qmk-firmware
cd ~/gits/zsa-qmk-firmware
git checkout 2f7463bddd017600910958528a2632f26bd67a70
git submodule update --init --recursive
```

| Command | Does |
| --- | --- |
| `./build.sh` | Builds `out/moonlander-reva.bin` and `out/moonlander-revb.bin` |
| `test/run.sh` | Presses keys in QMK's simulator and checks what each system receives |
| `./flash.sh [file]` | Flashes the `reva` build, or the file given, from Linux or macOS once the keyboard is in reset mode |
| `layout/build.py` | Redraws the pictures above and `out/layout.html`, a searchable version |

Set `QMK_HOME` if ZSA's firmware is somewhere else. A `reva` keyboard has USB product id `0x1969`, a `revb` has `0x1972`. Flashing from Oryx replaces this layout.

## Releases

A `v*` tag publishes the firmware CI built and tested, with `ghostty-mac.conf`, `flash.sh`, the layer drawings and `SHA256SUMS`. To flash one, with `dfu-util` installed:

```sh
gh release download -R Tsadoq/moonlander -p '*' -D moonlander
cd moonlander
shasum -a 256 -c SHA256SUMS
bash flash.sh moonlander-reva.bin
```

A `revb` keyboard (USB product id `0x1972`) needs `moonlander-revb.bin` instead.

On Linux, `dfu-util` needs permission to open the keyboard, through [ZSA's udev rules](https://github.com/zsa/wally/wiki/Linux-install) or `sudo`.

## License

GPL-2.0-or-later, like [QMK](https://qmk.fm).
