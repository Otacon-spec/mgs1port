/* s19a_800C4320.c    s19a countdown / timer digit renderer
 *
 * Byte-exact C89 reconstruction of asm/overlays/s19a/s19a_800C4320.s
 * (retail blob 0x800C4320..0x800C463C, 199 instructions, two functions):
 *
 *   0x800C4320  s19a_800C4320   UV setter for one POLY_FT4 of the digit strip
 *   0x800C43E4  s19a_800C43E4   countdown draw: seconds + minutes, double
 *                               buffered through work->buf->prim[GV_Clock]
 *
 * Work displacements proven by the retail instructions:
 *   0x020  buffers  (packet cursors at +0x40 / +0x44, i.e. prim[0], prim[1])
 *   0x024  u_short re-stamped into the packet heads at the end of the frame
 *   0x044  u origin of the digit strip, 0x048 strip width
 *   0x04C  v origin,                   0x050 glyph height
 *   0x05C  countdown counter (frames), 0x060 proc, 0x064 one-shot proc
 *
 * Two source shapes below are load bearing for the retail code generation and
 * must not be "simplified" without re-running the byte compare:
 *
 *   1. GCL_ExecProc is wrapped in do { } while (0).  Without the wrapper the
 *      scheduler sinks the "data" stack store into the jal delay slot and
 *      swaps it with the args.argv store (5 retail words differ).
 *   2. The packet pointers are advanced with two half steps (0x14 + 0x14,
 *      0x28 + 0x28).  cc1psx folds each pair back into a single addiu, but the
 *      extra references are what make the allocator hand prim -> $s4,
 *      prim2 -> $s5 and work -> $s6 like the retail build.
 */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"

typedef struct
{
    char    pad_00[0x40];
    u_char *prim[2];            /* 0x040: current packet cursor per buffer */
} CountBuffers;

typedef struct _CountWork
{
    GV_ACT         actor;       /* 0x000 */
    CountBuffers  *buf;         /* 0x020 */
    unsigned short tag;         /* 0x024 */
    char           pad_026[0x40 - 0x26];
    int            field_40;    /* 0x040 */
    int            u_origin;    /* 0x044 */
    int            u_span;      /* 0x048 */
    int            v_origin;    /* 0x04C */
    int            v_span;      /* 0x050 */
    char           pad_054[0x5C - 0x54];
    int            time;        /* 0x05C */
    int            proc;        /* 0x060 */
    int            proc2;       /* 0x064 */
} CountWork;

/* UV cell "num" out of "count" of the digit strip, applied to one POLY_FT4.
 * u0 = u2, u1 = u3, v0 = v1, v2 = v3 (plain quad). */
void s19a_800C4320(CountWork *work, POLY_FT4 *pack, int num, int count)
{
    int u0;
    int u1;
    int v0;
    int v1;

    u0 = work->u_origin + work->u_span * num / count;
    u1 = work->u_origin + work->u_span * (num + 1) / count;

    v0 = work->v_origin;
    v1 = v0 + work->v_span;
    pack->v0 = v0;
    pack->v1 = v0;
    pack->v2 = v1;
    pack->v3 = v1;
    pack->u0 = u0;
    pack->u2 = u0;
    pack->u1 = u1;
    pack->u3 = u1;
}

/* One frame of the countdown: fires the per-30-frame process, then draws
 * seconds/minutes on both buffers (five quads each, digits only). */
void s19a_800C43E4(CountWork *work)
{
    GCL_ARGS args;
    long     data;
    u_char  *prim;
    u_char  *prim2;
    u_char  *p;
    int      time;
    int      seconds;
    int      minutes;
    int      rest;
    int      sec_ones;
    int      sec_tens;
    int      min_ones;
    int      min_tens;
    int      i;

    time = work->time;
    seconds = time / 30;
    prim = work->buf->prim[0];
    prim2 = work->buf->prim[1];

    /* every half second, push the frame counter to the script process */
    if (time % 30 == 0)
    {
        if (work->proc >= 0)
        {
            args.argc = 1;
            data = time;
            args.argv = &data;
            do
            {
                GCL_ExecProc(work->proc, &args);
            }
            while (0);
        }
    }

    /* once the countdown reaches zero the one-shot process fires and retires */
    if (seconds == 0)
    {
        if (work->proc2 >= 0)
        {
            GCL_ExecProc(work->proc2, NULL);
            work->proc2 = -1;
        }
    }

    minutes = seconds / 60;
    rest = seconds % 60;
    sec_tens = rest / 10;
    sec_ones = rest % 10;
    min_tens = minutes / 10;
    min_ones = minutes % 10;

    s19a_800C4320(work, (POLY_FT4 *)prim, sec_ones, 10);
    prim += 0x14;
    prim += 0x14;
    s19a_800C4320(work, (POLY_FT4 *)prim2, sec_ones, 10);
    prim2 += 0x14;
    prim2 += 0x14;
    s19a_800C4320(work, (POLY_FT4 *)prim, sec_tens, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, sec_tens, 10);
    prim += 0x28;
    prim += 0x28;
    prim2 += 0x50;
    s19a_800C4320(work, (POLY_FT4 *)prim, min_ones, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, min_ones, 10);
    prim2 += 0x28;
    s19a_800C4320(work, (POLY_FT4 *)(prim + 0x28), min_tens, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, min_tens, 10);

    work->time -= 1;

    /* retail re-stamps the head word of the five packets of the displayed
     * buffer with work->tag (it reloads the field on every iteration). */
    p = work->buf->prim[GV_Clock];
    for (i = 4; i >= 0; i--)
    {
        *(u_short *)p = work->tag;
        p += 0x28;
    }
}
