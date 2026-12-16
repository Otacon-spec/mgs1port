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
extern SVECTOR s17a_800C5248[14];
extern int     s17a_800C52B8[];

/* Front / right / left probe offsets (in .rodata). */
static const SVECTOR s17a_800E5C84 = { 0, 0, 20000, 0 };
static const SVECTOR s17a_800E5C8C = { 20000, 0, 0, 0 };
static const SVECTOR s17a_800E5C94 = { -20000, 0, 0, 0 };

extern int  s17a_800DE8CC(MGRexWork *work, SVECTOR *mov, int rot);
extern int  s17a_800DE900(SVECTOR *base, VECTOR *vec, SVECTOR *out, int len);
extern void s17a_800DEBB4(MGRexWork *work, int action, int arg);

void s17a_800DD910(MGRexWork *work)
{
    MATRIX          mat;
    SVECTOR         pos;
    MGRexHitScratch hit;
    long            flag3;
    long            flag2;
    int             hp;
    int             dmg;
    int             anim;
    int             th;
    int             ahp;
    SVECTOR        *tbl;

    if (work->field_1960 == 0)
    {
        return;
    }

    hp = work->field_1A38;
    dmg = work->field_1A34;
    ahp = abs(hp);
    rcos(hp);

    if (ahp >= (th = (work->field_1A58 == 0 ? 0x71 : 0x238)))
    {
        work->field_1A58 = 0;

        if (hp > 0)
        {
            if (hp >= 0x2AB)
            {
                anim = 0x19;
                tbl = &s17a_800C5248[5];
            }
            else if (hp >= 0x239)
            {
                anim = 0x18;
                tbl = &s17a_800C5248[4];
            }
            else if (hp >= 0x1C8)
            {
                anim = 0x17;
                tbl = &s17a_800C5248[3];
            }
            else if (hp >= 0x156)
            {
                anim = 0x16;
                tbl = &s17a_800C5248[2];
            }
            else if (hp >= 0xE4)
            {
                anim = 0x15;
                tbl = &s17a_800C5248[1];
            }
            else
            {
                anim = 0x14;
                tbl = &s17a_800C5248[0];
            }
        }
        else
        {
            if (hp < -0x2AA)
            {
                anim = 0x1F;
                tbl = &s17a_800C5248[11];
            }
            else if (hp < -0x238)
            {
                anim = 0x1E;
                tbl = &s17a_800C5248[10];
            }
            else if (hp < -0x1C7)
            {
                anim = 0x1D;
                tbl = &s17a_800C5248[9];
            }
            else if (hp < -0x155)
            {
                anim = 0x1C;
                tbl = &s17a_800C5248[8];
            }
            else if (hp < -0xE3)
            {
                anim = 0x1B;
                tbl = &s17a_800C5248[7];
            }
            else
            {
                anim = 0x1A;
                tbl = &s17a_800C5248[12];
            }
        }

        if (s17a_800DE8CC(work, tbl, tbl->pad) == 0 || dmg >= 0x4269)
        {
            s17a_800DEBB4(work, 3, anim);
            return;
        }

        if (hp >= 0x401 && s17a_800C52B8[0] == 0 &&
            s17a_800DE8CC(work, (tbl = &s17a_800C5248[11]), tbl->pad) == 0)
        {
            s17a_800DEBB4(work, 3, 0x1F);
            s17a_800C52B8[0] = 1;
            return;
        }
        if (hp < 0x400 && s17a_800C52B8[0] == 0 &&
            s17a_800DE8CC(work, (tbl = &s17a_800C5248[5]), tbl->pad) == 0)
        {
            s17a_800DEBB4(work, 3, 0x19);
            s17a_800C52B8[0] = 1;
            return;
        }
        s17a_800C52B8[0] = 0;

        if (s17a_800DE8CC(work, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }
        if (work->field_1950 == 2)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }
        s17a_800DEBB4(work, 2, 0);
    }
    else if (dmg < 0x2710 && (work->field_1980 != 1 || work->field_1950 != 1))
    {
        int     a;
        int     b;
        int     c;
        int     fwd_hit;
        int     near;

        work->field_1A58 = 0;

        if (s17a_800DE8CC(work, &s17a_800C5248[13], 0) == 0)
        {
            s17a_800DEBB4(work, 2, 0);
            return;
        }

        near = fwd_hit = 0;

        hit.hit3.fwd = s17a_800E5C84;
        hit.hit3.right = s17a_800E5C8C;
        hit.hit3.left = s17a_800E5C94;

        ReadRotMatrix(&mat);
        pos.vx = *(u_short *)&mat.t[0];
        pos.vy = *(u_short *)&mat.t[1];
        pos.vz = *(u_short *)&mat.t[2];

        RotTrans(&hit.hit3.fwd, &hit.hit3.vf, &flag3);
        RotTrans(&hit.hit3.right, &hit.hit3.vr, &flag3);
        RotTrans(&hit.hit3.left, &hit.hit3.vl, &flag3);

        hit.hit3.vf.vx *= 4;
        hit.hit3.vf.vy *= 4;
        hit.hit3.vf.vz *= 4;
        hit.hit3.vr.vx *= 4;
        hit.hit3.vr.vy *= 4;
        hit.hit3.vr.vz *= 4;
        hit.hit3.vl.vx *= 4;
        hit.hit3.vl.vy *= 4;
        hit.hit3.vl.vz *= 4;

        a = s17a_800DE900(&pos, &hit.hit3.vf, &hit.hit3.out, 0x13880);
        b = s17a_800DE900(&pos, &hit.hit3.vr, &hit.hit3.out, 0x13880);
        c = s17a_800DE900(&pos, &hit.hit3.vl, &hit.hit3.out, 0x13880);

        if (c < b)
        {
            fwd_hit = (a < b);
        }
        else if (a < c)
        {
            near = 1;
        }

        if (fwd_hit)
        {
            s17a_800DEBB4(work, 3, 0x16);
            return;
        }
        if (near)
        {
            s17a_800DEBB4(work, 3, 0x1C);
            return;
        }
        if (work->field_1950 == 1)
        {
            s17a_800DEBB4(work, 2, 0);
            return;
        }
        s17a_800DEBB4(work, 1, 0);
    }
    else if (dmg >= 0x61A9)
    {
        int     a;
        int     b;

        if (s17a_800DE8CC(work, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }

        hit.hit2.right = s17a_800E5C8C;
        hit.hit2.left = s17a_800E5C94;
        work->field_1A58 = 1;

        ReadRotMatrix(&mat);
        pos.vx = *(u_short *)&mat.t[0];
        pos.vy = *(u_short *)&mat.t[1];
        pos.vz = *(u_short *)&mat.t[2];

        RotTrans(&hit.hit2.right, &hit.hit2.vr, &flag2);
        RotTrans(&hit.hit2.left, &hit.hit2.vl, &flag2);

        hit.hit2.vr.vx *= 4;
        hit.hit2.vr.vy *= 4;
        hit.hit2.vr.vz *= 4;
        hit.hit2.vl.vx *= 4;
        hit.hit2.vl.vy *= 4;
        hit.hit2.vl.vz *= 4;

        a = s17a_800DE900(&pos, &hit.hit2.vr, &hit.hit2.out, 0x13880);
        b = s17a_800DE900(&pos, &hit.hit2.vl, &hit.hit2.out, 0x13880);

        if (b < a)
        {
            s17a_800DEBB4(work, 3, 0x16);
            return;
        }
        s17a_800DEBB4(work, 3, 0x1C);
    }
    else
    {
        work->field_1A58 = 0;
        s17a_800DEBB4(work, 0, 0);
    }
}

