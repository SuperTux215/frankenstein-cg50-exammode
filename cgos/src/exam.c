/* Exam Mode: a pink border round the whole screen while it is on, and kept
   across restarts (CG100P.CFG, bit 1 of the Full Screen byte). The border is
   the room between the OS's 384 x 216 and the 396 x 224 panel that Full
   Screen would use: 6 px each side and 8 px at the bottom. While it is on
   the frame is at the top edge (OS_Y in os.h) and Full Screen is off. */
#include "os.h"
#include "apps.h"
#include "osfont.h"
#include "settings.h"

#define EXAM_PINK  0xfb56       /* RGB565 of (255, 105, 180) */
#define BORDER_SIDE   ((DWIDTH - OS_W) / 2)     /* 6 */
#define BORDER_BOTTOM (DHEIGHT - OS_H)          /* 8 */

bool os_exam;
bool os_exam_full_pref;

void os_exam_set(bool on)
{
    if(on == os_exam) return;
    if(on) {
        os_exam_full_pref = os_full_screen;
        os_full_screen = false;
    }
    else
        os_full_screen = os_exam_full_pref;
    os_exam = on;
}

/* The flashing "R" in the status bar's right end (blue, 9 x 12, at x 343, y 6 of
   the panel: the frame is at the top in Exam Mode). It is lit for half of every
   BLINK_MS * 2 (keywait.c redraws it while the calculator waits for a key). The
   simulator has no clock: it is always lit there. */
#define BLINK_MS 500
#define EXAM_BLUE 0x1a3a        /* RGB565 of (30, 70, 210) */
#define R_X 343
#define R_Y 6
static uint16_t const r_rows[12] = { 0x1fc, 0x1fe, 0x186, 0x186, 0x186, 0x1fc,
                                     0x1f8, 0x19c, 0x18e, 0x186, 0x187, 0x183 };   /* 9 bits each */
static bool lit;            /* what the last border drawn showed */

static bool blink_on(void)
{
#ifdef M2_HOST
    return true;
#else
    return (cg_ms() / BLINK_MS) % 2 == 0;
#endif
}

/* The R has to change (keywait.c: then it draws the border and pushes the screen) */
bool os_exam_blink_due(void) { return os_exam && blink_on() != lit; }

/* What was under the R, to put back when it goes off. `shown`: the R is in the picture. If an
   app has drawn over that corner since (the picture no longer holds exactly the R over `under`),
   the picture is the app's own again: take the new background. */
static uint16_t under[12][9];
static bool shown;

#define R_PIX(r, c) (gint_vram[DWIDTH * (R_Y + (r)) + R_X + (c)])
#define R_BIT(r, c) ((r_rows[r] >> (8 - (c))) & 1)

static bool still_ours(void)
{
    if(!shown) return false;
    for(int r = 0; r < 12; r++)
        for(int c = 0; c < 9; c++)
            if(R_PIX(r, c) != (R_BIT(r, c) ? EXAM_BLUE : under[r][c])) return false;
    return true;
}

/* Over the finished picture, just before it is pushed: the border on the panel's edge, which the
   frame (OS_X, OS_Y, 384 x 216) never reaches, and the R in the status bar. */
void os_exam_border(void)
{
    if(!os_exam) return;
    drect(0, 0, BORDER_SIDE - 1, DHEIGHT - 1, EXAM_PINK);
    drect(DWIDTH - BORDER_SIDE, 0, DWIDTH - 1, DHEIGHT - 1, EXAM_PINK);
    drect(0, DHEIGHT - BORDER_BOTTOM, DWIDTH - 1, DHEIGHT - 1, EXAM_PINK);
    lit = blink_on();
    bool ours = still_ours();
    if(!ours)
        for(int r = 0; r < 12; r++)
            for(int c = 0; c < 9; c++) under[r][c] = R_PIX(r, c);
    for(int r = 0; r < 12; r++)
        for(int c = 0; c < 9; c++)
            if(R_BIT(r, c) && lit) R_PIX(r, c) = EXAM_BLUE;
            else if(ours && !lit) R_PIX(r, c) = under[r][c];
    shown = lit;
}

static void draw_exam(void)
{
    os_clear();
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    os_text(FR_X + 4, FR_Y + 3, OSF_MENU, OS_WHITE, "Exam Mode");
    os_text(FR_X + 8, FR_Y + 34, OSF_MENU, OS_BLACK, os_exam ? "Exam Mode is on." : "Exam Mode is off.");
    os_text(FR_X + 8, FR_Y + 60, OSF_MENU, OS_BLACK, "A pink border shows while it is on.");
}

os_next_t exam_run(void)
{
    static char const *const start[] = { "Start Exam Mode", "Cancel" };
    static char const *const stop[] = { "Exit Exam Mode", "Cancel" };
    key_wait_release();
    int r = popup_ask(os_exam ? "Exit Exam Mode?" : "Start Exam Mode?", os_exam ? stop : start, 2, draw_exam);
    if(r == 0) {
        os_exam_set(!os_exam);
        calc_save_settings();
    }
    return GO_HOME;
}
