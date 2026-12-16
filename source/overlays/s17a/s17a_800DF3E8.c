/* Metal Gear REX core - target/attack-range helpers.
 *
 * Two functions of the large mgrex core TU, overlay s17a:
 *   s17a_800DF3E8  0x800DF3E8..0x800DF720  (206 words)
 *   s17a_800DF720  0x800DF720..0x800DFAE8  (242 words)
 *
 * Both are called from the REX exec state machine (s17a_800DA9DC) before it
 * dispatches on work->field_6FC.
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "game/control.h"
#include "game/target.h"

typedef struct
{
    /* 0x0000 */ GV_ACT   actor;
    /* 0x0020 */ CONTROL  control;
    /* 0x009C */ OBJECT   body[3];
    /* 0x0348 */ char     pad_0348[0x54];
    /* 0x039C */ TARGET   target[2];
    /* 0x042C */ char     pad_042C[0x1C4];
    /* 0x05F0 */ int      field_5F0;
    /* 0x05F4 */ char     pad_05F4[0x108];
    /* 0x06FC */ int      field_6FC;
    /* 0x0700 */ int      field_700;
    /* 0x0704 */ char     pad_0704[0x58];
    /* 0x075C */ int      field_75C;
    /* 0x0760 */ char     pad_0760[0x04];
    /* 0x0764 */ int      field_764;
    /* 0x0768 */ int      field_768;
    /* 0x076C */ char     pad_076C[0x11DC];
    /* 0x1948 */ TARGET  *field_1948;
    /* 0x194C */ TARGET  *field_194C;
    /* 0x1950 */ int      field_1950;
    /* 0x1954 */ char     pad_1954[0x0C];
    /* 0x1960 */ int      field_1960;
    /* 0x1964 */ char     pad_1964[0x24];
    /* 0x1988 */ int      field_1988;
    /* 0x198C */ char     pad_198C[0xA0];
    /* 0x1A2C */ SVECTOR  field_1A2C;
    /* 0x1A34 */ int      field_1A34;
    /* 0x1A38 */ int      field_1A38;
    /* 0x1A3C */ char     pad_1A3C[0x20];
    /* 0x1A5C */ int      field_1A5C;
    /* 0x1A60 */ int      field_1A60;
    /* 0x1A64 */ int      field_1A64;
} MGRexWork;

extern SVECTOR  GM_PlayerPosition;
extern int      GM_GameOverTimer;
extern MATRIX   DG_ZeroMatrix;
extern SVECTOR  DG_ZeroVector;

SVECTOR  s17a_800C52E4[2] = { { 4000, 0, 6500 }, { -4000, 0, 6500 } };
SVECTOR  s17a_800C52F4 = { 4000, 1000, 4000 };
TARGET   SECTION(".bss") s17a_800E5E60;

extern int  s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern void *NewWindcrcl_800CF6BC(MATRIX *world, int arg1);

int s17a_800DF3E8(MGRexWork *work)
{
    SVECTOR vec;
    SVECTOR out[2];
    SVECTOR diff;
    int     d0;
    int     d1;
    int     y;

    if (work->field_1988 == 0)
    {
        vec = GM_PlayerPosition;
    }
    else
    {
        vec = work->field_1A2C;
    }

    if (work->field_1960 != 1)
    {
        return -1;
    }

    /* states 3..6 already own the actor this frame */
    if ((unsigned int)(work->field_6FC - 3) < 4)
    {
        return -1;
    }

    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_PutVector(s17a_800C52E4, out, 2);

    diff.vy = 0;
    diff.vx = (vec.vx - out[0].vx) >> 2;
    diff.vz = (vec.vz - out[0].vz) >> 2;
    d0 = GV_VecLen3(&diff) << 2;

    diff.vy = 0;
    diff.vx = (vec.vx - out[1].vx) >> 2;
    diff.vz = (vec.vz - out[1].vz) >> 2;
    d1 = GV_VecLen3(&diff) << 2;

    if (d0 < 2500 || d1 < 2500)
    {
        if (d0 < d1)
        {
            s17a_800DEBB4(work, 7, 0);
        }
        else
        {
            s17a_800DEBB4(work, 8, 0);
        }
        work->field_1A64 = 0x1A;
        work->field_700 = 4;
        work->field_1A60 = 0;
        work->field_6FC = 6;
        return 0;
    }

    if (work->field_764 == 0 && work->field_1A5C == 0)
    {
        y = work->field_1A38;
        /* z window 0xBB9..0x3A97, |dy| < 0x71 */
        if ((unsigned int)(work->field_1A34 - 0xBB9) < 0x2EDF && ABS(y) < 0x71)
        {
            s17a_800DEBB4(work, 5, 0);
            work->field_1A60 = 0;
            /* inverted condition: keeps cc1psx's bgtz + swapped constants */
            work->field_1A64 = (GM_DifficultyFlag <= 0) ? 0x28 : 0x19;
            work->field_700 = 2;
            work->field_6FC = 4;
            return 0;
        }
    }

    if (work->field_75C == 0 && work->field_1A5C == 0)
    {
        y = work->field_1A38;
        /* z window 0x32C9..0x4E1F, |dy| < 0x71 */
        if ((unsigned int)(work->field_1A34 - 0x32C9) < 0x1B57 && ABS(y) < 0x71)
        {
            s17a_800DEBB4(work, 6, 0);
            work->field_700 = 1;
            work->field_1A64 = work->field_5F0 << 1;
            work->field_1A60 = 0;
            work->field_6FC = 5;
            return 0;
        }
    }

    if (work->field_768 != 0 && work->field_1A5C == 0)
    {
        work->field_6FC = 2;
        return 0;
    }

    y = work->field_1A38;
    /* z window 0x3A99..0x61A7, |dy| < 0xE3 */
    if ((unsigned int)(work->field_1A34 - 0x3A99) < 0x270F && ABS(y) < 0xE3)
    {
        s17a_800DEBB4(work, 4, 0);
        work->field_1A64 = 0x78;
        work->field_1A60 = 0;
        work->field_700 = 3;
        work->field_6FC = 3;
        return 0;
    }

    work->field_6FC = 2;
    return 0;
}

