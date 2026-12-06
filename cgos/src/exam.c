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

/* Over the finished picture, just before it is pushed. Only the panel's edge
   is touched, which the frame (OS_X, OS_Y, 384 x 216) never reaches. */
void os_exam_border(void)
{
    if(!os_exam) return;
    drect(0, 0, BORDER_SIDE - 1, DHEIGHT - 1, EXAM_PINK);
    drect(DWIDTH - BORDER_SIDE, 0, DWIDTH - 1, DHEIGHT - 1, EXAM_PINK);
    drect(0, DHEIGHT - BORDER_BOTTOM, DWIDTH - 1, DHEIGHT - 1, EXAM_PINK);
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
