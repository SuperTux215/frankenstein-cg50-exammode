/* CGOS: Casio's fonts, read from the OS image in flash (OS 02.20).

   Proportional fonts: a glyph block and an index of 256 entries
   (offset16, width16), big-endian; (0, 0) = no glyph. A glyph is `rows`
   rows of 1 byte (width <= 8) or 2 bytes (wider), leftmost pixel in the
   MSB. The width is also the advance.

   OSF_MATH: fixed cells of 24 rows x 3 bytes (72 bytes) at 0x8049b184 + 72 n,
   drawn with column 0 at the pen and row 0 at the top of the 24 px line;
   advance 18 px. The cell for a Casio code comes from the OS's own lookup
   (0x80076558): one-byte codes 0x00-0xD8 are cells 0-216; two-byte codes
   are first cell + second byte, with E7 -> 218, E6 -> 394, E5 -> 649,
   7F -> 903 (found and checked by the glyph survey, osdata/glyphs/REPORT.md).

   Offsets found in the OS image and checked pixel for pixel against the
   emulator: see ~/dev/cg100/CG100-KNOWLEDGE.md (laptop). */
#include "osfont.h"
#include "cost.h"
#include "cg.h"
#include <gint/display.h>
#include <stddef.h>

typedef struct { uint32_t data, index; uint8_t rows; } propfont_t;

static propfont_t const fonts[] = {
    [OSF_MENU]   = { 0x804b4e1c, 0x804b6040, 18 },
    [OSF_BOLD]   = { 0x804baac8, 0x804bb2f0, 18 },
    [OSF_SMALL]  = { 0x804bb718, 0x804bbbb2, 11 },
    [OSF_SERIF]  = { 0x804bccc6, 0x804bd2c0, 11 },
    [OSF_NARROW] = { 0x804bd75c, 0x804bde7c, 16 },
};

/* Two-byte codes in the menu font: lead byte -> the page's own font */
static propfont_t const pages[] = {
    { 0x804b6956, 0x804b8606, 18 },   /* E5 */
    { 0x804b8a06, 0x804ba6c8, 18 },   /* E6 */
    { 0x804baac8, 0x804bb2f0, 18 },   /* E7 */
    { 0x804b6440, 0x804b6506, 18 },   /* 7F */
};

static propfont_t const *page_of(unsigned char lead)
{
    switch(lead) {
    case 0xE5: return &pages[0];
    case 0xE6: return &pages[1];
    case 0xE7: return &pages[2];
    case 0x7F: return &pages[3];
    default:   return NULL;
    }
}

#define MATH_BASE  0x8049b184u
#define MATH_ADV   18

#ifdef M2_HOST
extern uint8_t const *m2_os;      /* simulator: the OS image, file offset = address - 0x80000000 */
static inline uint8_t rd8(uint32_t a) { return m2_os[a - 0x80000000u]; }
#else
static inline uint8_t rd8(uint32_t a) { return *(uint8_t const *)a; }
#endif

static void plot(int x, int y, uint16_t color)
{
    if((unsigned)x < DWIDTH && (unsigned)y < DHEIGHT)
        gint_vram[DWIDTH * y + x] = color;
}

static int prop_char(int x, int y, propfont_t const *f, unsigned c, uint16_t color, int draw)
{
    COST(draw ? COST_GLYPH : COST_MEASURE);
    uint32_t e = f->index + 4 * (c & 0xff);
    int off = (rd8(e) << 8) | rd8(e + 1);
    int w = (rd8(e + 2) << 8) | rd8(e + 3);
    if(!w)
        return 0;
    if(draw) {
        int bpr = (w <= 8) ? 1 : 2;
        uint32_t g = f->data + off;
        for(int r = 0; r < f->rows; r++) {
            unsigned bits = rd8(g + bpr * r);
            if(bpr == 2)
                bits = (bits << 8) | rd8(g + 2 * r + 1);
            int top = 8 * bpr - 1;
            for(int i = 0; i < w; i++)
                if((bits >> (top - i)) & 1)
                    plot(x + i, y + r, color);
        }
    }
    return w;
}

/* Cell of a Casio character at s; *len gets its byte length. -1 if none. */
int math_cell(unsigned char const *s, int *len)
{
    static struct { uint8_t lead; uint8_t last; int16_t first; } const pages[] = {
        { 0xE7, 0xAF, 218 }, { 0xE6, 0xFE, 394 }, { 0xE5, 0xFD, 649 }, { 0x7F, 0xC7, 903 },
    };
    for(unsigned i = 0; i < sizeof pages / sizeof *pages; i++)
        if(s[0] == pages[i].lead) {
            *len = 2;
            return (s[1] <= pages[i].last) ? pages[i].first + s[1] : -1;
        }
    *len = 1;
    return (s[0] <= 0xD8) ? s[0] : -1;
}

