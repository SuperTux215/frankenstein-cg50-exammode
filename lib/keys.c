/* cg: keyboard. Raw matrix reads only (see cg.h for why). */
#include "cg.h"

#include <string.h>

/* Six 16-bit words; word i holds row 2i+1 (high byte) and row 2i (low byte);
   bit c of a row is column c. Reading has no side effect. */
#define KEYSC ((volatile uint16_t *)0xa44b0000)

#define REPEAT_FIRST_MS 350
#define REPEAT_NEXT_MS  60

static uint8_t g_now[12], g_prev[12];
static int g_rep_code = -1;
static uint32_t g_rep_at;
static bool g_rep_fire;

/* remote.c: keys held from the laptop, and the poll that updates them */
extern uint8_t cg_remote_rows[12];
void cg_remote_poll(void);

//--- fx-CG50 (Frankenstein) ----------------------------------------------------
/* The rest of the add-in only knows fx-CG100 key codes. On the fx-CG50 the
   scan below reads the CG50 matrix and hands on the CG100 matrix it stands
   for: most keys map one to one (held keys and repeat still work), a few CG50
   keys become a short CG100 sequence (log is SHIFT x² on the CG100), and the
   CG50's SHIFT/ALPHA meanings are kept by following those two keys. */

enum {
    P_F1 = 0x91, P_F2, P_F3, P_F4, P_F5, P_F6,
    P_SHIFT = 0x81, P_OPTN, P_VARS, P_MENU, P_LEFT, P_UP,
    P_ALPHA = 0x71, P_SQUARE, P_POWER, P_EXIT, P_DOWN, P_RIGHT,
    P_XOT = 0x61, P_LOG, P_LN, P_SIN, P_COS, P_TAN,
    P_FRAC = 0x51, P_FD, P_LEFTP, P_RIGHTP, P_COMMA, P_ARROW,
    P_0 = 0x11, P_DOT, P_EXP, P_NEG, P_EXE, P_4 = 0x31, P_AC = 0x07,
};

/* One to one: CG50 code -> CG100 code. Keys not listed are the same on both
   (digits, + - × ÷, DEL, ., ×10^x, EXE, AC). 0 = no key. */
static uint8_t direct(int p)
{
    switch(p) {
    case P_F1: return K_PREVTAB;   case P_F2: return K_NEXTTAB;
    case P_F3: return K_PGUP;      case P_F4: return K_PGDOWN;
    case P_F5: return K_CATALOG;   case P_F6: return K_OK;
    case P_SHIFT: return K_SHIFT;  case P_OPTN: return K_TOOLS;
    case P_VARS: return K_VARIABLE; case P_MENU: return K_HOME;
    case P_LEFT: return K_LEFT;    case P_UP: return K_UP;
    case P_ALPHA: return K_ALPHA;  case P_SQUARE: return K_SQUARE;
    case P_POWER: return K_POW;    case P_EXIT: return K_BACK;
    case P_DOWN: return K_DOWN;    case P_RIGHT: return K_RIGHT;
    case P_XOT: return K_XTT;
    case P_SIN: return K_SIN;      case P_COS: return K_COS;      case P_TAN: return K_TAN;
    case P_FRAC: return K_FRAC;    case P_FD: return K_FORMAT;
    case P_LEFTP: return K_LPAR;   case P_RIGHTP: return K_RPAR;  case P_COMMA: return K_COMMA;
    case P_LOG: case P_LN: case P_ARROW: case P_NEG: return 0;   /* sequences */
    case P_AC: return K_AC;
    default: return (p & 15) <= 6 && (p >> 4) <= 4 ? p : 0;
    }
}

/* CG50 keys typed as a CG100 sequence. */
static uint8_t const *seq_plain(int p)
{
    static uint8_t const log_[] = { K_SHIFT, K_SQUARE, 0 }, ln_[] = { K_SHIFT, K_EXP, 0 },
        arrow_[] = { K_SHIFT, K_XTT, 0 }, neg_[] = { K_SHIFT, K_MINUS, 0 };
    switch(p) {
    case P_LOG: return log_;  case P_LN: return ln_;
    case P_ARROW: return arrow_; case P_NEG: return neg_;
    default: return NULL;
    }
}

/* After the CG50's SHIFT (which the add-in has already seen as CG100 SHIFT):
   the CG100 keys that give the CG50's shifted function. Starting with K_SHIFT
   means "cancel the shift first". */
