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

Status: early alpha. In the fx-CG50 emulator (OS 3.60) HOME, Calculate (exact answers, √,
fractions, trig, equations, the Tools menu and the Catalog) and the other built apps work. **Not
tried on a real calculator yet.**

## Using it on the fx-CG50

**Install:** copy `FRANKEN.g3a` (from [Releases](https://github.com/fxprgm/frankenstein-cg50/releases))
to the calculator's storage memory: connect by USB, choose "USB Flash", copy, eject. Then MENU →
**Frankenstein**. It opens on the CG100's HOME screen.

**Leaving, back to the CG50's MAIN MENU:** go to HOME (MENU), press **OPTN**, then **OK** (F6, EXE
or 1) at "Exit Frankenstein?". Inside Frankenstein the MENU key is the CG100's HOME key, so it does
not take you to the CG50's MAIN MENU on its own.

**If it hangs:** hold **SHIFT + 7 + 3 + AC/ON** together for 2 seconds. That leaves Frankenstein
from anywhere.

### Keys

The CG100 has keys the CG50 lacks (OK, HOME, BACK, TOOLS, CATALOG...). Frankenstein reads the
CG50's keys and gives the apps the CG100 keys they stand for:

| CG100 key | press on the fx-CG50 |
|---|---|
| **OK** | **F6**. EXE works too wherever the CG100 takes OK or EXE |
| HOME | MENU |
| BACK | EXIT |
| TOOLS | OPTN (on HOME: the Exit question) |
| VARIABLE | VARS |
| CATALOG | F5, or SHIFT 4 (CATALOG, as on the CG50) |
| previous / next tab | F1 / F2 |
| page up / down | F3 / F4 |
| SETTINGS | SHIFT MENU (SET UP) |
| FORMAT | F⇔D |

- The CG50's own SHIFT and ALPHA meanings are kept: SHIFT x² is √, SHIFT ^ is ˣ√, SHIFT ln is eˣ,
  SHIFT ×10ˣ is π, SHIFT (−) is Ans, SHIFT . is =; log, ln, (−) and → type what they say, and
  the ALPHA letters are where the CG50 prints them.
- On HOME the apps have badges 1–9 and A, B, C...: the number keys open 1–9 and the keys with the
  ALPHA letters (XθT = A, log = B, ln = C, sin = D...) open A, B, C..., as on the CG50's MAIN MENU.
- In a numbered list or question, the number keys pick an item, as on the CG50.
- Arrows, DEL, AC/ON (clear), EXE and the digit and operator keys are where you expect them.

### Good to know

- The CG50's MAIN MENU and its own apps (Run-Matrix and the rest) are not changed: the CG100's
  world is only inside Frankenstein. Its variables and settings are its own, not the CG50's.
- It saves its settings, variables and history in three files in the storage memory:
  `CG100P.CFG`, `CG100P.VAR` and `CG100P.CAT`. Delete them to start afresh.
- SHIFT AC/ON does not switch the calculator off inside Frankenstein: leave it first.
- The text uses your CG50's own fonts, so it looks close to the CG100, not identical.
- Apps that are "Not built yet" in CG100+ (Python, Spreadsheet...) are not built here either.
  Their screen says "HOME or BACK returns": on the CG50 that is MENU or EXIT.

Found a problem, or tried it on a real CG50? Please open an issue, with your OS version
(SYSTEM → Version) and a photo if you can.

## Build

    tools/get-toolchain.sh          # prebuilt toolchain (Linux x86_64), the same as CG100+'s
    ./build.sh cgos                 # -> cgos/FRANKEN.g3a
    cgos/sim/build.sh               # PC simulator (the fx-CG100 side), cgos/sim/build/sim

What changed for the CG50 and why: [docs/FRANKENSTEIN.md](docs/FRANKENSTEIN.md). CG100+'s own
README (features, screenshots): [docs/CG100PLUS_README.md](docs/CG100PLUS_README.md).

## Licence

LGPL-3.0-or-later, as CG100+. Exceptions (lib/tlb is GPL-2.0, CASIO screen assets, fonts and OS
images not included) are in [NOTICE.md](NOTICE.md). CG100+ is © PointOfPressure and contributors.
Not affiliated with or endorsed by CASIO.
