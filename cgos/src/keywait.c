/* CG100+: no waiting for a key to be let go (calculator only; the simulator's
   keys are a script).

   lib's key_wait_release() stops everything until no key is down, then 30 ms
   more. Every popup calls it before it draws and again before it returns, so
   a menu did not appear, and a choice was not acted on, until the finger was
   off the key: a tenth of a second or two on every menu, whatever the
   drawing costs. A key pressed before the last one was let go was lost too.

   Here (os.h turns the three calls into these) "release" only notes that
   whatever is held now must not count again: until the next fresh press,
   key_wait() drops the held key's auto-repeat. Nothing waits.

   OS_KEYS_WAIT 1 in os.h brings lib's waiting back. */
#include "os.h"
#include "vars.h"
#if !defined(M2_HOST) && !OS_KEYS_WAIT
#undef key_wait
#undef key_wait_timeout
#undef key_wait_release

static bool held;       /* a release was asked for: no repeats until a fresh press */

void os_keys_released(void) { held = true; }

/* k as key_wait gave it: itself, or -2 for the repeat of a key held since
   before the release */
static int taken(int k)
{
    if(k < 0 || !held) return k;
    if(!key_pressed(k)) return -2;
    held = false;
    return k;
}

/* SAVE1: after a burst of keys, a pause of IDLE_MS saves what changed
   (vars_idle: the open app's state, then the file if its checksum moved) */
#define IDLE_MS 1500
static bool since;          /* keys since the last save check */
static uint32_t last;       /* when the last key came */
static int got(int k) { if(k >= 0) { since = true; last = cg_ms(); } return k; }
static void idle(void)
{
    if(since && (int)(cg_ms() - last) >= IDLE_MS) { since = false; vars_idle(); }
}

/* Exam Mode's flashing R: while it is on, a wait is cut into half-seconds, and at each one the corner
   is drawn again and the screen pushed (the picture on it is whole: apps draw, dupdate, then wait).
   ms < 0: no limit. Returns as key_wait_timeout does: the key, or -1 when ms ran out. */
#define BLINK_STEP 500
static int wait_for(int ms)
{
    if(!os_exam) return ms < 0 ? key_wait() : key_wait_timeout(ms);
    uint32_t t0 = cg_ms();
    while(1) {
        int step = BLINK_STEP - (int)(cg_ms() % BLINK_STEP);
        if(ms >= 0) {
            int left = ms - (int)(cg_ms() - t0);
            if(left <= 0) return -1;
            if(left < step) step = left;
        }
        int k = key_wait_timeout(step);
        if(k != -1) return k;
        if(os_exam_blink_due()) dupdate();
    }
}

int os_key_wait(void)
{
    int k;
    while(since) {
        int left = IDLE_MS - (int)(cg_ms() - last);
        if(left <= 0) { idle(); break; }
        k = taken(wait_for(left));
        if(k >= 0) return got(k);
    }
    while((k = taken(wait_for(-1))) == -2) {}
    return got(k);
}

int os_key_wait_timeout(int ms)
{
    uint32_t t0 = cg_ms();
    while(1) {
        int left = ms - (int)(cg_ms() - t0);
        int k = taken(wait_for(left > 0 ? left : 0));
        if(k == -1) idle();
        if(k != -2) return got(k);
    }
}
#endif