static uint8_t const *seq_shift(int p)
{
    static uint8_t const sqrt_[] = { K_SHIFT, K_SQRT, 0 }, epow_[] = { K_SHIFT, K_EXP, 0 },
        nroot_[] = { K_SQRT, 0 }, setup_[] = { K_SHIFT, K_SETTINGS, 0 },
        catalog_[] = { K_SHIFT, K_CATALOG, 0 }, quit_[] = { K_SHIFT, K_HOME, 0 },
        pi_[] = { K_7, 0 }, angle_[] = { K_8, 0 }, i_[] = { K_9, 0 }, eq_[] = { K_LPAR, 0 },
        ans_[] = { K_SHIFT, K_ALPHA, K_FORMAT, 0 },
        log_[] = { K_SHIFT, K_SHIFT, K_SQUARE, 0 }, arrow_[] = { K_SHIFT, K_SHIFT, K_XTT, 0 };
    switch(p) {
    case P_SQUARE: return sqrt_;   /* √ */
    case P_LN: return epow_;       /* e^x */
    case P_POWER: return nroot_;   /* x√ */
    case P_MENU: return setup_;    /* SET UP */
    case P_4: return catalog_;     /* CATALOG */
    case P_EXIT: return quit_;     /* QUIT */
    case P_EXP: return pi_;        /* π */
    case P_XOT: return angle_;     /* ∠ */
    case P_0: return i_;           /* i */
    case P_DOT: return eq_;        /* = */
    case P_NEG: return ans_;       /* Ans */
    case P_LOG: return log_;       /* (10^x: none on the CG100) log */
    case P_ARROW: return arrow_;
    default: return NULL;
    }
}

static uint8_t g_phys_prev[12];
static uint8_t g_over[256];          /* per held CG50 key: 0 direct, 0xff nothing, else a CG100 code */
static uint8_t g_seq[8];             /* CG100 keys still to type, one scan down, one scan up */
static int g_seq_len, g_seq_pos;
static bool g_shift, g_alpha, g_alock;
bool cg_keys_letters;

static void set_key(uint8_t rows[12], int code)
{
    int row = code >> 4, col = 7 - (code & 15);
    if(row < 12 && col >= 0 && col < 8)
        rows[row] |= 1 << col;
}

static void queue(uint8_t const *seq)
{
    g_seq_len = 0;
    for(; *seq && g_seq_len < (int)sizeof g_seq; seq++)
        g_seq[g_seq_len++] = *seq;
    g_seq_pos = 0;
}

static void press_cg50(int p)
{
    uint8_t const *seq;
    if(p == P_SHIFT) {
        g_shift = !g_shift;
        return;
    }
    if(p == P_ALPHA) {
        if(g_shift) { g_alock = true; g_alpha = false; }
        else if(g_alpha || g_alock) g_alpha = g_alock = false;
        else g_alpha = true;
        g_shift = false;
        return;
    }
    /* ALPHA letters A-L sit on the same matrix codes on both keyboards */
    bool letter = p >= 0x51 && p <= 0x66 && (p & 15) >= 1 && (p & 15) <= 6;
    if(letter && cg_keys_letters) {
        g_over[p] = p;
        return;
    }
    if((g_alpha || g_alock) && !g_shift && letter) {
        g_over[p] = p;
        g_alpha = false;
        return;
    }
    if(g_shift && (seq = seq_shift(p))) {
        queue(seq);
        g_over[p] = 0xff;
    }
    else if((seq = seq_plain(p))) {
        queue(seq);
        g_over[p] = 0xff;
    }
    g_shift = false;
    if(!g_alock) g_alpha = false;
    if(p == P_EXE || p == P_EXIT || p == P_MENU || p == P_AC)
        g_alpha = g_alock = false;
}

static void scan_cg50(uint8_t rows[12])
{
    uint8_t phys[12];
    for(int i = 0; i < 6; i++) {
        uint16_t w = KEYSC[i];
        phys[2 * i] = w & 0xff;
        phys[2 * i + 1] = w >> 8;
    }
    for(int row = 0; row < 12; row++) {
        uint8_t fresh = phys[row] & ~g_phys_prev[row];
        uint8_t gone = g_phys_prev[row] & ~phys[row];
        for(int col = 0; col < 8; col++) {
            int p = (row << 4) | (7 - col);
            if((gone >> col) & 1) g_over[p] = 0;
            if((fresh >> col) & 1) press_cg50(p);
        }
    }
    memcpy(g_phys_prev, phys, sizeof phys);

    memset(rows, 0, 12);
    if(g_seq_pos < 2 * g_seq_len) {
        /* even steps: the key down; odd steps: everything up */
        if(!(g_seq_pos & 1))
            set_key(rows, g_seq[g_seq_pos >> 1]);
        g_seq_pos++;
        return;
    }
    for(int row = 0; row < 12; row++)
        for(int col = 0; col < 8; col++) {
            if(!((phys[row] >> col) & 1)) continue;
            int p = (row << 4) | (7 - col);
            int k = g_over[p] ? (g_over[p] == 0xff ? 0 : g_over[p]) : direct(p);
            if(k) set_key(rows, k);
        }
}

static void scan(uint8_t rows[12])
{
    cg_remote_poll();
    if(cg_cg50) {
        scan_cg50(rows);
        for(int i = 0; i < 12; i++)
            rows[i] |= cg_remote_rows[i];
        return;
    }
    for(int i = 0; i < 6; i++) {
        uint16_t w = KEYSC[i];
        rows[2 * i] = (w & 0xff) | cg_remote_rows[2 * i];
        rows[2 * i + 1] = (w >> 8) | cg_remote_rows[2 * i + 1];
    }
}

