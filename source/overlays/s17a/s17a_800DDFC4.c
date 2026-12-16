/* Metal Gear REX AI (mgrex.c) - stage s17a.
 *
 * Reconstructed from the retail overlay build/canonical_targets/s17a.bin
 * (0x800DD910..0x800DE7B4).  Verified word for word with the PSYQ 4.4
 * toolchain (cpppsx -> cc1psx -O2 -G8 -> aspsx); link-time relocation
 * fields (jal targets, lui/addiu %hi/%lo pairs) compare by opcode+rs+rt.
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "libgv/libgv.h"
#include "game/game.h"
#include "game/control.h"

typedef struct _MGRexWork
{
    /* 0x0000 */ GV_ACT   actor;
    /* 0x0020 */ CONTROL  control;
    /* 0x009C */ OBJECT   body[3];
    /* 0x0348 */ MATRIX   light;
    /* 0x0368 */ char     pad_0368[0x320];
    /* 0x0688 */ SVECTOR  field_0688;
    /* 0x0690 */ SVECTOR  field_0690;
    /* 0x0698 */ char     pad_0698[0x10];
    /* 0x06A8 */ SVECTOR  field_06A8;
    /* 0x06B0 */ SVECTOR  field_06B0;
    /* 0x06B8 */ char     pad_06B8[0x68];
    /* 0x0720 */ int      field_0720;
    /* 0x0724 */ int      field_0724;
    /* 0x0728 */ char     pad_0728[0x1228];
    /* 0x1950 */ int      field_1950;
    /* 0x1954 */ char     pad_1954[0x0C];
    /* 0x1960 */ int      field_1960;
    /* 0x1964 */ char     pad_1964[0x1C];
    /* 0x1980 */ int      field_1980;
    /* 0x1984 */ char     pad_1984[0xB0];
    /* 0x1A34 */ int      field_1A34;
    /* 0x1A38 */ int      field_1A38;
    /* 0x1A3C */ int      field_1A3C;
    /* 0x1A40 */ char     pad_1A40[0x18];
    /* 0x1A58 */ int      field_1A58;
} MGRexWork;

/* Scratch area shared by the three-vector and the two-vector hit probes of
   s17a_800DD910; both views live in the same 0x50 byte stack slot. */
typedef union _MGRexHitScratch
{
    struct
    {
        SVECTOR fwd;
        SVECTOR right;
        SVECTOR left;
        VECTOR  vf;
        VECTOR  vr;
        VECTOR  vl;
        SVECTOR out;
    } hit3;
    struct
    {
        SVECTOR right;
        SVECTOR left;
        VECTOR  vr;
        VECTOR  vl;
        SVECTOR out;
    } hit2;
} MGRexHitScratch;

/* Hit reaction pose table: movement offset plus the reaction angle in pad.
   Entries 12/13 hold the front/back probe offsets, entry 14 the latched
   reaction flag. */
extern SVECTOR s17a_800C5248[15];

/* Front / right / left probe offsets. */
extern SVECTOR s17a_800E5C84;
extern SVECTOR s17a_800E5C8C;
extern SVECTOR s17a_800E5C94;

extern int  s17a_800DE8CC(MGRexWork *work, SVECTOR *mov, int rot);
extern int  s17a_800DE900(SVECTOR *base, VECTOR *vec, SVECTOR *out, int len);
extern void s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern void s17a_800E4F08(SVECTOR *vec, VECTOR *out, int *flag);


