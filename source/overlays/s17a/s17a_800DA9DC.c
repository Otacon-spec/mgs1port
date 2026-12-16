#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "game/target.h"
#include "menu/menuman.h"
#include "takabe/thing.h"
#include "takabe/fadeio.h"

typedef struct
{
    /* 0x0000 */ GV_ACT          actor;
    /* 0x0020 */ SVECTOR         field_0020;
    /* 0x0028 */ short           pad_0028;
    /* 0x002A */ short           field_002A;
    /* 0x002C */ char            pad_002C[0x70];
    /* 0x009C */ OBJECT          body[3];
    /* 0x0348 */ MATRIX          light;
    /* 0x0368 */ char            pad_0368[0x20];
    /* 0x0388 */ int             field_0388;
    /* 0x038C */ int             field_038C;
    /* 0x0390 */ char            pad_0390[0x9C];
    /* 0x042C */ CONTROL         control;
    /* 0x04A8 */ TARGET         *target;
    /* 0x04AC */ CONTROL         control2;
    /* 0x0528 */ TARGET         *target2;
    /* 0x052C */ CONTROL         control3;
    /* 0x05A8 */ TARGET         *target3;
    /* 0x05AC */ char            pad_05AC[0x10];
    /* 0x05BC */ int             field_05BC;
    /* 0x05C0 */ int             field_05C0;
    /* 0x05C4 */ int             field_05C4;
    /* 0x05C8 */ int             field_05C8;
    /* 0x05CC */ char            pad_05CC[0x130];
    /* 0x06FC */ int             field_06FC;
    /* 0x0700 */ char            pad_0700[0x20];
    /* 0x0720 */ int             field_0720;
    /* 0x0724 */ int             field_0724;
    /* 0x0728 */ char            pad_0728[0x30];
    /* 0x0758 */ int             field_0758;
    /* 0x075C */ int             field_075C;
    /* 0x0760 */ int             field_0760;
    /* 0x0764 */ int             field_0764;
    /* 0x0768 */ int             field_0768;
    /* 0x076C */ int             field_076C;
    /* 0x0770 */ int             field_0770;
    /* 0x0774 */ int             field_0774;
    /* 0x0778 */ char            pad_0778[0xFEC];
    /* 0x1764 */ int             proc_a;
    /* 0x1768 */ int             proc_b;
    /* 0x176C */ char            pad_176C[0x28];
    /* 0x1794 */ OBJECT          body3;
    /* 0x1878 */ char            pad_1878[0x24];
    /* 0x189C */ OBJECT_NO_ROTS  field_189C;
    /* 0x18C0 */ char            pad_18C0[0xA0];
    /* 0x1960 */ int             field_1960;
    /* 0x1964 */ int             field_1964;
    /* 0x1968 */ int             field_1968;
    /* 0x196C */ int             field_196C;
    /* 0x1970 */ char            pad_1970[0x10];
    /* 0x1980 */ int             field_1980;
    /* 0x1984 */ int             pad_1984;
    /* 0x1988 */ int             field_1988;
    /* 0x198C */ short           field_198C;
    /* 0x198E */ short           field_198E;
    /* 0x1990 */ char            pad_1990[0x1C];
    /* 0x19AC */ CONTROL         control4;
    /* 0x1A28 */ char            pad_1A28[0x04];
    /* 0x1A2C */ SVECTOR         field_1A2C;
    /* 0x1A34 */ char            pad_1A34[0x74];
    /* 0x1AA8 */ int             field_1AA8;
    /* 0x1AAC */ int             pad_1AAC;
    /* 0x1AB0 */ MENU_BAR_CONF   field_1AB0;
    /* 0x1ABC */ int             field_1ABC;
    /* 0x1AC0 */ int             field_1AC0;
    /* 0x1AC4 */ int             field_1AC4;
    /* 0x1AC8 */ char            pad_1AC8[0x28];
} MGRexWork;