static bool in(uint8_t const rows[12], int code)
{
    int row = code >> 4, col = 7 - (code & 15);
    if(code < 0 || row > 11 || col < 0 || col > 7)
        return false;
    return (rows[row] >> col) & 1;
}

void keys_update(void)
{
    memcpy(g_prev, g_now, sizeof g_now);
    scan(g_now);

    int pressed = key_any_pressed();
    uint32_t now = cg_ms();
    g_rep_fire = false;
    if(pressed >= 0) {
        g_rep_code = pressed;
        g_rep_at = now + REPEAT_FIRST_MS;
    }
    else if(g_rep_code >= 0) {
        if(!in(g_now, g_rep_code))
            g_rep_code = -1;
        else if((int32_t)(now - g_rep_at) >= 0) {
            g_rep_fire = true;
            g_rep_at = now + REPEAT_NEXT_MS;
        }
    }
}

bool key_down(int code)
{
    return in(g_now, code);
}

bool key_pressed(int code)
{
    return in(g_now, code) && !in(g_prev, code);
}

bool key_released(int code)
{
    return !in(g_now, code) && in(g_prev, code);
}

bool key_repeat(int code)
{
    return key_pressed(code) || (g_rep_fire && code == g_rep_code);
}

int key_any_pressed(void)
{
    for(int row = 0; row < 12; row++) {
        uint8_t fresh = g_now[row] & ~g_prev[row];
        if(!fresh)
            continue;
        for(int col = 0; col < 8; col++)
            if((fresh >> col) & 1)
                return (row << 4) | (7 - col);
    }
    return -1;
}

bool key_any_down(void)
{
    uint8_t rows[12];
    scan(rows);
    for(int i = 0; i < 12; i++)
        if(rows[i])
            return true;
    return false;
}

int key_wait_timeout(int ms)
{
    uint32_t t0 = cg_ms();
    while(1) {
        keys_update();
        int code = key_any_pressed();
        if(code >= 0)
            return code;
        if(g_rep_fire)
            return g_rep_code;
        if((int)(cg_ms() - t0) >= ms)
            return -1;
        cg_sleep_ms(8);
    }
}

int key_wait(void)
{
    while(1) {
        keys_update();
        int code = key_any_pressed();
        if(code >= 0)
            return code;
        if(g_rep_fire)
            return g_rep_code;
        cg_sleep_ms(8);
    }
}

void key_wait_release(void)
{
    /* Three clean scans in a row; bounded so a stuck key cannot hang us. */
    int clean = 0;
    for(int polls = 0; polls < 300 && clean < 3; polls++) {
        clean = key_any_down() ? 0 : clean + 1;
        cg_sleep_ms(10);
    }
    scan(g_now);
    memcpy(g_prev, g_now, sizeof g_now);
    g_rep_code = -1;
}

char const *key_name(int code)
{
    static struct { uint8_t code; char const *name; } const names[] = {
        { K_ON, "ON" }, { K_HOME, "HOME" }, { K_PREVTAB, "PREV TAB" }, { K_UP, "UP" },
        { K_NEXTTAB, "NEXT TAB" }, { K_PGUP, "PAGE UP" }, { K_SETTINGS, "SETTINGS" },
        { K_BACK, "BACK" }, { K_LEFT, "LEFT" }, { K_OK, "OK" }, { K_RIGHT, "RIGHT" },
        { K_PGDOWN, "PAGE DOWN" }, { K_SHIFT, "SHIFT" }, { K_ALPHA, "ALPHA" },
        { K_VARIABLE, "VARIABLE" }, { K_DOWN, "DOWN" }, { K_CATALOG, "CATALOG" },
        { K_TOOLS, "TOOLS" }, { K_XTT, "x" }, { K_FRAC, "FRACTION" }, { K_SQRT, "√" },
        { K_POW, "^" }, { K_SQUARE, "x²" }, { K_EXP, "e^x" }, { K_COMMA, "," },
        { K_SIN, "sin" }, { K_COS, "cos" }, { K_TAN, "tan" }, { K_LPAR, "(" },
        { K_RPAR, ")" }, { K_7, "7" }, { K_8, "8" }, { K_9, "9" }, { K_DEL, "DEL" },
        { K_4, "4" }, { K_5, "5" }, { K_6, "6" }, { K_MUL, "×" }, { K_DIV, "÷" },
        { K_1, "1" }, { K_2, "2" }, { K_3, "3" }, { K_PLUS, "+" }, { K_MINUS, "−" },
        { K_0, "0" }, { K_DOT, "." }, { K_EXP10, "×10^x" }, { K_FORMAT, "FORMAT" },
        { K_EXE, "EXE" }, { K_AC, "AC" },
    };
    for(unsigned i = 0; i < sizeof names / sizeof *names; i++)
        if(names[i].code == code)
            return names[i].name;
    return "?";
}