int s17a_800DF720(MGRexWork *work)
{
    TARGET  *target;
    DG_OBJ  *obj;
    SVECTOR  vec;
    MATRIX   mat;
    int      n;
    int      ret;
    int      vital;

    if (work->field_1A64 == 0)
    {
        work->field_6FC = 2;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (!((unsigned int)(work->field_1950 - 7) < 2 && work->field_1960 == 1))
    {
        if (work->field_1A60 == 0)
        {
            if (work->body[0].action == 0xD)
            {
                work->field_1948->class &= ~TARGET_PUSH;
            }
            else if (work->body[0].action == 0xE)
            {
                work->field_194C->class &= ~TARGET_PUSH;
            }
            return 0;
        }

        work->field_6FC = 2;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (work->field_1950 == 7)
    {
        obj = &work->body[1].objs->objs[8];
        target = &work->target[0];
    }
    else
    {
        obj = &work->body[2].objs->objs[8];
        target = &work->target[1];
    }

    if (work->field_1A60 == 0)
    {
        work->field_1A60 = 1;
    }

    n = work->field_1A64 - 1;
    work->field_1A64 = n;
    /* target keeps following the body while the timer is still above 0x18 */
    if (n >= 0x19)
    {
        /* retail reads the low half of each fixed point translation word */
        vec.vx = (u_short)obj->world.t[0];
        vec.vy = (u_short)obj->world.t[1];
        vec.vz = (u_short)obj->world.t[2];
        GM_MoveTarget(target, &vec);
        vital = target->vital;
        ret = GM_PowerTarget(target);
        target->vital = vital;
    }
    else
    {
        ret = 0;
    }

    if (ret != 0 && GM_GameOverTimer == 0)
    {
        work->field_1A60 = 2;
    }

    if (work->field_1A64 == 0x19)
    {
        SetRotMatrix(&DG_ZeroMatrix);
        if (work->field_1950 == 7)
        {
            SetTransMatrix(&work->body[1].objs->objs[8].world);
        }
        else
        {
            SetTransMatrix(&work->body[2].objs->objs[8].world);
        }
        ReadRotMatrix(&mat);
        mat.t[1] = 0;
        NewWindcrcl_800CF6BC(&mat, 4000);
        return 0;
    }

    if (work->field_1A64 == 0x18)
    {
        work->field_1948->class |= TARGET_PUSH;
        work->field_194C->class |= TARGET_PUSH;
        if (work->field_1A60 == 2)
        {
            work->field_1A64 = -1;
        }
        if (GM_DifficultyFlag > 0)
        {
            GM_SetTarget(&s17a_800E5E60, 4, NO_SIDE, &s17a_800C52F4);
            GM_SetPowerTarget(&s17a_800E5E60, POWER_DECREASE, -1, 0, 0,
                              &DG_ZeroVector);
            s17a_800E5E60.center.vx = (u_short)obj->world.t[0];
            s17a_800E5E60.center.vy = (u_short)obj->world.t[1];
            s17a_800E5E60.center.vz = (u_short)obj->world.t[2];
            GM_PowerTarget(&s17a_800E5E60);
        }
        return 0;
    }

    if (work->field_1A64 == -0x14 || work->field_1A64 == -0x3C
        || work->field_1A64 == -0x46)
    {
        if (work->field_1950 == 7)
        {
            if (work->body[1].action2 != 0x2D)
            {
                GM_ConfigObjectOverride(&work->body[1], 0x2D, 0, 4, 0xF00);
            }
        }
        else
        {
            if (work->body[2].action2 != 0x2E)
            {
                GM_ConfigObjectOverride(&work->body[2], 0x2E, 0, 4, 0xF00);
            }
        }
        return 0;
    }

    if (work->field_1A64 == -0x64)
    {
        if (GM_GameOverTimer == 0)
        {
            work->field_1A64 = 3;
        }
        return 0;
    }

    if (work->field_1950 == 7)
    {
        if (work->body[1].time2 != 0)
        {
            work->body[1].action2 = 0;
            work->body[1].m_ctrl->info1.mask = 0;
            work->body[1].m_ctrl->info2.mask = 0xFFFF;
        }
    }
    else
    {
        if (work->body[2].time2 != 0)
        {
            work->body[2].action2 = 0;
            work->body[2].m_ctrl->info1.mask = 0;
            work->body[2].m_ctrl->info2.mask = 0xFFFF;
        }
    }
    return 0;
}
