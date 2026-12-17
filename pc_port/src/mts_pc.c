/*
 * mts_pc.c - cooperative backend for MGS' multitask scheduler (source/mts).
 *
 * On PSX, mts_new.c drives BIOS threads (OpenTh/ChangeTh) and is preempted by
 * the VSync interrupt. The PC port keeps mts_new.c's scheduling logic intact
 * and supplies:
 *   - threads as fibers (Emscripten fibers on wasm, ucontext elsewhere);
 *   - critical sections as no-ops (everything is cooperative);
 *   - a vsync "interrupt" pump, run whenever the CPU would otherwise idle
 *     (mts' idle task, VSync(0)), that calls the game's VSyncCallback and then
 *     switches to whatever task the handler made active.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "mgs_log.h"
#include "mgs_pc.h"
#include <PsyX/PsyX_audio.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/fiber.h>
#else
#include <ucontext.h>
#include <time.h>
#endif

/* --------------------------------------------------------------------------
 * Fibers
 * ------------------------------------------------------------------------ */

#define PC_MAX_THREADS   16
#define PC_C_STACK_SIZE  (64 * 1024)
#define PC_ASYNC_STACK   (512 * 1024)

/* Fiber C stacks live in static storage: game code may link primitives that
 * sit on a task stack into an OT, and 24-bit OT links can only reach host
 * memory below 16 MB (see include/psx/libgpu.h). */
static unsigned char s_c_stacks[PC_MAX_THREADS][PC_C_STACK_SIZE] __attribute__((aligned(16)));

typedef struct PcThread
{
    int   used;
    int (*func)();
#ifdef __EMSCRIPTEN__
    emscripten_fiber_t fiber;
#else
    ucontext_t ctx;
#endif
    void *c_stack;
    void *a_stack;
} PcThread;

static PcThread s_threads[PC_MAX_THREADS];
static int      s_current = -1; /* -1: the original main() context */

#ifdef __EMSCRIPTEN__
static emscripten_fiber_t s_main_fiber;
static char               s_main_async_stack[PC_ASYNC_STACK];
static int                s_main_fiber_ready;
#else
static ucontext_t s_main_ctx;
#endif

static void pc_thread_body(PcThread *t)
{
    ((void (*)(void))t->func)();
    /* A BIOS thread function must never return; mts tasks end through
     * mts_ext_tsk(). Park the fiber if it ever does. */
    MGS_WARN("thread %d returned", (int)(t - s_threads));
    for (;;)
    {
        mts_pc_pump_vsync();
    }
}

#ifdef __EMSCRIPTEN__
static void pc_fiber_entry(void *arg)
{
    pc_thread_body((PcThread *)arg);
}
#else
static void pc_ucontext_entry(int lo, int hi)
{
    uintptr_t p = ((uintptr_t)(uint32_t)hi << 32) | (uint32_t)lo;
    pc_thread_body((PcThread *)p);
}
#endif

int mgs_OpenTh(int (*func)(), unsigned int sp, unsigned int gp)
{
    int i;
    (void)sp; (void)gp; /* PSX stacks are tiny; fibers get their own. */

    for (i = 0; i < PC_MAX_THREADS; i++)
    {
        if (!s_threads[i].used)
        {
            break;
        }
    }
    if (i == PC_MAX_THREADS)
    {
        MGS_WARN("OpenTh: out of threads");
        return -1;
    }

    PcThread *t = &s_threads[i];
    t->used = 1;
    t->func = func;
    t->c_stack = s_c_stacks[i];
#ifdef __EMSCRIPTEN__
    if (!t->a_stack) t->a_stack = malloc(PC_ASYNC_STACK);
    emscripten_fiber_init(&t->fiber, pc_fiber_entry, t,
                          t->c_stack, PC_C_STACK_SIZE, t->a_stack, PC_ASYNC_STACK);
#else
    getcontext(&t->ctx);
    t->ctx.uc_stack.ss_sp = t->c_stack;
    t->ctx.uc_stack.ss_size = PC_C_STACK_SIZE;
    t->ctx.uc_link = NULL;
    makecontext(&t->ctx, (void (*)(void))pc_ucontext_entry, 2,
                (int)(uint32_t)(uintptr_t)t, (int)(uint32_t)((uint64_t)(uintptr_t)t >> 32));
#endif
    return 0xFF000000 | i;
}

int mgs_CloseTh(int tid)
{
    int i = tid & 0xFF;
    if (i >= 0 && i < PC_MAX_THREADS && i != s_current)
    {
        /* Stacks are kept for reuse by the next OpenTh. */
        s_threads[i].used = 0;
    }
    return 1;
}