static void math_char(int x, int y, int cell, uint16_t color)
{
    COST(COST_GLYPH);
    if(cell < 0)
        return;
    uint32_t g = MATH_BASE + 72 * cell;
    for(int r = 0; r < 24; r++) {
        uint32_t bits = (rd8(g + 3 * r) << 16) | (rd8(g + 3 * r + 1) << 8) | rd8(g + 3 * r + 2);
        if(!bits)
            continue;
        for(int i = 0; i < 24; i++)
            if((bits >> (23 - i)) & 1)
                plot(x + i, y + r, color);
    }
}

#ifndef M2_HOST
static int run50(int x, int y, osfont_t font, uint16_t color, char const *str, int draw);
#endif

static int run(int x, int y, osfont_t font, uint16_t color, char const *s, int draw)
{
#ifndef M2_HOST
    if(cg_cg50)
        return run50(x, y, font, color, s, draw);
#endif
    if(font == OSF_MATH) {
        while(*s) {
            int len, cell = math_cell((unsigned char const *)s, &len);
            if(draw)
                math_char(x, y, cell, color);
            x += MATH_ADV;
            s += len;
        }
        return x;
    }
    propfont_t const *f = &fonts[font];
    for(; *s; s++) {
        propfont_t const *pg = (font == OSF_MENU) ? page_of((unsigned char)*s) : NULL;
        if(pg == &pages[3] && (unsigned char)s[1] == 0x53) {
            /* PFIX2: infinity (7F 53): the menu font's 7F page stops before it; drawn here */
            static uint16_t const inf[6] = { 0x306, 0x489, 0x451, 0x451, 0x489, 0x306 };
            for(int r = 0; draw && r < 6; r++) for(int i = 0; i < 11; i++)
                if((inf[r] >> (10 - i)) & 1) plot(x + i, y + 7 + r, color);
            x += 13;
            s++;
            continue;
        }
        if(pg && s[1]) { s++; x += prop_char(x, y, pg, (unsigned char)*s, color, draw); }
        else x += prop_char(x, y, f, (unsigned char)*s, color, draw);
    }
    return x;
}

//--- fx-CG50 (Frankenstein) ----------------------------------------------------
/* The CG50's OS has a glyph lookup per font, a syscall:
   void const *glyph(unsigned short code, unsigned short *width), code = c or
   lead << 8 | c. They only read the fonts in flash (no OS RAM), so they are
   called straight from gint, no world switch. The fonts are the same on OS
   3.60, 3.80 and 3.81. Bitmaps: rows top down, leftmost pixel in the MSB;
   18x24 font: 3 bytes a row; the others 1 byte a row up to 8 wide, else 2. */
#ifndef M2_HOST
enum { SC_LARGE = 0x1E8, SC_MINI = 0x1E9, SC_SMALL = 0x1EA, SC_SMALL_BOLD = 0x1EB,
       SC_NARROW = 0xD06 };

typedef void const *(*glyph_fn_t)(unsigned short code, unsigned short *width);

static uint8_t const *sc_glyph(int sc, unsigned code, int *w)
{
    static void *const *table;
    if(!table)
        table = *(void *const *const *)0x8002007C;   /* the syscall gate's table */
    unsigned short width = 0;
    void const *p = ((glyph_fn_t)table[sc])(code, &width);
    *w = width;
    return width ? (uint8_t const *)p : NULL;
}

static bool lead50(unsigned char c)
{
    return c == 0x7F || c == 0xE5 || c == 0xE6 || c == 0xE7 || c == 0xF7 || c == 0xF9;
}

/* The mini font's glyph (18 rows): also the small maths font on the CG50 */
uint8_t const *os_mini_glyph(unsigned code, int *w)
{
    return sc_glyph(SC_MINI, code, w);
}

/* A 24 x 24 cell (3 bytes a row) made of mini-font glyphs, from row 3 */
static void compose(uint8_t cell[72], char const *text)
{
    int pen = 1;
    for(; *text; text++) {
        int w;
        uint8_t const *g = sc_glyph(SC_MINI, (unsigned char)*text, &w);
        if(!g) continue;
        int bpr = w <= 8 ? 1 : 2;
        for(int r = 0; r < 18 && r + 3 < 24; r++) {
            unsigned bits = bpr == 1 ? g[r] << 8 : (g[2 * r] << 8) | g[2 * r + 1];
            for(int i = 0; i < w && pen + i < 24; i++)
                if((bits >> (15 - i)) & 1)
                    cell[3 * (r + 3) + (pen + i) / 8] |= 0x80 >> ((pen + i) & 7);
        }
        pen += w;
    }
}

/* The 18 x 24 font's 72-byte cell for a Casio character. The CG50's cells
   for the CG100's italic x, y (E6F0, E6F1) and its x10 mark (E6F4 E6F5)
   are blank: its own italic x (90), y, and "x1" "0" in the mini font. */
uint8_t const *os_large_glyph(unsigned code)
{
    static uint8_t x10[2][72];
    static bool made;
    int w;
    if(code == 0xE6F0) code = 0x90;
    if(code == 0xE6F1) code = 'y';
    if(code == 0xE6F4 || code == 0xE6F5) {
        if(!made) {
            compose(x10[0], "\xA9" "1");
            compose(x10[1], "0");
            made = true;
        }
        return x10[code - 0xE6F4];
    }
    return sc_glyph(SC_LARGE, code, &w);
}