SVECTOR s17a_800C5204 = { 1500, 1500, 1500 };
SVECTOR s17a_800C520C = { 400, 600, 400 };
SVECTOR s17a_800C5214 = { 750, 70, 2932 };
SVECTOR s17a_800C521C = { 750, 70, 3432 };
SVECTOR s17a_800C5224 = { 0, -500, 1000 };

extern void s17a_800E3C7C(MGRexWork *work);
extern void s17a_800DD910(MGRexWork *work);
extern void s17a_800DF3E8(MGRexWork *work);
extern void s17a_800E0328(MGRexWork *work);
extern void s17a_800DFAE8(MGRexWork *work);
extern void s17a_800DFF74(MGRexWork *work);
extern void s17a_800DF720(MGRexWork *work);
extern void s17a_800E3BA8(MGRexWork *work, int arg);
extern void *s17a_800DCA8C(MATRIX *mat, SVECTOR *offset, int flag, int time);

void s17a_800DA9DC(MGRexWork *work)
{
    SVECTOR pos;

    work->field_0758--;
    if (work->field_0758 < 0)
    {
        work->field_0758 = 0;
    }
    work->field_075C--;
    if (work->field_075C < 0)
    {
        work->field_075C = 0;
    }
    work->field_0760--;
    if (work->field_0760 < 0)
    {
        work->field_0760 = 0;
    }
    work->field_0764--;
    if (work->field_0764 < 0)
    {
        work->field_0764 = 0;
    }
    work->field_0768--;
    if (work->field_0768 < 0)
    {
        work->field_0768 = 0;
    }
    work->field_076C--;
    if (work->field_076C < 0)
    {
        work->field_076C = 0;
    }
    work->field_0770--;
    if (work->field_0770 < 0)
    {
        work->field_0770 = 0;
    }
    work->field_0774--;
    if (work->field_0774 < 0)
    {
        work->field_0774 = 0;
    }

    s17a_800E3C7C(work);

    switch (work->field_1980)
    {
    case 0:
        work->field_06FC = 1;
        s17a_800DD910(work);
        break;

    case 1:
        if (work->field_1988 == 0 || GM_DifficultyFlag <= 0)
        {
            work->field_06FC = 1;
            s17a_800DD910(work);
        }
        else
        {
            s17a_800DF3E8(work);
            switch (work->field_06FC)
            {
            case 2:
                s17a_800DD910(work);
                break;
            case 3:
                s17a_800E0328(work);
                break;
            case 4:
                s17a_800DFAE8(work);
                break;
            case 5:
                s17a_800DFF74(work);
                break;
            case 6:
                s17a_800DF720(work);
                break;
            case 7:
                break;
            default:
                work->field_06FC = 2;
                break;
            }
        }
        break;

    case 2:
        s17a_800DF3E8(work);
        switch (work->field_06FC)
        {
        case 2:
            s17a_800DD910(work);
            break;
        case 3:
            s17a_800E0328(work);
            break;
        case 4:
            s17a_800DFAE8(work);
            break;
        case 5:
            s17a_800DFF74(work);
            break;
        case 6:
            s17a_800DF720(work);
            break;
        case 7:
            break;
        default:
            work->field_06FC = 2;
            break;
        }
        break;
    }

    if (work->field_0720 == 0 && work->field_05BC > 0 && work->target == NULL)
    {
        work->target = GM_AllocTarget();
        GM_SetTarget(work->target, 0x94, 2, &s17a_800C5204);
        GM_SetPowerTarget(work->target, 1, -1, work->field_05BC, 0,
                          &DG_ZeroVector);
        GM_InitControl(&work->control, work->field_0388, work->field_038C);
        GM_ConfigControlAttribute(&work->control, 1);
    }
    if (work->field_0720 == 0 && work->field_05BC <= 0 && work->target == NULL &&
        work->field_05C4 > 0 && work->target2 == NULL)
    {
        work->target2 = GM_AllocTarget();
        GM_SetTarget(work->target2, 0x94, 2, &s17a_800C520C);
        GM_SetPowerTarget(work->target2, 1, -1, work->field_05C4, 0,
                          &DG_ZeroVector);
        GM_InitControl(&work->control2, work->field_0388, work->field_038C);
        GM_ConfigControlAttribute(&work->control2, 1);
    }

    if (work->target != NULL)
    {
        DG_SetPos(&work->body[0].objs->objs[6].world);
        DG_PutVector(&s17a_800C5214, &pos, 1);
        GM_MoveTarget(work->target, &pos);
        work->control.mov = pos;

        if (work->target->damaged)
        {
            work->target->damaged = 0;
            work->field_076C = work->field_05C0;
            s17a_800E3BA8(work, 2);
            work->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetPan(&pos, 0xB0, 0x3F);
            work->field_1968 = 0x3C;
            s17a_800DCA8C(&work->body[0].objs->objs[6].world,
                          &s17a_800C521C, 1, 0x5A);
        }

        work->field_05BC = work->target->vital;
        work->field_1AC4 = work->field_05BC;
        if (work->field_1AC4 < 0)
        {
            work->field_1AC4 = 0;
        }

        if (work->field_05BC <= 0)
        {
            GM_FreeControl(&work->control);
            GM_FreeTarget(work->target);
            work->target = NULL;
            GM_FreeObject((OBJECT *)&work->field_189C);
            GM_InitObjectNoRots(&work->field_189C, GV_StrCode("radar_f2"),
                                0x15D, 0);
            GM_ConfigObjectLight((OBJECT *)&work->field_189C, &work->light);
            GM_ConfigObjectRoot((OBJECT *)&work->field_189C, &work->body[0], 6);
            if (work->target3 != NULL)
            {
                GM_FreeControl(&work->control3);
                GM_FreeTarget(work->target3);
                work->target3 = NULL;
            }
            work->field_0720 = 2;
        }
        else
        {
            if (work->field_1968 != 0)
            {
                work->target->class = 1;
                work->field_1968--;
            }
            else
            {
                work->target->class = 0x14;
            }
        }
    }

    if (work->target2 != NULL)
    {
        pos.vx = *(u_short *)&work->body3.objs->objs[1].world.t[0];
        pos.vy = *(u_short *)&work->body3.objs->objs[1].world.t[1];
        pos.vz = *(u_short *)&work->body3.objs->objs[1].world.t[2];
        GM_MoveTarget(work->target2, &pos);
        work->control2.mov = pos;

        if (work->target2->damaged)
        {
            work->target2->damaged = 0;
            work->field_0770 = work->field_05C8;
            s17a_800E3BA8(work, 2);
            work->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetMode(&pos, 0xBE, 1);
            GM_SeSetMode(&pos, 0x82, 1);
            work->field_1968 = 0x3C;
            s17a_800DCA8C(&work->body3.objs->objs[1].world, &s17a_800C5224, 1,
                          0x5A);
        }

        work->field_05C4 = work->target2->vital;
        work->field_1AC4 = work->field_05C4;
        if (work->field_1AC4 < 0)
        {
            work->field_1AC4 = 0;
        }

        if (work->field_05C4 <= 0)
        {
            GM_FreeControl(&work->control2);
            GM_FreeTarget(work->target2);
            work->target2 = NULL;
            if (work->target3 != NULL)
            {
                GM_FreeControl(&work->control3);
                GM_FreeTarget(work->target3);
                work->target3 = NULL;
            }
            work->field_0720 = 1;
        }
        else
        {
            if (work->field_1968 != 0)
            {
                work->target2->class = 1;
                work->field_1968--;
            }
            else
            {
                work->target2->class = 0x14;
            }
        }
    }

    MENU_DrawBar2(0x1C, 1500 * work->field_1AC0 / work->field_1ABC,
                  1500 * work->field_1AC4 / work->field_1ABC, 0x5DC,
                  &work->field_1AB0);

    if ((u_int)(work->field_0720 - 1) < 2)
    {
        work->field_0724 = 0;
        work->field_1AA8 = 0;
        work->field_196C = work->field_196C + 1;
        GM_ConfigControlAttribute(&work->control4, 1);
        THING_Msg_SendMessage(0x3B49, 0x5E8B);
        NewFadeInOut(2, 0x1E);
    }
}