int mgs_ChangeTh(int tid)
{
    int i = tid & 0xFF;
    int prev = s_current;

    if (i < 0 || i >= PC_MAX_THREADS || !s_threads[i].used)
    {
        MGS_WARN("ChangeTh: bad tid %08x", tid);
        return 0;
    }
    if (i == prev)
    {
        return 1;
    }

    s_current = i;
#ifdef __EMSCRIPTEN__
    if (!s_main_fiber_ready)
    {
        emscripten_fiber_init_from_current_context(&s_main_fiber, s_main_async_stack,
                                                   sizeof(s_main_async_stack));
        s_main_fiber_ready = 1;
    }
    emscripten_fiber_swap(prev < 0 ? &s_main_fiber : &s_threads[prev].fiber,
                          &s_threads[i].fiber);
#else
    swapcontext(prev < 0 ? &s_main_ctx : &s_threads[prev].ctx, &s_threads[i].ctx);
#endif
    return 1;
}

int mts_pc_current_thread(void)
{
    return s_current < 0 ? -1 : (int)(0xFF000000 | s_current);
}

/* --------------------------------------------------------------------------
 * Interrupt control: cooperative, so critical sections are free.
 * ------------------------------------------------------------------------ */

int  mgs_EnterCriticalSection() { return 1; }
void mgs_ExitCriticalSection() { }
void mgs_SwEnterCriticalSection() { }
void mgs_SwExitCriticalSection() { }

/* --------------------------------------------------------------------------
 * VSync
 * ------------------------------------------------------------------------ */

#define PC_VBLANK_HZ 60.0

static void (*s_vsync_cb)(void);
static volatile int s_vblank_count;
static double s_next_vblank_ms;

static double pc_now_ms(void)
{
#ifdef __EMSCRIPTEN__
    return emscripten_get_now();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
#endif
}

static void pc_sleep_ms(double ms)
{
#ifdef __EMSCRIPTEN__
    emscripten_sleep(ms > 0 ? (unsigned)ms : 0);
#else
    if (ms > 0)
    {
        struct timespec ts = { 0, (long)(ms * 1e6) };
        nanosleep(&ts, NULL);
    }
#endif
}

int mgs_VSyncCallback(void (*func)(void))
{
    s_vsync_cb = func;
    return 0;
}

int mgs_ResetCallback(void)
{
    s_vsync_cb = NULL;
    return 0;
}

int mts_pc_vblank_count(void)
{
    return s_vblank_count;
}

/* ---------------------------------------------------------------------------
 * SPU interrupt
 *
 * The sound driver keeps voice 23 looping over 512 bytes of silence at 44.1 kHz
 * and moves the SPU IRQ address between the two halves of that loop, so the
 * interrupt fires every 256 bytes of ADPCM = 16 blocks = 448 samples. That
 * interrupt is the driver's only clock (sequencer, SE, stream refill). PsyCross
 * does not emulate it, so it is raised here from the same pump as the vblank.
 * ------------------------------------------------------------------------ */

#define PC_SPU_IRQ_SAMPLES 448u
#define PC_SPU_IRQ_MS      (448.0 * 1000.0 / 44100.0)

static void (*s_spu_irq_cb)(void);
static int      s_spu_irq_on;
static double   s_next_spu_irq_ms;
static uint64_t s_spu_irq_samples;
static uint64_t s_spu_last_rendered;
static double   s_spu_last_advance_ms;
static int      s_spu_sample_locked;

int mgs_SpuSetIRQ(int on_off)
{
    s_spu_irq_on = (on_off != 0); /* SPU_ON and SPU_RESET both (re)arm it */
    return on_off;
}

unsigned int mgs_SpuSetIRQAddr(unsigned int addr)
{
    return addr;
}

void *mgs_SpuSetIRQCallback(void (*func)(void))
{
    void *old = (void *)s_spu_irq_cb;
    s_spu_irq_cb = func;
    return old;
}

/* Called from PsyX_audio_sdl.cpp right before mixing each <=448-sample slice
 * so MGS's SPU IRQ (sound sequencer, SE, stream refill) executes at exact
 * 44.1 kHz hardware cadence instead of bursting 4x per 2048-sample callback. */
static uint32_t s_spu_slice_accum;
static int      s_spu_in_audio_cb;

void mgs_pc_spu_irq_tick(uint32_t slice_frames)
{
    if (!s_spu_irq_on || !s_spu_irq_cb)
    {
        s_spu_slice_accum = 0;
        return;
    }
    s_spu_last_advance_ms = pc_now_ms();
    s_spu_sample_locked = 1;
    s_spu_slice_accum += slice_frames;
    while (s_spu_irq_on && s_spu_irq_cb && s_spu_slice_accum >= PC_SPU_IRQ_SAMPLES)
    {
        s_spu_slice_accum -= PC_SPU_IRQ_SAMPLES;
        s_spu_in_audio_cb = 1;
        s_spu_irq_cb();
        s_spu_in_audio_cb = 0;
    }
}

