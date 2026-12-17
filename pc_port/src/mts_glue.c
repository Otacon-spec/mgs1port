/* mts_glue.c - pieces of the cooperative mts backend that need mts internals. */
#define __IN_MTS_NEW__
#include <sys/types.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include "mgs_log.h"
#include "mgs_pc.h"
#include "mts/mts_new.h"

extern MTS_TASK mts_tasks_800C0C30[];
extern int      mts_active_task_800C0DB0;

/* After the vsync handler ran, resume the task it made active (on PSX the
 * exception return would land there). */
void mts_pc_after_interrupt(void)
{
    int active = mts_active_task_800C0DB0;
    int tid;

    if (active < 0 || active >= MTS_NR_TASK)
    {
        return;
    }
    tid = mts_tasks_800C0C30[active].tid;
    if (tid != mts_pc_current_thread())
    {
        mgs_ChangeTh(tid);
    }
}

extern void PsyX_UpdateInput(void);
extern unsigned char padbuf_800C1480[2][34];
extern unsigned char sendbuf_800C14D0[2][8];

extern void mgs_pc_saves_flush(void);

/* Optional Western Confirm swap (Cross <-> Circle) for keyboard & gamepad. */
static int s_swap_xo = 0;

#ifdef __EMSCRIPTEN__
EMSCRIPTEN_KEEPALIVE
#endif
void mgs_pc_set_swap_xo(int on)
{
    s_swap_xo = on ? 1 : 0;
    printf("[MGS] opt swap_xo=%d\n", s_swap_xo);
}

