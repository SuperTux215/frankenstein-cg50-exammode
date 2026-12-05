/* cg: start-up, clock, memory. */
#include "cg.h"
#include "tlb/tlb.h"

#include <gint/clock.h>
#include <gint/hardware.h>
#include <gint/kmalloc.h>
#include <gint/timer.h>
#include <stdlib.h>
#include <string.h>

/* Provided by the CG100 gint fork: which OS address table gint picked. */
extern int gint_cg100_get_CASIOWIN_API(void);

#define TICK_MS 4
#define KEYSC ((volatile uint16_t *)0xa44b0000)

static char g_os[11];
static volatile uint32_t g_ms;
static int g_timer = -1;
static volatile bool g_chord_on = true;
static volatile int g_chord_ms;
static volatile bool g_abort_armed;

/* Set to true before cg_init() to show each start-up step on screen. If the
   add-in dies while starting, the last line shown names the step. */
bool cg_trace = false;
/* The remote link is opened by cg_init() unless this is set to false first. */
bool cg_remote = true;

static void trace(int step, char const *what)
{
    if(!cg_trace)
        return;
    if(step == 1)
        dclear(C_WHITE);
    dprint(8, 8 + 14 * (step - 1), C_BLACK, "start %d: %s", step, what);
    dupdate();
}

char const *cg_os_version(void)
{
    if(!g_os[0]) {
        char const *v = (char const *)0x80020020;
        for(int i = 0; i < 10; i++)
            g_os[i] = (v[i] >= 0x20 && v[i] < 0x7f) ? v[i] : '?';
    }
    return g_os;
}

/* Frankenstein: the same add-in on the fx-CG50 (any OS 03.xx). Set by cg_init(). */
bool cg_cg50;

static bool supported(void)
{
    if(gint[HWCALC] == HWCALC_FXCG50)
        return !memcmp(cg_os_version(), "03.", 3);
    if(gint[HWCALC] != HWCALC_FXCG100)
        return false;
    char const *v = cg_os_version();
    int api = gint_cg100_get_CASIOWIN_API();
    return (!memcmp(v, "02.20.0000", 10) && api == 3)
        || (!memcmp(v, "02.00.0000", 10) && api == 2);
}

/* Linker symbols (gint's fxcg50.ld): the sections copied out of the image.
   The furthest end is the end of the binary. */
extern char srom[], ldata[], sdata[], lilram[], silram[], lxyram[], sxyram[];

uint32_t cg_image_size(void)
{
    uintptr_t end = 0x00300000u + (uintptr_t)srom, e;
    e = (uintptr_t)ldata + (uintptr_t)sdata;
    if(e > end) end = e;
    e = (uintptr_t)lilram + (uintptr_t)silram;
    if(e > end) end = e;
    e = (uintptr_t)lxyram + (uintptr_t)sxyram;
    if(e > end) end = e;
    return end - 0x00300000u;
}

/* 250 Hz. Also watches the kill chord, so it works inside an endless loop:
   SHIFT (0x71) + 7 (0x41) + 3 (0x23) + AC (0x07), read from the raw matrix. */
static int tick(void)
{
    g_ms += TICK_MS;

    /* SHIFT is row 7 on the fx-CG100, row 8 on the fx-CG50 (KEYSC[4] low byte) */
    bool shift = cg_cg50 ? (KEYSC[4] & 0x0040) : (KEYSC[3] & 0x4000);
    bool chord = g_chord_on
        && shift                  /* row 7 (CG100) or 8 (CG50), column 6: SHIFT */
        && (KEYSC[2] & 0x0040)    /* row 4, column 6: 7 */
        && (KEYSC[1] & 0x0010)    /* row 2, column 4: 3 */
        && (KEYSC[0] & 0x0001);   /* row 0, column 0: AC */
    g_chord_ms = chord ? g_chord_ms + TICK_MS : 0;
    if(g_chord_ms >= 2000 && g_abort_armed) {
        g_abort_armed = false;
        abort();   /* gint runs the destructors, then returns to MPM */
    }
    return TIMER_CONTINUE;
}

void cg_kill_chord(bool enabled)
{
    g_chord_on = enabled;
}

uint32_t cg_ms(void)
{
    return g_ms;
}

void cg_sleep_ms(int ms)
{
    if(ms > 0)
        sleep_us((uint64_t)ms * 1000);
}

/* fx-CG50: gint's own heap there is about 650 KB, CG100+ wants ~6 MiB. While
   an add-in runs (file calls included) the OS never writes physical RAM
   0x0C1E0000-0x0C7FFFFF: it zero-fills 0x0C1E0000-0x0C4DFFFF when it launches
   an app and never uses the rest (casio-cg50's RAM survey, wiki memory-map.md;
   checked on OS 3.60). Nothing in it survives a quit, and none is needed. */