static void draw_rows(int x, int y, uint8_t const *g, int rows, int w, uint16_t color)
{
    int bpr = (w <= 8) ? 1 : 2;
    for(int r = 0; r < rows; r++) {
        unsigned bits = g[bpr * r];
        if(bpr == 2)
            bits = (bits << 8) | g[2 * r + 1];
        int top = 8 * bpr - 1;
        for(int i = 0; bits && i < w; i++)
            if((bits >> (top - i)) & 1)
                plot(x + i, y + r, color);
    }
}

static int prop_char50(int x, int y, osfont_t font, unsigned code, uint16_t color, int draw)
{
    COST(draw ? COST_GLYPH : COST_MEASURE);
    static uint16_t const sc[] = {
        [OSF_MENU] = SC_MINI, [OSF_BOLD] = SC_MINI, [OSF_SMALL] = SC_SMALL,
        [OSF_SERIF] = SC_SMALL_BOLD, [OSF_NARROW] = SC_NARROW,
    };
    int rows = fonts[font].rows, w = 0, dy = 0;
    uint8_t const *g = NULL;
    bool small = font == OSF_SMALL || font == OSF_SERIF;
    /* the small fonts give E6FB's glyph for every E6 code but FB..FE; the
       narrow one has one-byte codes up to 7F only */
    bool has = !(small && (code >> 8) == 0xE6 && (code & 0xFF) < 0xFB)
        && !(font == OSF_NARROW && code > 0x7F);
    if(has)
        g = sc_glyph(sc[font], code, &w);
    if(!g && font == OSF_SERIF)          /* small bold lacks most two-byte codes */
        g = sc_glyph(SC_SMALL, code, &w);
    if(!g && (code == 0xE6F0 || code == 0xE6F1 || code == 0xE6F4 || code == 0xE6F5)) {
        /* italic x, y and the x10 mark: CG100 codes the CG50's proportional fonts lack */
        char const *t = code == 0xE6F0 ? "x" : code == 0xE6F1 ? "y" : code == 0xE6F4 ? "\xA9" : "10";
        int adv = 0;
        for(; *t; t++)
            adv += prop_char50(x + adv, y, font, (unsigned char)*t, color, draw);
        return adv;
    }
    if(!g && font != OSF_MENU && font != OSF_BOLD) {
        /* not in this font: the mini font's, centred on the line */
        g = sc_glyph(SC_MINI, code, &w);
        dy = (rows - 18) / 2;
        rows = 18;
    }
    if(!g && code == 0xE6EA) {
        /* the Catalog History's pin, which no CG50 font has: our own drawing,
           10 x 18 like the mini font's cells */
        static uint8_t const pin[36] = {
            0, 0, 0, 0, 0x1E, 0, 0x1E, 0, 0x1E, 0, 0x1E, 0, 0x3F, 0, 0x7F, 0x80, 0x7F, 0x80,
            0x0C, 0, 0x0C, 0, 0x0C, 0, 0x0C, 0, 0x08, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        };
        g = pin;
        w = 10;
        dy = (rows - 18) / 2;
        rows = 18;
    }
    if(!g)
        return 0;
    if(draw) {
        draw_rows(x, y + dy, g, rows, w, color);
        if(font == OSF_BOLD)            /* the CG50 has no 18-row bold font */
            draw_rows(x + 1, y + dy, g, rows, w, color);
    }
    return w + (font == OSF_BOLD);
}

static int run50(int x, int y, osfont_t font, uint16_t color, char const *str, int draw)
{
    unsigned char const *s = (unsigned char const *)str;
    if(font == OSF_MATH) {
        while(*s) {
            int len;
            math_cell(s, &len);
            if(draw) {
                COST(COST_GLYPH);
                uint8_t const *g = os_large_glyph(len == 2 ? (s[0] << 8 | s[1]) : s[0]);
                for(int r = 0; g && r < 24; r++) {
                    uint32_t bits = (g[3 * r] << 16) | (g[3 * r + 1] << 8) | g[3 * r + 2];
                    for(int i = 0; bits && i < 24; i++)
                        if((bits >> (23 - i)) & 1)
                            plot(x + i, y + r, color);
                }
            }
            x += MATH_ADV;
            s += len;
        }
        return x;
    }
    while(*s) {
        unsigned code = *s++;
        if(lead50(code) && *s)
            code = (code << 8) | *s++;
        x += prop_char50(x, y, font, code, color, draw);
    }
    return x;
}
#endif

int os_text(int x, int y, osfont_t font, uint16_t color, char const *str)
{
    return run(x, y, font, color, str, 1);
}

int os_text_width(osfont_t font, char const *str)
{
    return run(0, 0, font, 0, str, 0);
}

int os_text_height(osfont_t font)
{
    return (font == OSF_MATH) ? 24 : fonts[font].rows;
}
