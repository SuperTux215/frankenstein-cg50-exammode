<div align="center">

# Frankenstein

**The fx-CG100's apps, sewn onto an fx-CG50.**

</div>

Frankenstein is [CG100+](https://github.com/PointOfPressure/cg100-plus) by PointOfPressure, brought
back to life on the fx-CG50. CG100+ redraws the fx-CG100's OS as an add-in: its HOME screen, its apps
(Calculate, Equation, Distribution, Statistics, Graph&Table, Recursion…) and, on top of them, exact
answers, step-by-step Working and A-level setups. Frankenstein runs that same add-in on the CG50: a
CG100 body with CG50 parts.

- It runs from the CG50's own MENU like any add-in. The CG50's MENU and Run-Matrix are not changed:
  the CG100 world is inside the add-in.
- No jailbreak: the CG50 runs add-ins as they are.
- The text is drawn in the CG50's own fonts, read from the calculator at run time, so it is close to
  the CG100 but not pixel for pixel. Icons, tabs and panels are CG100+'s own pictures.
- The same `.g3a` still runs on the fx-CG100 as CG100+ did.

Status: early. In the fx-CG50 emulator (OS 3.60) HOME, Calculate (exact answers, √, fractions, the
Tools menu) work. **Not tried on a real calculator yet.** The Catalog's item names and some
Distribution labels are read from the CG100's OS in CG100+, so on the CG50 they show "?" until we
write our own.

## Keys

The CG100's keyboard is not the CG50's. Frankenstein reads the CG50's keys and gives the apps the
CG100 keys they stand for:

| CG100 | fx-CG50 |
|---|---|
| HOME | MENU |
| BACK | EXIT |
| OK | F6 (EXE works wherever the CG100 takes OK or EXE) |
| previous / next tab | F1 / F2 |
| page up / down | F3 / F4 |
| CATALOG | F5, or SHIFT 4 |
| TOOLS | OPTN |
| VARIABLE | VARS |
| SETTINGS | SHIFT MENU (SET UP) |
| FORMAT | F⇔D |

The CG50's own SHIFT and ALPHA meanings are kept: SHIFT x² is √, SHIFT ln is eˣ, SHIFT ^ is ˣ√,
SHIFT ×10ˣ is π, SHIFT (−) is Ans, log, ln, (−) and → type what they say, and the ALPHA letters are
where the CG50 prints them. On HOME, XθT, log, ln… open apps A, B, C… as on the CG50's MENU.
Emergency exit from anywhere: hold SHIFT + 7 + 3 + AC/ON for 2 s.

## Build

    tools/get-toolchain.sh          # prebuilt toolchain (Linux x86_64), the same as CG100+'s
    ./build.sh cgos                 # -> cgos/FRANKEN.g3a
    cgos/sim/build.sh               # PC simulator (the fx-CG100 side), cgos/sim/build/sim

Copy `FRANKEN.g3a` to the calculator's storage memory (USB, "USB Flash"), then MENU, Frankenstein.

What changed for the CG50 and why: [docs/FRANKENSTEIN.md](docs/FRANKENSTEIN.md). CG100+'s own
README (features, screenshots): [docs/CG100PLUS_README.md](docs/CG100PLUS_README.md).

## Licence

LGPL-3.0-or-later, as CG100+. Exceptions (lib/tlb is GPL-2.0, CASIO screen assets, fonts and OS
images not included) are in [NOTICE.md](NOTICE.md). CG100+ is © PointOfPressure and contributors.
Not affiliated with or endorsed by CASIO.
