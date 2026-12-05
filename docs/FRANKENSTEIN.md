# Frankenstein: CG100+ on the fx-CG50

What differs from CG100+ and why. Everything is chosen at run time by `cg_cg50` (lib/sys.c,
`gint[HWCALC] == HWCALC_FXCG50`), so the same `.g3a` still runs on the fx-CG100.

## Start-up (lib/sys.c)

- `cg_init()` accepts an fx-CG50 on any OS 03.xx (the version string at 0x80020020).
- No MPM page pinning (`lib/tlb`): that works around the CG100's MPM loader. On the CG50 the OS maps
  add-in pages itself and gint handles the misses.
- No remote link (cg100-remote's USB protocol) yet.
- The kill chord reads SHIFT from the CG50's matrix (row 8, not 7).

## Memory

gint's own heap on the CG50 is about 650 KB (`_uram` and `_ostk`); CG100+ expects ~6 MiB (pictures
unpacked at start, history, CAS). While an add-in runs, file calls included, the OS never writes
physical RAM 0x0C1E0000–0x0C7FFFFF (casio-cg50's RAM survey: its wiki `memory-map.md`). The OS
zero-fills 0x0C1E0000–0x0C4DFFFF when it launches an app and never touches the rest. Of that range,
0x8C1E0000–0x8C780000 (5760 KB, P1) becomes the default arena `cg50ram`, and the last 512 KB is
main()'s stack. Checked on OS 3.60 only.

The stack: gint leaves an add-in the OS's 16 KB at 0x8C1DC000–0x8C1E0000, with gint's own heap
(`_uram`) right below it. CG100+ goes deeper (60 KB seen in the CAS), so the stack ran into the heap
and wrote over whatever was there: a history line went blank after a `sin(` line, then a crash. On
the CG50, `__wrap_main()` (lib/sys.c; cg100.cmake links with `-Wl,--wrap=main`) runs main() on
0x8C780000–0x8C800000 instead. On the fx-CG100 it calls main() as before. To see how deep it goes,
casio-cg50's emulator probe paints a range and reports the deepest write
(`FRANKEN_STACK=8C780000-8C7FFF00`).

## Keys (lib/keys.c)

The apps only know fx-CG100 key codes. On the CG50, `scan()` reads the CG50's matrix and builds the
CG100 matrix it stands for:

- One-to-one keys (held keys and repeat still work): the table `direct()`.
- CG50 keys the CG100 types with SHIFT (log = SHIFT x², ln = SHIFT eˣ, (−) = SHIFT −, → = SHIFT XθT)
  become a short sequence, one scan down and one scan up per key.
- SHIFT and ALPHA are followed (`press_cg50()`), so CG50 combinations keep their CG50 meaning:
  `seq_shift()` lists what SHIFT + key becomes. A sequence that starts with SHIFT first cancels the
  shift the app has already seen.
- The ALPHA letters A–L sit on the same matrix codes on both keyboards (XθT..→ on the CG50, XTT..)
  on the CG100), so in ALPHA mode those keys pass through unchanged. `cg_keys_letters` does the
  same on HOME, where they are the app badges.

## Fonts (cgos/src/osfont.c, math2d.c)

CG100+ reads the CG100 OS's fonts from flash. The CG50's OS has a glyph lookup syscall for each of
its fonts, `void const *glyph(unsigned short code, unsigned short *width)`, `code` = c or
lead << 8 | c. They only read the fonts in flash (no OS RAM), so they are called directly from
gint, through the syscall table whose address is at 0x8002007C, with no world switch. The fonts
are the same on OS 3.60, 3.80 and 3.81.

| syscall | font | rows | used for |
|---|---|---|---|
| 0x1E8 | 18 × 24, 3 bytes a row, advance 18 | 24 | OSF_MATH, maths input and results |
| 0x1E9 | mini, proportional | 18 | OSF_MENU, OSF_BOLD (drawn twice), small maths (in 12 px cells) |
| 0x1EA | small | 11 | OSF_SMALL |
| 0x1EB | small bold | 11 | OSF_SERIF |
| 0xD06 | narrow, codes up to 0x7F | 16 | OSF_NARROW |

Rows run top down, leftmost pixel in the MSB, 1 byte a row up to 8 wide, else 2. The small fonts
give E6FB's glyph for every E6 code but FB..FE, so those count as missing. A missing glyph falls
back to the mini font. Glyphs no CG50 font has: italic x and y and the ×10 mark are built from
ones it does have, and the Catalog History's pin (E6EA) is our own 10 × 18 drawing in osfont.c.

## OS strings (cgos/src/osnames.c)

CG100+ reads the Catalog's item names, its category names and Distribution's View Window and Input
Descriptions lines from the CG100's OS (`os_str()` in catalog.c and dist.c). On the CG50 `os_str()`
looks the address up in osnames.c instead: the same text, typed by hand in Casio's character codes,
because a label is also typed into the line and read by the evaluator. The Catalog's come from
upstream's own lists in cgos/tools/mkcatalog.py (the ones it made catalog_data.h from), and agree
with the real OS's frames in cgos/tests. Strings no frame shows are marked "unconfirmed".

## Not done yet

- Distribution's Input Descriptions other than Normal's (and "No Data" in the Catalog) are our own
  wording: no frame of the real OS shows them.
- Backlight (lib/backlight.c drives the CG100's display controller): off on the CG50.
- Never run on a real fx-CG50 yet.