void mgs_pc_on_vblank(void)
{
    static int ticks;

    PsyX_UpdateInput();
    if (++ticks % 300 == 0)
    {
        mgs_pc_saves_flush(); /* push the memory card images to IndexedDB */
    }
    /* Keep Port 1 reported as a connected digital pad even when no key is held,
     * otherwise mts_pad reports the controller unplugged on every key release. */
    if (padbuf_800C1480[0][0] != 0)
    {
        padbuf_800C1480[0][0] = 0x00;
        padbuf_800C1480[0][1] = 0x41;
        padbuf_800C1480[0][2] = 0xFF;
        padbuf_800C1480[0][3] = 0xFF;
    }
#ifdef __EMSCRIPTEN__
    /* Poll W3C Gamepad API directly (Emscripten SDL2 lacks SDL_INIT_HAPTIC, so
     * PsyCross's SDL_GameController init fails in the browser). Supports Xbox,
     * DualSense, DualShock 4, and any standard-mapped controller alongside keyboard. */
    {
        unsigned char gp_out[8] = { 0, 0, 0xFF, 0xFF, 0x80, 0x80, 0x80, 0x80 };
        int connected = EM_ASM_INT({
            if (!navigator.getGamepads) return 0;
            var pads = navigator.getGamepads();
            var gp = null;
            for (var i = 0; i < pads.length; i++) {
                if (pads[i] && pads[i].connected) { gp = pads[i]; break; }
            }
            if (!gp) return 0;
            var b = gp.buttons || [];
            var a = gp.axes || [];
            var pressed = function(idx) { return b[idx] && (b[idx].pressed || b[idx].value > 0.35); };
            var hi = 0xFF;
            var lo = 0xFF;
            /* High byte: 01=Select, 02=L3, 04=R3, 08=Start, 10=Up, 20=Right, 40=Down, 80=Left */
            if (pressed(8))  hi &= ~0x01; /* Back/View -> Select */
            if (pressed(10)) hi &= ~0x02; /* L3 */
            if (pressed(11)) hi &= ~0x04; /* R3 */
            if (pressed(9))  hi &= ~0x08; /* Start/Menu -> Start */
            if (pressed(12)) hi &= ~0x10; /* D-Pad Up */
            if (pressed(15)) hi &= ~0x20; /* D-Pad Right */
            if (pressed(13)) hi &= ~0x40; /* D-Pad Down */
            if (pressed(14)) hi &= ~0x80; /* D-Pad Left */
            /* Low byte: 01=L2, 02=R2, 04=L1, 08=R1, 10=Triangle, 20=Circle, 40=Cross, 80=Square */
            if (pressed(6))  lo &= ~0x01; /* LT -> L2 */
            if (pressed(7))  lo &= ~0x02; /* RT -> R2 */
            if (pressed(4))  lo &= ~0x04; /* LB -> L1 */
            if (pressed(5))  lo &= ~0x08; /* RB -> R1 */
            if (pressed(3))  lo &= ~0x10; /* Y -> Triangle */
            if (pressed(1))  lo &= ~0x20; /* B -> Circle */
            if (pressed(0))  lo &= ~0x40; /* A -> Cross */
            if (pressed(2))  lo &= ~0x80; /* X -> Square */
            /* Left/Right analog sticks with deadzone + sh1pc-style sensitivity
             * curve (default 1.33, configurable via window.__mgsStickSens). */
            var sens = (typeof window !== 'undefined' && window.__mgsStickSens) ? window.__mgsStickSens : 1.33;
            var dz = 0.14;
            var shape = function(v) {
                if (Math.abs(v) < dz) return 0;
                var s = (Math.abs(v) - dz) / (1 - dz);
                s = Math.min(1, s * sens);
                return v < 0 ? -s : s;
            };
            var lx = shape(a.length > 0 ? a[0] : 0);
            var ly = shape(a.length > 1 ? a[1] : 0);
            var rx = shape(a.length > 2 ? a[2] : 0);
            var ry = shape(a.length > 3 ? a[3] : 0);
            if (ly < -0.45) hi &= ~0x10;
            if (lx >  0.45) hi &= ~0x20;
            if (ly >  0.45) hi &= ~0x40;
            if (lx < -0.45) hi &= ~0x80;
            var toByte = function(v) {
                var n = Math.round((v * 0.5 + 0.5) * 255);
                return n < 0 ? 0 : (n > 255 ? 255 : n);
            };
            HEAPU8[$0 + 2] = hi;
            HEAPU8[$0 + 3] = lo;
            HEAPU8[$0 + 4] = toByte(rx);
            HEAPU8[$0 + 5] = toByte(ry);
            HEAPU8[$0 + 6] = toByte(lx);
            HEAPU8[$0 + 7] = toByte(ly);
            /* DualShock vibration -> Web Gamepad API dual-rumble actuator. */
            var act = gp.vibrationActuator;
            if (act && act.playEffect) {
                var rumbleOn = (typeof window === 'undefined' || window.__mgsRumble !== false);
                var weak = (rumbleOn && $1) ? 1.0 : 0.0;
                var strong = (rumbleOn && $2 > 0) ? Math.min(1.0, $2 / 255.0) : 0.0;
                var st = window.__mgsRumbleState || ({ w: 0, s: 0, t: 0 });
                var now = performance.now();
                if (weak > 0 || strong > 0) {
                    if (weak !== st.w || Math.abs(strong - st.s) > 0.02 || (now - st.t) > 90) {
                        try {
                            act.playEffect('dual-rumble', ({ startDelay: 0, duration: 160, weakMagnitude: weak, strongMagnitude: strong }));
                        } catch (e) {}
                        st.w = weak; st.s = strong; st.t = now;
                    }
                } else if (st.w > 0 || st.s > 0) {
                    try {
                        if (act.reset) act.reset();
                        else act.playEffect('dual-rumble', ({ startDelay: 0, duration: 1, weakMagnitude: 0, strongMagnitude: 0 }));
                    } catch (e) {}
                    st.w = 0; st.s = 0; st.t = now;
                }
                window.__mgsRumbleState = st;
            }
            return 1;
        }, gp_out, (int)sendbuf_800C14D0[0][0], (int)sendbuf_800C14D0[0][1]);
        if (connected)
        {
            static int s_gp_logged = 0;
            if (!s_gp_logged)
            {
                s_gp_logged = 1;
                MGS_LOG("Gamepad connected (Web Gamepad API)");
            }
            padbuf_800C1480[0][0] = 0x00;
            padbuf_800C1480[0][1] = 0x73; /* DualShock analog mode */
            padbuf_800C1480[0][2] &= gp_out[2];
            padbuf_800C1480[0][3] &= gp_out[3];
            padbuf_800C1480[0][4] = gp_out[4];
            padbuf_800C1480[0][5] = gp_out[5];
            padbuf_800C1480[0][6] = gp_out[6];
            padbuf_800C1480[0][7] = gp_out[7];
        }
    }
#endif
    if (s_swap_xo)
    {
        /* Swap Circle (0x20) and Cross (0x40) in active-low pad byte 3. */
        unsigned char lo = padbuf_800C1480[0][3];
        unsigned char c = (lo & 0x20) ? 0x40 : 0;
        unsigned char x = (lo & 0x40) ? 0x20 : 0;
        padbuf_800C1480[0][3] = (unsigned char)((lo & ~0x60) | c | x);
    }
#ifdef MGS_PC_DEBUG
    {
        static unsigned short prev_btn = 0xFFFF;
        unsigned short cur = (unsigned short)((padbuf_800C1480[0][2] << 8) | padbuf_800C1480[0][3]);
        if (cur != prev_btn)
        {
            MGS_LOG("PAD0 buttons=%04x (pressed=%04x)", cur, (unsigned short)(~cur));
            prev_btn = cur;
        }
    }
#endif
    mgs_cd_on_vblank();
}

#include "linkvar.h"

extern short gGcl_vars_800B3CC8[];
extern int GV_StrCode(const char *string);

/* For the debug stage warp in present.c. */
void mgs_pc_set_stage_flags(int code)
{
    GM_PreviousStageFlag = GM_CurrentStageFlag;
    GM_CurrentStageFlag = code;
    /* Warping directly to s01a (Heliport gameplay; opening cutscene is d01a):
     * ensure story progress >= 18 and clear the post-torture return flag so
     * guards, radar, and both oval searchlights spawn immediately. */
    if (code == 0x46bb)
    {
        if (gGcl_vars_800B3CC8[5] < 18)
        {
            gGcl_vars_800B3CC8[5] = 18;
        }
        ((unsigned char *)gGcl_vars_800B3CC8)[0x6e] &= (unsigned char)~0x20;
    }
    /* Warping directly to s02a/s03a/s03b: provide a valid adjacent previous
     * stage so the entrance GCL script spawns Snake inside the map instead of
     * out-of-bounds at (0,0,0). */
    if (code == GV_StrCode("s02a"))
    {
        GM_PreviousStageFlag = GV_StrCode("s01a");
    }
    else if (code == GV_StrCode("s03a"))
    {
        GM_PreviousStageFlag = GV_StrCode("s02a");
    }
    else if (code == GV_StrCode("s03b"))
    {
        GM_PreviousStageFlag = GV_StrCode("s02e");
    }
}