/* Raise any fallback SPU interrupts when the browser AudioContext is suspended
 * (e.g. tab backgrounded or autoplay blocked). When the audio callback is
 * actively running, mgs_pc_spu_irq_tick() above already delivers sample-exact
 * IRQs per 448-sample slice, so we only wake the scheduler here if needed. */
static void pc_spu_irq_deliver(double now)
{
    if (!s_spu_irq_on || !s_spu_irq_cb)
    {
        s_next_spu_irq_ms = 0.0;
        s_spu_sample_locked = 0;
        s_spu_slice_accum = 0;
        return;
    }

    if (s_spu_sample_locked && (now - s_spu_last_advance_ms) < 150.0)
    {
        /* Audio callback is actively ticking sample-exact IRQs; just let the
         * cooperative scheduler switch to SdMain if an IRQ woke it up. */
        mts_pc_after_interrupt();
        s_next_spu_irq_ms = now + PC_SPU_IRQ_MS;
        return;
    }

    s_spu_sample_locked = 0;
    if (s_next_spu_irq_ms == 0.0 || now - s_next_spu_irq_ms > 100.0)
    {
        s_next_spu_irq_ms = now; /* first tick, or too far behind to catch up */
    }
    while (s_spu_irq_on && s_spu_irq_cb && now >= s_next_spu_irq_ms)
    {
        s_next_spu_irq_ms += PC_SPU_IRQ_MS;
        s_spu_irq_cb();
        mts_pc_after_interrupt();
    }
}

/* Hooks run on every emulated vblank, before the game's callback. */
extern void mgs_pc_on_vblank(void);

/* Fast-Forward speed multiplier (1 = normal 60 Hz vblank, 2 = 2x, 3 = 3x). */
static int s_fast_forward = 1;

#ifdef __EMSCRIPTEN__
EMSCRIPTEN_KEEPALIVE
#endif
void mgs_pc_set_fast_forward(int mult)
{
    if (mult < 1) mult = 1;
    if (mult > 4) mult = 4;
    s_fast_forward = mult;
    printf("[MGS] opt fast_forward=%dx\n", s_fast_forward);
}

/*
 * Block until the next 60 Hz tick, raise the vsync "interrupt", and switch to
 * the task the scheduler selected. Returns once the caller's fiber is resumed.
 */
void mts_pc_pump_vsync(void)
{
    double now = pc_now_ms();
    if (s_next_vblank_ms == 0.0 || now - s_next_vblank_ms > 250.0)
    {
        s_next_vblank_ms = now; /* first call, or we fell far behind */
    }
    pc_spu_irq_deliver(now);
    while (now < s_next_vblank_ms)
    {
        double until = s_next_vblank_ms;
        if (s_next_spu_irq_ms != 0.0 && s_next_spu_irq_ms < until)
        {
            until = s_next_spu_irq_ms;
        }
        pc_sleep_ms(until - now);
        now = pc_now_ms();
        pc_spu_irq_deliver(now);
    }
    s_next_vblank_ms += 1000.0 / (PC_VBLANK_HZ * (double)s_fast_forward);

#ifdef __EMSCRIPTEN__
    /* Let the browser run (events, audio, compositing) at least once a tick. */
    emscripten_sleep(0);
#endif

    s_vblank_count++;
#ifdef MGS_PC_DEBUG
    if ((s_vblank_count % 60) == 0)
    {
        extern int g_mgs_presented;
        MGS_LOG("vblank %d (fiber %d) presented %d", s_vblank_count, s_current, g_mgs_presented);
    }
#endif
    mgs_pc_on_vblank();

    if (s_vsync_cb)
    {
        s_vsync_cb();
    }

    mts_pc_after_interrupt();
}

int mgs_VSync(int mode)
{
    if (mode < 0)
    {
        /* On PSX the counter moves under a polling loop because the vsync
         * interrupt preempts it; here the poll is where that interrupt lands. */
        if (pc_now_ms() >= s_next_vblank_ms)
        {
            mts_pc_pump_vsync();
        }
        return s_vblank_count;
    }
    if (mode == 0)
    {
        mts_pc_pump_vsync();
    }
    else
    {
        int target = s_vblank_count + mode;
        while (s_vblank_count < target)
        {
            mts_pc_pump_vsync();
        }
    }
    return s_vblank_count;
}

/* Idle task body (see mts_SioTaskEntrypoint). */
void mts_pc_idle(void)
{
    mts_pc_pump_vsync();
}
