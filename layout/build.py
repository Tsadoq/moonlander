#!/usr/bin/env python3
"""Draw keymap/keymap.c: one SVG per layer for the README and out/layout.html. Fails on a key it cannot name."""
import json, re
from html import escape
from pathlib import Path

here = Path(__file__).resolve().parent
NAMES = {
    "_______": "", "KC_GRV": "`", "KC_EQL": "=", "KC_BSLS": "\\", "KC_SCLN": ";", "KC_QUOT": "'", "KC_MINS": "-", "KC_UNDS": "_",
    "KC_COMM": ",", "KC_DOT": ".", "KC_SLSH": "/", "KC_AMPR": "&", "KC_EXLM": "!", "KC_LCBR": "{", "KC_RCBR": "}", "KC_RABK": ">",
    "KC_LABK": "<", "KC_ASTR": "*", "KC_LPRN": "(", "KC_RPRN": ")", "KC_DQUO": '"', "KC_PLUS": "+", "KC_PIPE": "pipe", "KC_TILD": "~",
    "KC_LBRC": "[", "KC_RBRC": "]", "KC_ESC": "Esc", "KC_TAB": "Tab", "KC_SPC": "Space", "KC_BSPC": "Bksp", "KC_ENT": "Enter",
    "KC_DEL": "Del", "KC_LSFT": "Shift", "KC_RSFT": "Shift", "KC_LALT": "Alt", "KC_MEH": "Meh", "KC_HYPR": "Hyper",
    "KC_LEFT": "←", "KC_DOWN": "↓", "KC_UP": "↑", "KC_RGHT": "→", "KC_PGDN": "Page ↓", "KC_PGUP": "Page ↑",
    "KC_BRID": "Bright −", "KC_BRIU": "Bright +", "KC_MPRV": "Prev track", "KC_MNXT": "Next track", "KC_VOLD": "Vol −", "KC_VOLU": "Vol +",
    "KC_MUTE": "Mute", "KC_MPLY": "Play", "RGB_TOG": "Lights", "QK_BOOT": "Reset mode", "CW_TOGG": "Caps Word",
    "K_SUPER": "Super", "K_APP": "App", "K_PRINT": "Print", "K_MAC": "Force Mac", "K_LINUX": "Force Ubuntu", "K_AUTO": "Auto mode",
    "K_WLEFT": "Word ←", "K_WRGHT": "Word →", "K_LSTRT": "Line start", "K_LEND": "Line end",
    "ESC_CTL": "Esc|hold Ctrl", "TAB_SYM": "Tab|hold Sym", "MO(NAV)": "Nav", "ACCENTS": "Accent",
    "A_AGRV": "à", "A_AUML": "ä", "A_EACU": "é", "A_EGRV": "è", "A_IGRV": "ì", "A_OGRV": "ò", "A_OUML": "ö", "A_UGRV": "ù", "A_UUML": "ü", "A_SZ": "ß",
}


def name(code):
    plain = re.fullmatch(r"KC_([A-Z0-9]|F\d+)", code)
    return plain[1] if plain else NAMES[code]


layers = []
for body in re.findall(r"LAYOUT_moonlander\((.*?)\n  \)", (here / "../keymap/keymap.c").read_text(), re.S):
    k = [name(c) for c in re.sub(r"\s", "", body).split(",") if c]
    assert len(k) == 72
    left = k[0:7] + k[14:21] + k[28:35] + k[42:48] + k[54:59] + [k[59]] + k[66:69]
    right = k[7:14] + k[21:28] + k[35:42] + k[48:54] + k[61:66] + [k[60]] + k[69:72]
    layers.append({"L": left, "R": right})
assert len(layers) == 4
page = (here / "page.html").read_text().replace("/*LAYERS*/", json.dumps(layers, ensure_ascii=False).replace("<", "\\u003c"))
out = here / "../out/layout.html"
out.parent.mkdir(exist_ok=True)
out.write_text(page.replace('"pipe"', '"\\u007c"'))
print("wrote", out.resolve())