#define CG50_RAM_START 0x8C1E0000u
#define CG50_RAM_END   0x8C780000u
#define CG50_STACK_TOP 0x8C800000u      /* the last 512 KB: main()'s stack, below */
static kmalloc_arena_t g_cg50_ram = {
    .name = "cg50ram", .start = (void *)CG50_RAM_START, .end = (void *)CG50_RAM_END,
    .is_default = 1,
};

/* fx-CG50: gint leaves the add-in the OS's 16 KB stack (0x8C1DC000-0x8C1E0000)
   with gint's own heap right below it, and CG100+ goes deeper than that (the
   evaluator, the CAS): the stack ran into the heap and wrote over the history.
   So on the CG50 main() runs on CG50_RAM_END..CG50_STACK_TOP instead. gint's
   start-up calls main() through -Wl,--wrap=main (cg100.cmake). */
int __real_main(int argc, char **argv);
int cg_on_stack(int (*f)(int, char **), void *top, int argc, char **argv);
__asm__(
    "   .section .text.cg_on_stack, \"ax\"\n"
    "   .global _cg_on_stack\n"
    "   .align 2\n"
    "_cg_on_stack:\n"
    "   mov.l   r14, @-r15\n"          /* r14 is callee-saved: it keeps the old r15 */
    "   sts.l   pr, @-r15\n"
    "   mov     r15, r14\n"
    "   mov     r4, r0\n"
    "   mov     r5, r15\n"
    "   mov     r6, r4\n"
    "   jsr     @r0\n"
    "   mov     r7, r5\n"
    "   mov     r14, r15\n"
    "   lds.l   @r15+, pr\n"
    "   rts\n"
    "   mov.l   @r15+, r14\n");

int __wrap_main(int argc, char **argv)
{
    if(gint[HWCALC] != HWCALC_FXCG50)
        return __real_main(argc, argv);
    return cg_on_stack(__real_main, (void *)CG50_STACK_TOP, argc, argv);
}

size_t cg_ram_free(void)
{
    static char const *const arenas[] = { "_uram", "_ld1", "cg50ram" };
    size_t total = 0;
    for(int i = 0; i < 3; i++) {
        kmalloc_arena_t *a = kmalloc_get_arena(arenas[i]);
        if(!a)
            continue;
        kmalloc_gint_stats_t *s = kmalloc_get_gint_stats(a);
        if(s)
            total += s->free_memory;
    }
    return total;
}

/* fxlibc leaves %f/%e/%g out of printf unless asked (it saves space) */
extern void __printf_enable_fp(void);

bool cg_init(void)
{
    __printf_enable_fp();
    cg_cg50 = gint[HWCALC] == HWCALC_FXCG50;
    /* No OS call, heap or UTLB change before this check. */
    if(!supported()) {
        dclear(C_WHITE);
        dtext(8, 8, C_BLACK, "This add-in needs an fx-CG50 (OS 03.xx), or an fx-CG100 on OS 02.20 or 02.00.");
        dprint(8, 24, C_BLACK, "This OS: %s", cg_os_version());
        dupdate();
        sleep_ms(4000);
        return false;
    }

    /* The OS heap is replaced by a refusing arena (noosheap.c); drop it from
       the list too, so malloc() only ever uses our own RAM. */
    trace(1, "calculator and OS accepted");
    kmalloc_arena_t *os = kmalloc_get_arena("_os");
    if(os)
        kmalloc_remove_arena(os);
    if(cg_cg50 && !kmalloc_get_arena("cg50ram")) {
        kmalloc_init_arena(&g_cg50_ram, true);
        kmalloc_add_arena(&g_cg50_ram);
    }

    /* DEL held: safe start, before the UTLB is touched. */
    bool safe = (KEYSC[2] & 0x0008) != 0;   /* row 4, column 3 */
    trace(2, safe ? "protecting code pages (safe start)" : "protecting code pages");
    /* The page pinning works around MPM on the fx-CG100; the fx-CG50's own
       OS maps add-in pages itself, and gint handles its misses. */
    if(!cg_cg50)
        gtlb_init(safe, cg_image_size());
    trace(3, "starting the clock");

    g_ms = 0;
    g_timer = timer_configure(TIMER_ANY, TICK_MS * 1000, GINT_CALL(tick));
    if(g_timer >= 0) {
        g_abort_armed = true;
        timer_start(g_timer);
    }

    /* The remote link (screenshots and key presses from the laptop). Skipped
       on a safe start. */
    if(cg_remote && !safe && !cg_cg50) {
        trace(4, "opening the USB link");
        cg_remote_start();
    }
    trace(5, "waiting for keys to be released");
    key_wait_release();
    keys_update();
    trace(6, "started");
    return true;
}

void cg_quit(void)
{
    key_wait_release();
    cg_remote_stop();
    g_abort_armed = false;
    if(g_timer >= 0) {
        timer_stop(g_timer);
        g_timer = -1;
    }
}

/* Put MPM's page layout back on every way out, abort() included: gint runs
   destructors after exit() and after abort(). */
__attribute__((destructor))
static void cg_unprotect(void)
{
    g_abort_armed = false;
    gtlb_quit();
}