void s17a_800DDFC4(MGRexWork *work)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (work->field_1960 == 0)
    {
        return;
    }

    if (work->field_1950 != 0)
    {
        s17a_800DEBB4(work, 0, 0);
        return;
    }

    if (work->field_0720 == 1)
    {
        rot = work->field_0688;
    }
    else if (work->field_0720 == 2)
    {
        rot = work->field_06A8;
    }

    diff.vx = (rot.vx - work->control.mov.vx) >> 2;
    diff.vy = (rot.vy - work->control.mov.vy) >> 2;
    diff.vz = (rot.vz - work->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - work->field_1A3C;
    d &= 0xFFF;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (work->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            work->field_0724 = 1;
        }
        else
        {
            work->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        work->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (work->field_0724 == 3)
        {
            work->field_0724 = 5;
        }
        else if (work->field_0724 == 4)
        {
            work->field_0724 = 6;
        }
    }

    if (work->field_0720 == 1)
    {
        if (work->field_0688.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_0690.pad == 0)
        {
            work->field_0724 = -1;
        }
    }
    else if (work->field_0720 == 2)
    {
        if (work->field_06A8.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_06B0.pad == 0)
        {
            work->field_0724 = -1;
        }
    }

    if (work->field_0724 == 3 || work->field_0724 == 7)
    {
        s17a_800DEBB4(work, 1, 0);
        return;
    }
    if (work->field_0724 == 4 || work->field_0724 == 8)
    {
        s17a_800DEBB4(work, 2, 0);
        return;
    }
    if (work->field_0724 != 1 && work->field_0724 != 2 && work->field_0724 != 5 &&
        work->field_0724 != 6 && work->field_0724 != 9)
    {
        return;
    }

    if (work->field_0724 == 2 || work->field_0724 == 6)
    {
        d = (d + 0x800) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (work->field_0724 == 9)
    {
        if (work->field_0720 == 1)
        {
            t = work->field_0690.vy;
        }
        else if (work->field_0720 == 2)
        {
            t = work->field_06B0.vy;
        }
        d = (t - *(u_short *)&work->field_1A3C) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x239)
    {
        s17a_800DEBB4(work, 3, 0x19);
        return;
    }
    if (d >= 0x1C8)
    {
        s17a_800DEBB4(work, 3, 0x18);
        return;
    }
    if (d >= 0x156)
    {
        s17a_800DEBB4(work, 3, 0x17);
        return;
    }
    if (d >= 0xE4)
    {
        s17a_800DEBB4(work, 3, 0x16);
        return;
    }
    if (d >= 0xAB)
    {
        s17a_800DEBB4(work, 3, 0x15);
        return;
    }
    if (d >= 0x72)
    {
        s17a_800DEBB4(work, 3, 0x14);
        return;
    }
    if (d < -0x238)
    {
        s17a_800DEBB4(work, 3, 0x1F);
        return;
    }
    if (d < -0x1C7)
    {
        s17a_800DEBB4(work, 3, 0x1E);
        return;
    }
    if (d < -0x155)
    {
        s17a_800DEBB4(work, 3, 0x1D);
        return;
    }
    if (d < -0xE3)
    {
        s17a_800DEBB4(work, 3, 0x1C);
        return;
    }
    if (d < -0xAA)
    {
        s17a_800DEBB4(work, 3, 0x1B);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(work, 3, 0x1A);
        return;
    }

    if (work->field_0724 == 1)
    {
        work->field_0724 = 3;
    }
    else if (work->field_0724 == 2)
    {
        work->field_0724 = 4;
    }
    else if (work->field_0724 == 5)
    {
        work->field_0724 = 7;
    }
    else if (work->field_0724 == 6)
    {
        work->field_0724 = 8;
    }
    else if (work->field_0724 == 9)
    {
        work->field_0724 = -1;
    }

    s17a_800DEBB4(work, 0, 0);
}

void s17a_800DE43C(MGRexWork *work)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (work->field_1960 == 0)
    {
        return;
    }

    if (work->field_0720 == 1)
    {
        rot = work->field_0688;
    }
    else if (work->field_0720 == 2)
    {
        rot = work->field_06A8;
    }

    diff.vx = (rot.vx - work->control.mov.vx) >> 2;
    diff.vy = (rot.vy - work->control.mov.vy) >> 2;
    diff.vz = (rot.vz - work->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - work->field_1A3C;
    d &= 0xFFF;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (work->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            work->field_0724 = 1;
        }
        else
        {
            work->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        work->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (work->field_0724 == 3)
        {
            work->field_0724 = 5;
        }
        else if (work->field_0724 == 4)
        {
            work->field_0724 = 6;
        }
    }

    if (work->field_0720 == 1)
    {
        if (work->field_0688.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_0690.pad == 0)
        {
            work->field_0724 = -1;
        }
    }
    else if (work->field_0720 == 2)
    {
        if (work->field_06A8.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_06B0.pad == 0)
        {
            work->field_0724 = -1;
        }
    }

    if (work->field_0724 == 3 || work->field_0724 == 7)
    {
        s17a_800DEBB4(work, 0xA, 0);
        return;
    }
    if (work->field_0724 == 4 || work->field_0724 == 8)
    {
        s17a_800DEBB4(work, 0xB, 0);
        return;
    }
    if (work->field_0724 != 1 && work->field_0724 != 2 && work->field_0724 != 5 &&
        work->field_0724 != 6 && work->field_0724 != 9)
    {
        return;
    }

    if (work->field_0724 == 2 || work->field_0724 == 6)
    {
        d = (d + 0x800) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (work->field_0724 == 9)
    {
        if (work->field_0720 == 1)
        {
            t = work->field_0690.vy;
        }
        else if (work->field_0720 == 2)
        {
            t = work->field_06B0.vy;
        }
        d = (t - *(u_short *)&work->field_1A3C) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x72)
    {
        s17a_800DEBB4(work, 3, 0x2A);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(work, 3, 0x2B);
        return;
    }

    if (work->field_0724 == 1)
    {
        work->field_0724 = 3;
    }
    else if (work->field_0724 == 2)
    {
        work->field_0724 = 4;
    }
    else if (work->field_0724 == 5)
    {
        work->field_0724 = 7;
    }
    else if (work->field_0724 == 6)
    {
        work->field_0724 = 8;
    }
    else if (work->field_0724 == 9)
    {
        work->field_0724 = -1;
    }

    s17a_800DEBB4(work, 0, 0);
}