SHIFT = dict(zip("`1234567890=\\;',./", "~!@#$%^&*()+|:\"<>?"))
TITLES = [
    ("typing", "Typing", "Small symbols need Shift", None),
    ("symbols", "Symbols and numbers", "Hold Tab with the right thumb", ("R", 34, "hold")),
    ("navigation", "Navigation and media", "Hold Nav with the left thumb", ("L", 35, "hold")),
    ("accents", "Accents", "Tap Accent, let go, then press a letter", ("R", 7, "tap first")),
]
BOTH = {"Super": "Super", "App": "App", "Print": "Print|screen"}
CSS = """svg{--case:#ccd0da;--key:#fff;--ink:#303446;--none:#dce0e8;--hold:#7287fd;--red:#d20f39;--onred:#fff}
@media(prefers-color-scheme:dark){svg{--case:#11111b;--key:#313244;--ink:#cdd6f4;--none:#1c1c2a;--hold:#b4befe;--red:#f38ba8;--onred:#1e1e2e}}
text{fill:var(--ink);font:500 14px system-ui,'Segoe UI',Helvetica,Arial,sans-serif;text-anchor:middle}
.c{font-size:20px;font-weight:600}.s{font-size:12px}.t{text-anchor:start}.t.c{font-size:22px}
.key{fill:var(--key)}.none{fill:var(--none)}.hold{fill:var(--hold)}.red{fill:var(--red)}.onred{fill:var(--onred)}.onhold{fill:#1e1e2e}"""
U = 62

left, right = [], []
for r in range(3):
    left += [(c, r + (c < 2) / 2) for c in range(7)]
    right += [(c + 1, r + (c > 4) / 2) for c in range(7)]
left += [(c, 3 + (c < 2) / 2) for c in range(6)]
right += [(c + 2, 3 + (c > 3) / 2) for c in range(6)]
left += [(c, 4 + (c < 2) / 2) for c in range(5)]
right += [(c + 3, 4 + (c > 2) / 2) for c in range(5)]
left += [(5, 4.5), (5, 5.5), (6, 5.5), (7, 5.5)]
right += [(1, 4.5), (0, 5.5), (1, 5.5), (2, 5.5)]

for n, (file, title, how, held) in enumerate(TITLES):
    w, h = int(16.6 * U + 32), int(6.5 * U + 74)
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" role="img" aria-label="{title} layer"><style>{CSS}</style>',
         f'<rect width="{w}" height="{h}" rx="18" fill="var(--case)"/><text class="t c" x="20" y="36">{title}</text>',
         f'<text class="t" x="{20 + len(title) * 11.5 + 16}" y="35">{how}</text>']
    for side, places, shift_x in (("L", left, 0), ("R", right, 8.6)):
        for i, (code, (c, r)) in enumerate(zip(layers[n][side], places)):
            code = "|" if code == "pipe" else code
            x, y = 16 + (c + shift_x) * U, 56 + r * U
            main, _, low = (code, "", "") if len(code) < 2 else BOTH.get(code, code).partition("|")
            kind, ink = ("key", "") if main else ("none", "")
            if held and held[:2] == (side, i):
                main, low, kind, ink = layers[0][side][i].partition("|")[0], held[2], "hold", " onhold"
            elif n == 0 and i == 32:
                kind, ink = "red", " onred"
            o.append(f'<rect class="{kind}" x="{x + 2:g}" y="{y + 2:g}" width="{U - 4}" height="{U - 4}" rx="8"/>')
            words = [main] if len(main) < 3 or " " not in main else main.split(" ")
            rows = [(t, "c" if len(t) < 3 and len(words) < 2 else "") for t in words if t]
            if n == 0 and main in SHIFT:
                rows.insert(0, (SHIFT[main], "s"))
            if low:
                rows.append((low, "s"))
            for j, (t, cls) in enumerate(rows):
                o.append(f'<text class="{(cls + ink).strip()}" x="{x + U / 2:g}" y="{y + U / 2 + 5 + (j - (len(rows) - 1) / 2) * 17:g}">{escape(t)}</text>')
    (here / f"{file}.svg").write_text("\n".join(o) + "\n</svg>\n")
print("wrote", *(t[0] + ".svg" for t in TITLES))
