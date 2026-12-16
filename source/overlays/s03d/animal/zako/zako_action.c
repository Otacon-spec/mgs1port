#include "zako_internal.h"

int s03d_800CD61C(Work *work)
{
    TARGET *t = work->field_8FC;

    if (t->damaged & TARGET_CAPTURE)
    {
        if (t->a_mode == 0x24)
        {
            work->field_8E8 = s03d_800CEE3C;
            work->field_8F0 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_ConfigMotionAdjust(&work->body, 0);
            t->damaged = 0;
        }
        else
        {
            work->field_8E8 = s03d_800CF194;
            work->field_8F0 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_ConfigMotionAdjust(&work->body, 0);
            t->damaged = 0;
        }
        return 1;
    }
    return 0;
}
int Zako_800CD6A8(Work *work)
{
    TARGET *t = work->field_8FC;

    if (t->damaged & 4)
    {
        if (t->a_mode == 1)
        {
            t->force = DG_ZeroVector;
            if (t->vital <= 0)
            {
                return 1;
            }
        }
        t->damage = 0;
        t->damaged = 0;
    }
    return 0;
}
int Zako_800CD720(SVECTOR *vec)
{
    int x = vec->vx;
    int y = vec->vy;
    int z = vec->vz;

    return ABS(x) + ABS(y) + ABS(z);
}
int s03d_800CD75C(Work *work)
{
    TARGET *target;

    target = work->field_8FC;
    if (!(target->damaged & TARGET_POWER))
    {
        return 0;
    }

    switch (target->a_mode)
    {
    case 3:
        target->force = DG_ZeroVector;
        if (target->faint <= 0)
        {
            work->field_8DC = 1;
            s03d_SetZakoMode(work, s03d_800CFB04);
        }
        else
        {
            s03d_SetZakoMode(work, s03d_800CFA04);
        }
        break;

    case 4:
        work->field_8DC = 0;
        s03d_SetZakoMode(work, s03d_800CFB04);
        break;

    case 1:
        target->force = DG_ZeroVector;
        if (target->vital <= 0)
        {
            if (target->vital != work->field_BA2 - 64)
            {
                work->field_BA0 = 1;
                printf(" meryl KILLED !!! \n");
            }
            else
            {
                printf(" SNAKE KILLED !!! \n");
            }
            work->field_8DC = 1;
            s03d_SetZakoMode(work, s03d_800CFB04);
        }
        else
        {
            s03d_SetZakoMode(work, s03d_800CFA04);
        }
        break;

    case 2:
        if (Zako_800CD720(&target->force) < 100)
        {
            work->field_8DC = 3;
        }
        else
        {
            work->field_8DC = 2;
        }
        s03d_SetZakoMode(work, s03d_800CFB04);
        break;

    case 5:
        work->field_8DC = 3;
        s03d_SetZakoMode(work, s03d_800CFB04);
        break;

    case 8:
        s03d_SetZakoMode(work, s03d_800CF4D4);
        break;

    case 9:
        s03d_SetZakoMode(work, s03d_800CF548);
        break;

    case 6:
    case 7:
        goto clear_target;
    }

clear_target:
    target->damage = 0;
    target->damaged = 0;
    return 1;
}

const char s03d_dword_800DB500[] = "aaa reset wait zone id = %d z=%d\n";
const char s03d_dword_800DB524[] = "bbb reset fight zone id = %d z=%d\n";
const SVECTOR s03d_dword_800DB548 = {-200, 1000, 600, 0};
const SVECTOR s03d_dword_800DB550 = {5, 0, 100, 0};
const SVECTOR s03d_dword_800DB558 = {400, 1000, 400, 0};
const int s03d_dword_800DB560 = 0;

int s03d_800CD984(Work *work)
{
    if (work->control.mov.vx < 0x1194)
    {
        return 0;
    }
    if (work->control.mov.vz >= 0xBB9 || !(GM_GameStatus & 2))
    {
        return 0;
    }

    work->field_8E8 = s03d_800CF548;
    work->field_8F0 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust(&work->body, 0);
    return 1;
}
int Zako_800CDA04(Work *work)
{
    int a = s03d_800CD61C(work);
    int b = s03d_800CD75C(work);
    int c = s03d_800CD984(work);

    if (a | b | c)
    {
        work->field_8FC->class = 1;
        return 1;
    }
    return 0;
}
void Zako_800CDA70(Work *work)
{
    TARGET *t = work->field_8FC;
    int     b14 = work->param.life;
    int     b16 = work->param.max_life;

    GM_SetTarget(t, 0x9E, 2, (SVECTOR *)&s03d_dword_800C39B0);
    GM_SetPowerTarget(t, 1, -1, b14, b16, (SVECTOR *)&s03d_dword_800C39B8);
    GM_SetCaptureTarget(t, -1, b16, NULL, NULL);
    GM_TargetBody(t, &work->body.objs->objs[1].world);
    GM_SetTarget(&work->field_900, 4, 1, (SVECTOR *)&s03d_dword_800C39C0);
    GM_SetPowerTarget(&work->field_900, 7, 5, 0, 3, (SVECTOR *)&s03d_dword_800C39C8);
}
void s03d_800CDB5C(ZakoCdbWork *work)
{
    CONTROL *control;
    HZD_ZON *zone;
    int      zone_id;

    control = &work->control;
    work->field_B04 = ZakoCom_800D4038();
    work->field_B00 = 1;
    GM_ConfigControlAttribute(control, 0xD);
    Zako_800CDA70((Work *)work);

    if (s03d_dword_800DC2F8 < 4)
    {
        zone_id = work->field_B08 * 2 + 0x19;
        printf(s03d_dword_800DB500, work->field_B08, zone_id);
    }
    else
    {
        zone_id = ((ZakoComZoneData *)&s03d_dword_800DC310)->field_38[work->field_B08 % 2];
        printf(s03d_dword_800DB524, work->field_B08, zone_id);
    }

    zone = control->map->hzd->def->zones + zone_id;
    control->mov.vx = zone->x;
    control->mov.vy = zone->y + 0x3E8;
    control->mov.vz = zone->z;
    if (work->field_B08 == 2)
    {
        control->mov.vz += 0x1F4;
    }

    control->map = GM_GetMap(work->field_B54);
    work->field_AC8 = 0;
    work->field_ACA = 0;
    work->field_ACC = 0;
    work->field_ACE = 0;
    work->field_AD0 = 0;
    work->field_AD4 = work->field_994 - 1;
    work->field_B5C = work->field_B50;
    work->field_B48 = work->field_B40;
    work->field_B22 = 0x200;
    work->field_B24 = 0xFA0;
    work->field_B28 = 0;
    work->field_B20 = 0;
    work->field_AE8 = 0;
    work->field_ADC = 1;
    work->field_BA0 = 0;
    work->field_B60 = work->field_B54;
    work->field_B80 = work->field_B40;
    work->field_B74 = work->field_B50;
    work->field_B58 = work->field_B74;
}
int Zako_800CDD40(int from, int to)
{
    int dir;

    if (to < 0)
    {
        return 0;
    }
    if (from < 0)
    {
        return 0;
    }
    dir = GV_DiffDirS(from, to);
    if ((unsigned int)(dir + 0x380) >= 0x701)
    {
        return 0;
    }
    if (dir >= 0)
    {
        return 1;
    }
    return 2;
}
void Zako_800CDD94(Work *work)
{
    int diff;
    int v;

    diff = GM_PlayerBody->objs->objs[6].world.t[1] -
           work->body.objs->objs[6].world.t[1];
    v = GV_NearExp8(work->adjust[2].vx, (ratan2(work->field_B90, diff) & 0xFFF) - 0x400);
    work->adjust[2].vx = v;
    work->adjust[6].vx = v;
    if (v < 0)
    {
        work->adjust[7].vx = v * 3;
    }
    else
    {
        work->adjust[7].vx = v * 3 / 2;
    }
}
int s03d_800CDE1C(Work *work)
{
    TARGET *target;
    SVECTOR svec;
    SVECTOR rp_shift;
    SVECTOR force;
    SVECTOR size;

    rp_shift = s03d_dword_800DB548;
    force    = s03d_dword_800DB550;
    size     = s03d_dword_800DB558;

    target = (TARGET *)((char *)work + 0x948);
    GM_SetTarget(target, 4, ENEMY_SIDE, &size);
    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_RotVector(&force, &svec, 1);
    GM_SetPowerTarget(target, POWER_ONCE, 2, 32, 1, &svec);
    DG_PutVector(&rp_shift, &target->center, 1);
    return GM_PowerTarget(target);
}
void Zako_800CDF2C(Work *work)
{
    TARGET *t = &work->field_900;

    GM_SetPowerTarget(t, 7, 5, 0, 3, (SVECTOR *)&s03d_dword_800C39C8);
    GM_MoveTarget(t, &work->control.mov);
    GM_PowerTarget(t);
}
void s03d_800D05DC(Work *work, int arg);
void s03d_800D0698(Work *work, int arg);
void s03d_800D0754(Work *work, int arg);
void s03d_800D07DC(Work *work, int arg);
void s03d_800D085C(Work *work, int arg);
void s03d_800D08DC(Work *work, int arg);
void s03d_800D0958(Work *work, int arg);
void s03d_800D09D8(Work *work, int arg);
void s03d_800CE5B4(Work *work, int arg);
void s03d_800CE644(Work *work, int arg);
void s03d_800CE8F4(Work *work, int arg);
void s03d_800CE9E8(Work *work, int arg);
void s03d_800CEB38(Work *work, int arg);
void s03d_800CECBC(Work *work, int arg);

int s03d_800CDF94(Work *work)
{
    int flags;

    flags = *(int *)((char *)work + 0xAD8);
    if (flags & 0x1)
    {
        s03d_SetZakoMode2(work, s03d_800D05DC);
        return 0;
    }
    if (flags & 0x2)
    {
        s03d_SetZakoMode2(work, s03d_800D0698);
        return 0;
    }
    if (flags & 0x4)
    {
        s03d_SetZakoMode2(work, s03d_800D0754);
        return 0;
    }
    if (flags & 0x40)
    {
        s03d_SetZakoMode2(work, s03d_800D07DC);
        return 0;
    }
    if (flags & 0x80)
    {
        s03d_SetZakoMode2(work, s03d_800D085C);
        return 0;
    }
    if (flags & 0x400)
    {
        s03d_SetZakoMode2(work, s03d_800D08DC);
        return 0;
    }
    if (flags & 0x800)
    {
        s03d_SetZakoMode2(work, s03d_800D0958);
        return 0;
    }
    if (flags & 0x200)
    {
        s03d_SetZakoMode2(work, s03d_800D09D8);
        return 0;
    }
    if (flags & 0x100)
    {
        s03d_SetZakoMode(work, s03d_800CE5B4);
        return 1;
    }
    if (flags & 0x20)
    {
        s03d_SetZakoMode(work, s03d_800CE644);
        return 1;
    }
    if (flags & 0x30000)
    {
        s03d_SetZakoMode(work, s03d_800CE720);
        work->adjust[2].vx = 0;
        return 1;
    }
    return 0;
}
void s03d_800CE12C(Work *work, int arg)
{
    short angle;
    short action;
    volatile TARGET *target;

    target = work->field_8FC;
    target->class |= 0x9E;
    if (s03d_dword_800DC32C == 0)
    {
        target = work->field_8FC;
        target->class |= 0x40;
    }
    work->field_B24 = 0xFA0;
    if (arg == 0)
    {
        *(volatile short *)&work->field_8E0 = 0;
        action = *(short *)&s03d_dword_800C39E0;
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }
    if (Zako_800CDA04(work) == 0)
    {
        if (s03d_800CDF94(work) == 0)
        {
            goto near_direction;
        }
    }
    GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
    work->field_8EC = 0;
    work->field_8F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    goto done;

near_direction:
    angle = work->field_AE6;
    if (angle < 0)
    {
        goto update_b20;
    }
    if (GV_DiffDirAbs(work->control.rot.vy, angle) < 0x100)
    {
        if (work->field_ADC & 1)
        {
            work->field_8E0 = 2;
            GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C39E0)[2], 0, 4);
        }
        else
        {
            work->field_8E0 = 1;
            GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C39E0)[1], 0, 4);
        }
        s03d_SetZakoMode(work, s03d_800CE318);
        goto update_b20;
    }
    work->control.turn.vy = *(unsigned short *)&work->field_AE6;

update_b20:
    work->field_B20 = GV_NearExp4P((short)work->field_B20, work->control.rot.vy);

done:
    ;
}
void s03d_800CE2C0(Work *work, int arg1)
{
    int dir = GV_DiffDirS(arg1, work->control.rot.vy);

    if (dir > 128)
    {
        dir = 128;
    }
    else if (dir < -128)
    {
        dir = -128;
    }

    work->control.turn.vz = dir;
}
void s03d_800CE318(Work *work, int arg)
{
    volatile TARGET *target;
    CONTROL         *control;
    OBJECT          *body;
    SVECTOR         *svec;
    int              dir;
    int              dir1;
    int              dir2;
    int              touches;
    int              action;
    int              speed;

    target = work->field_8FC;
    target->class |= 0x9E;
    if (s03d_dword_800DC32C == 0)
    {
        target = work->field_8FC;
        target->class |= 0x40;
    }
    work->field_B24 = 0xFA0;
    if (Zako_800CDA04(work) == 0)
    {
        if (s03d_800CDF94(work) == 0)
        {
            goto cont;
        }
    }
    GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
    work->field_8EC = 0;
    work->field_8F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    goto done;

cont:
    dir1 = -1;
    control = &work->control;
    svec = &work->control.vecs[0];
    dir = work->field_AE6;
    action = work->field_8E0;
    if ((work->field_ADC & 1) && (action != 2))
    {
        *(volatile short *)&work->field_8E0 = 2;
        GM_ConfigObjectAction(&work->body, *(short *)&s03d_dword_800C39E4, 0, 4);
    }
    if (dir >= 0)
    {
        touches = control->n_touches;
        if (touches > 0)
        {
            dir1 = GV_VecDir2(svec);
            if (touches >= 2)
            {
                dir2 = GV_VecDir2(&control->vecs[1]);
                if (GV_DiffDirAbs(dir, dir2) < GV_DiffDirAbs(dir, dir1))
                {
                    dir1 = dir2;
                }
            }
        }
    }
    if (dir < 0)
    {
        body = &work->body;
        s03d_SetZakoMode(work, s03d_800CE12C);
        GM_ConfigObjectOverride(body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        goto done;
    }
    switch (Zako_800CDD40(dir, dir1))
    {
    case 1:
        dir = (dir1 - 0x400) & 0xFFF;
        break;
    case 2:
        dir = (dir1 + 0x400) & 0xFFF;
        break;
    }
    if (work->body.objs->bound_mode == 0)
    {
        control->rot.vy = dir;
        control->turn.vy = dir;
    }
    else
    {
        control->turn.vy = dir;
    }
    speed = 0;
    if (action == 1)
    {
        speed = 0x32;
    }
    else if (action == 2)
    {
        speed = 0x64;
    }
    control->step.vx = speed * rsin(dir) / 4096;
    control->step.vz = speed * rcos(dir) / 4096;
    s03d_800CE2C0(work, dir);
    work->field_B20 = GV_NearExp4P((short)work->field_B20, work->control.rot.vy);

done:
    ;
}
void s03d_800CE5B4(Work *work, int arg)
{
    if (arg == 0)
    {
        work->field_8DC = 3;
        work->field_8E0 = 0x1F;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[7], 0, 4);
    }
    if (Zako_800CDA04(work) == 0 && work->body.is_end)
    {
        work->field_AE0 = 0;
        work->field_8E8 = s03d_800CF68C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CE644(Work *work, int arg)
{
    CONTROL *control = &work->control;
    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    if (arg == 0)
    {
        work->field_8E0 = 0x10;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A00[0], 0, 4);
    }
    if (Zako_800CDA04(work))
    {
        return;
    }
    if (work->body.is_end || !(work->field_AD8 & 0x20))
    {
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
    else
    {
        short vy = work->field_B94;
        control->step.vx = 0;
        control->step.vz = 0;
        control->turn.vy = vy;
    }
}
void s03d_800CE720(Work *work, int arg)
{
    int              flags;
    S03D_ZAKO_ACTION action;

    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    flags = work->field_AD8;
    if (arg == 0)
    {
        if (flags & 0x10000)
        {
            work->field_8E0 = 3;
            GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C39E4)[1], 0, 4);
        }
        else
        {
            work->field_8E0 = 5;
            GM_ConfigObjectAction(&work->body, s03d_word_800C39E8[1], 0, 4);
        }
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }
    if (work->param.fAF8 != 1 || !(GV_Time & 0x100))
    {
        Zako_800CDD94(work);
    }
    if (Zako_800CDA04(work))
    {
        return;
    }
    if (!(flags & 0x30000))
    {
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
        return;
    }
    else if (flags & 0x40000)
    {
        action = s03d_800CE8F4;
    }
    else if (flags & 0x80000)
    {
        action = s03d_800CE9E8;
    }
    else if (flags & 0x100000)
    {
        action = s03d_800CEB38;
    }
    else if (flags & 0x200000)
    {
        action = s03d_800CECBC;
    }
    else
    {
        goto special_turn;
    }
    work->field_8E8 = action;
    work->field_8F0 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    goto done;

special_turn:
    if (work->param.fAF8 != 1 || !(GV_Time & 0x100))
    {
        if (work->field_AE6 >= 0)
        {
            work->control.turn.vy = *(unsigned short *)&work->field_AE6;
        }
    }
    else
    {
        work->control.turn.vy = work->field_B98;
    }
    work->field_B20 = work->control.rot.vy;

done:
    ;
}
void s03d_800CE8F4(Work *work, int arg)
{
    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    if (arg == 0)
    {
        if (work->field_AD8 & 0x10000)
        {
            work->field_8E0 = 4;
            GM_ConfigObjectAction(&work->body, s03d_word_800C39E8[0], 0, 0);
        }
        else
        {
            work->field_8E0 = 6;
            GM_ConfigObjectAction(&work->body, s03d_word_800C39EC[0], 0, 0);
        }
        Zako_800D0EF0(work, 3);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }
    if (work->param.fAF8 != 1 || !(GV_Time & 0x100))
    {
        Zako_800CDD94(work);
    }
    if (!Zako_800CDA04(work))
    {
        work->field_8E8 = s03d_800CE720;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800CE9E8(Work *work, int arg)
{
    SVECTOR *rot;
    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    if (arg == 0)
    {
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }
    rot = &work->control.rot;
    if (arg == 1 || arg == 7)
    {
        rot->vy = (*(unsigned short *)&rot->vy - 0x100) & 0xFFF;
    }
    if (arg == 3 || arg == 5)
    {
        rot->vy = (*(unsigned short *)&rot->vy + 0x100) & 0xFFF;
    }
    if (arg == 2 || arg == 4 || arg == 6)
    {
        work->field_8E0 = 6;
        GM_ConfigObjectAction(&work->body, s03d_word_800C39EC[0], 0, 0);
        Zako_800D0EF0(work, 3);
    }
    Zako_800CDD94(work);
    if (!Zako_800CDA04(work))
    {
        if (work->body.is_end)
        {
            work->field_8E8 = s03d_800CE720;
            work->field_8F0 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        work->control.rot.vy = rot->vy;
    }
}
void s03d_800CEB38(Work *work, int arg)
{
    int value;
    int adjusted;
    SVECTOR *force;
    SVECTOR *pos;
    SVECTOR step;
    SVECTOR direction;
    SVECTOR diff;

    if (arg == 0)
    {
        work->field_8E0 = 7;
        GM_ConfigObjectAction(&work->body, s03d_word_800C39EC[1], 0, 4);
    }
    if (arg == 0x11)
    {
        GM_SeSet(&work->control.mov, 0x2C);
    }
    if (arg == 0x2D)
    {
        if (work->param.fAF8 == 2)
        {
            pos = (SVECTOR *)&s03d_dword_800C3A44;
        }
        else
        {
            pos = (SVECTOR *)&s03d_dword_800C3A4C;
        }
        value = GV_DiffVec3(pos, &work->field_B68);
        adjusted = value;
        force = (SVECTOR *)&s03d_dword_800C3A54;
        if (adjusted < 0)
        {
            adjusted += 7;
        }
        force->vz = adjusted >> 3;
        GV_SubVec3(&work->field_B68, pos, &diff);
        direction.vx = 0;
        direction.vy = GV_VecDir2(&diff);
        direction.vz = 0;
        DG_SetPos2(pos, &direction);
        DG_RotVector(force, &step, 1);
        NewTenage3(pos, &step, 0x3C, 0, 0x3B88, 0, 0);
    }
    if (!Zako_800CDA04(work))
    {
        if (work->body.is_end)
        {
            work->field_8E8 = s03d_800CE720;
            work->field_8F0 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        work->control.turn.vy = work->field_AE6;
    }
}
void s03d_800CECBC(Work *work, int arg)
{
    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    if (arg == 0)
    {
        work->field_8E0 = 8;
        GM_ConfigObjectAction(&work->body, s03d_word_800C39F0[0], 0, 0);
    }
    if (arg == 3 && s03d_800CDE1C(work))
    {
        GM_SeSet(&work->control.mov, 0x25);
    }
    work->control.turn.vy = work->field_B94;
    if (Zako_800CDA04(work))
    {
        return;
    }
    if (work->body.is_end)
    {
        work->field_8E8 = s03d_800CE720;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CED94(Work *work, int arg)
{
    work->field_B24 = 0;
    if (arg == 0)
    {
        work->field_8E0 = 0x13;
        GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C3A04)[1], 0, 4);
    }
    if (Zako_800CDA04(work))
    {
        return;
    }
    work->field_8FC->class |= 0x9E;
    if (work->body.is_end)
    {
        work->field_8F8 = 1;
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CEE3C(Work *work, int time)
{
    CONTROL *control;
    TARGET  *target;

    target = work->field_8FC;
    control = &work->control;
    work->field_8E4 = 0;

    if (time == 0)
    {
        work->field_8DC = 6;
        work->field_8E0 = 0x1B;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[3], 0, 4);
    }

    if ((unsigned int)(time - 8) < 10)
    {
        Zako_800CDF2C(work);
    }

    if (work->field_8E0 == 0x1B)
    {
        if (time == 0x16)
        {
            if (control->mov.vy - control->levels[0] < 2000)
            {
                GM_SeSet(&control->mov, 0x8D);
                GM_SeSet(&control->mov, 0x33);
                Zako_800D0B18(work, 6, 0);
                GM_SetNoise(100, 4, &control->mov);
            }
            else if (control->mov.vy - control->levels[0] > 4000)
            {
                work->field_8FC->vital = 0;
                GM_SeSet(&control->mov, 0x8E);
            }
        }

        if (work->body.is_end)
        {
            if (!control->grounded)
            {
                work->field_8E0 = 0x24;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[12], 0, 4);
            }
            else
            {
                s03d_SetZakoMode(work, s03d_800CF68C);
            }
        }
    }
    else if (control->grounded)
    {
        GM_SeSet(&control->mov, 0x8D);
        GM_SeSet(&control->mov, 0x33);
        GM_SetNoise(100, 4, &control->mov);
        Zako_800D0B18(work, 6, 1);

        if (work->field_8FC->vital <= 0)
        {
            s03d_SetZakoMode(work, s03d_800D01C4);
        }
        else
        {
            s03d_SetZakoMode(work, s03d_800CF68C);
        }
    }

    if (time < 24)
    {
        control->turn = *target->field_1C;
    }

    if (time < 22)
    {
        work->control.hzd_height = -32767;
    }
}
void s03d_800CF114(Work *work)
{
    SVECTOR vec;

    work->control.turn = GM_PlayerControl->rot;
    DG_SetPos2(&GM_PlayerPosition, &GM_PlayerControl->rot);
    DG_PutVector((SVECTOR *)&s03d_dword_800C3A5C, &vec, 1);
    GV_SubVec3(&vec, &work->control.mov, &work->control.step);
}
void s03d_800CF194(struct _Work *work, int arg)
{
    TARGET *target;
    int     action;
    int     a_mode;

    target = work->field_8FC;
    action = work->field_8E0;
    work->field_8E4 = 0;

    if (arg == 0)
    {
        work->field_AF6 = target->faint;
        GM_SeSet(&work->control.mov, 0x8F);
    }

    if (work->field_AF6 != target->faint)
    {
        GM_SeSet(&work->control.mov, 0x8F);
        work->field_AF6 = target->faint;
    }

    if (target->damaged & TARGET_POWER)
    {
        Zako_800D0B18(work, 5, 0);
        GM_SeSet(&work->control.mov, 0x8F);
        target->force = DG_ZeroVector;
        target->damage = 0;
        target->damaged = 0;

        if (target->vital <= 0)
        {
            a_mode = target->a_mode;
            if (target->a_mode == 1)
            {
                work->field_BA0 = a_mode;
            }
            work->field_8DC = 5;
            target->side = ENEMY_SIDE;
            s03d_SetZakoMode(work, s03d_800CFB04);
            target->captured = 0;
        }
    }

    switch (GM_PlayerAction)
    {
    case 7:
    case 13:
        if (action != 0x17 && action != 0x2C)
        {
            target->side = NO_SIDE;
            work->field_8E0 = 0x17;
            GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C3A0C)[1], 0, 4);
            work->field_AF8 = 0;
        }

        if (work->field_AF8 == 0x32 && target->faint > 0)
        {
            work->field_8E0 = 0x2C;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A38[0], 0, 4);
        }

        if (action == 0x2C && !(work->field_AF8 & 7))
        {
            s03d_dword_800DC2F4 = 4;
        }

        work->control.turn = GM_PlayerControl->rot;
        s03d_800CF114(work);
        work->field_AF8++;
        break;

    case 0x26:
        if (action != 0x18)
        {
            target->side = NO_SIDE;
            work->field_8E0 = 0x18;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[0], 0, 4);
        }
        work->control.turn = GM_PlayerControl->rot;
        s03d_800CF114(work);
        break;

    case 0x27:
        work->field_8DC = 4;
        target->side = ENEMY_SIDE;
        target->vital = 0;
        s03d_SetZakoMode(work, s03d_800CFB04);
        return;

    default:
        work->field_8DC = 5;
        target->side = ENEMY_SIDE;
        s03d_SetZakoMode(work, s03d_800CFB04);
        return;
    }

    if (work->field_B90 > 800)
    {
        target->captured = 0;
    }
    work->field_8FC->class |= TARGET_POWER | TARGET_SEEK;
}
void s03d_800CF4D4(Work *work, int arg)
{
    if (arg == 0)
    {
        work->field_8E0 = 0x22;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[10], 0, 4);
    }
    if (work->body.is_end)
    {
        work->field_8E8 = s03d_800D01C4;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CF548(Work *work, int arg)
{
    SVECTOR *pos = &work->control.mov;
    int phase;
    work->field_8E4 = 0;
    work->field_B24 = 0;
    if (arg == 0)
    {
        work->field_8E0 = 0x1C;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[4], 0, 4);
        work->field_8FC->faint = 0;
    }
    if (Zako_800CDA04(work))
    {
        return;
    }
    phase = 0xA;
    if (arg == phase)
    {
        work->field_8DC = 1;
        work->field_8E0 = 0x21;
        GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[9], 0, 4);
    }
    else
    {
        work->field_8FC->class |= 0x9E;
    }
    if (arg == phase + 0x18)
    {
        GM_SeSet(pos, 0x51);
    }
    if (arg == phase + 0x2E)
    {
        GM_SeSet(pos, 0x33);
    }
    if (arg >= phase + 0x32 && work->body.is_end)
    {
        work->field_8E8 = s03d_800CF68C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CF68C(Work *work, int arg)
{
    int x;

    if (arg == 0)
    {
        if (work->field_8DC < 3)
        {
            if (work->field_8DC == 1)
            {
                work->field_8E0 = 0x25;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[13], 0, 4);
            }
            else
            {
                work->field_8E0 = 0x23;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[11], 0, 4);
            }
        }
        else
        {
            work->field_8E0 = 0x24;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[12], 0, 4);
        }

        if (work->field_8FC->faint <= 0)
        {
            x = work->control.mov.vx % 90;
        }
        else
        {
            x = work->control.mov.vx % 30;
        }
        if (x < 0)
        {
            x = -x;
        }
        work->field_AF6 = x + 10;
    }

    if (Zako_800CD6A8(work) != 0)
    {
        work->field_8E8 = s03d_800CF844;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
    else if (work->field_AF6 < arg)
    {
        if (work->field_8FC->faint <= 0)
        {
            work->field_8FC->faint = work->param.max_life;
        }
        work->field_8E8 = s03d_800CF90C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CF844(Work *work, int arg)
{
    if (arg == 0)
    {
        if (work->field_8DC < 3)
        {
            work->field_8E0 = 0x2A;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[18], 0, 4);
        }
        else
        {
            work->field_8E0 = 0x2B;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[19], 0, 4);
        }
        GM_SeSet(&work->control.mov, 0x36);
    }
    if (arg == 4)
    {
        Zako_800D0BEC(work, 0);
    }
    if (work->body.is_end)
    {
        work->field_8E8 = s03d_800D01C4;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CF90C(Work *work, int arg)
{
    work->field_8E4 = 0;
    if (arg == 0)
    {
        if (work->field_8DC < 3)
        {
            if (work->field_AF6 >= 0x96)
            {
                work->field_8E0 = 0x28;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[16], 0, 4);
            }
            else
            {
                work->field_8E0 = 0x26;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[14], 0, 4);
            }
        }
        else
        {
            if (work->field_AF6 >= 0x96)
            {
                work->field_8E0 = 0x29;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[17], 0, 4);
            }
            else
            {
                work->field_8E0 = 0x27;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[15], 0, 4);
            }
        }
    }
    if (work->body.is_end)
    {
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CFA04(Work *work, int arg)
{
    TARGET *t;
    work->field_8E4 = 0;
    work->field_8FC->class |= 0x9E;
    work->field_B24 = 0xFA0;
    if (Zako_800CDA04(work))
    {
        return;
    }
    t = work->field_8FC;
    if (arg == 0)
    {
        work->field_8E0 = 0xF;
        GM_ConfigObjectAction(&work->body, ((short *)&s03d_dword_800C39FC)[1], 0, 4);
        GM_SeSet(&work->control.mov, 0x8D);
        if (t->a_mode == 3)
        {
            GM_SeSet(&work->control.mov, 0x34);
            Zako_800D0B88(work);
        }
        else
        {
            Zako_800D0B18(work, 5, 0);
        }
    }
    if (work->body.is_end)
    {
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800CFB04(Work *work, int arg)
{
    CONTROL         *control;
    S03D_ZakoState *unk;

    unk = &work->state;
    control = &work->control;
    control->step = work->field_8FC->force;
    if (unk->field_14 != 1)
    {
        work->field_8E4 = 0;
    }
    if (arg == 0)
    {
        switch (unk->field_14)
        {
        case 0:
            GM_SeSet(&control->mov, 0x34);
            work->field_8E0 = 0x1E;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[6], 0, 4);
            GM_SeSet(&control->mov, 0x8D);
            Zako_800D0B18(work, 5, 0);
            work->field_AF6 = 0x11;
            break;

        case 1:
            work->field_8E0 = 0x21;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[9], 0, 4);
            if (work->field_8FC->vital <= 0)
            {
                if (GM_CurrentWeaponId == WP_Rifle)
                {
                    Zako_800D0B18(work, 6, 2);
                }
                else
                {
                    Zako_800D0B18(work, 6, 1);
                }
            }
            else
            {
                Zako_800D0B18(work, 5, 0);
            }
            GM_SeSet(&control->mov, 0x8D);
            work->field_AF6 = 0x2E;
            break;

        case 3:
            GM_SeSet(&control->mov, 0x26);
            work->field_8E0 = 0x1F;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[7], 0, 4);
            Zako_800D0B18(work, 5, 0);
            work->field_AF6 = 0x11;
            break;

        case 2:
            GM_SeSet(&control->mov, 0x8E);
            work->field_8E0 = 0x20;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[8], 0, 4);
            Zako_800D0B18(work, 5, 0);
            work->field_AF6 = 0x16;
            break;

        case 4:
            GM_SeSet(&control->mov, 0x90);
            work->field_8E0 = 0x19;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[1], 0, 4);
            work->field_AF6 = 0x43;
            break;

        case 5:
            work->field_8E0 = 0x1A;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[2], 0, 4);
            work->field_AF6 = 0xF;
            break;
        }
    }

    switch (unk->field_14)
    {
    case 0:
        if (arg < 12)
        {
            control->turn.vy += 170;
        }
        if ((unsigned int)(arg - 1) < 5)
        {
            Zako_800CDF2C(work);
        }
        if (arg < 20)
        {
            work->control.hzd_height = -32767;
        }
        break;

    case 1:
        if (arg == 24)
        {
            GM_SeSet(&control->mov, 0x51);
        }
        break;

    case 3:
        if ((unsigned int)(arg - 1) < 14)
        {
            Zako_800CDF2C(work);
        }
        if (arg < 15)
        {
            control->hzd_height = -32767;
        }
        break;

    case 2:
        if ((unsigned int)(arg - 1) < 29)
        {
            Zako_800CDF2C(work);
        }
        if (arg < 20)
        {
            control->hzd_height = -32767;
        }
        break;

    case 4:
    case 5:
        goto switch_done;
    }

switch_done:
    if (arg > 16 && control->grounded)
    {
        control->step = DG_ZeroVector;
    }

    if (arg == work->field_AF6)
    {
        int height;

        height = control->mov.vy - control->levels[0];
        if (height < 2000)
        {
            GM_SeSet(&control->mov, 0x33);
            GM_SetNoise(100, 4, &control->mov);
            Zako_800D0B18(work, 6, 0);
        }
        else if (height > 4000)
        {
            work->field_8FC->vital = 0;
            s03d_SetZakoMode(work, s03d_800CFFF0);
            return;
        }
    }

    if (work->body.is_end)
    {
        work->field_8E4 = 1;
        work->field_8FC->force = DG_ZeroVector;
        if (work->field_8FC->vital <= 0)
        {
            s03d_SetZakoMode(work, s03d_800D01C4);
        }
        else
        {
            s03d_SetZakoMode(work, s03d_800CF68C);
        }
    }
}
void s03d_800CFFF0(Work *work, int arg)
{
    CONTROL *ctrl = &work->control;

    work->field_8E4 = 0;
    ctrl->step = work->field_8FC->force;
    if (arg == 0 && work->field_8DC != 2)
    {
        GM_SeSet(&ctrl->mov, 0x8E);
    }
    if (arg > 16 && ctrl->grounded)
    {
        ctrl->step = DG_ZeroVector;
    }
    if (work->field_8E0 < 35)
    {
        if (work->body.is_end)
        {
            if (work->field_8DC < 3)
            {
                if (work->field_8DC == 1)
                {
                    work->field_8E0 = 37;
                    GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[13], 0, 4);
                }
                else
                {
                    work->field_8E0 = 35;
                    GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[11], 0, 4);
                }
            }
            else
            {
                work->field_8E0 = 36;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A10[12], 0, 4);
            }
        }
    }
    else if (ctrl->grounded)
    {
        work->field_8E4 = 1;
        work->field_8FC->force = DG_ZeroVector;
        GM_SeSet(&ctrl->mov, SE_HIT_FLOOR);
        Zako_800D0B18(work, 6, 1);
        work->field_8E8 = s03d_800D01C4;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
void s03d_800D01C4(Work *work, int arg)
{
    if (arg == 0)
    {
        if (work->field_8DC < 3)
        {
            if (work->field_8DC == 1)
            {
                work->field_8E0 = 0x2F;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A3C[1], 0, 4);
            }
            else
            {
                work->field_8E0 = 0x2D;
                GM_ConfigObjectAction(&work->body, s03d_word_800C3A38[1], 0, 4);
            }
        }
        else
        {
            work->field_8E0 = 0x2E;
            GM_ConfigObjectAction(&work->body, s03d_word_800C3A3C[0], 0, 4);
        }
        GM_ConfigControlAttribute(&work->control, 0);
        work->field_B28 = 0;
    }
    if (arg == 4)
    {
        int b04 = work->field_B04;

        printf("n_dead = %d \n", b04);
        if (b04 == 6 || b04 == 0xA || b04 == 0xE)
        {
            Zako_800D0BEC(work, 2);
        }
        if (b04 == 8 || b04 == 0xC)
        {
            Zako_800D0BEC(work, 0);
        }
    }
    if (arg & 2)
    {
        work->field_B00 = 0;
    }
    else
    {
        work->field_B00 = 1;
    }
    if (arg >= 9)
    {
        work->field_8E8 = s03d_800D0324;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}

const char s03d_dword_800DB5A4[] = {'F', 'A', '-', 'M'};
const char s03d_dword_800DB5A8[] = {'A', 'S', '/', 'B'};
const char s03d_dword_800DB5AC[] = {'U', 'L', 'L', 'E'};
const char s03d_dword_800DB5B0[] = {'T', ' ', '*', ' '};
const char s03d_dword_800DB5B4[] = {'2', '5', 0x0, 0x0};

const char s03d_dword_800DB5B8[] = {'S', 'O', 'C', 'O'};
const char s03d_dword_800DB5BC[] = {'M', '/', 'B', 'U'};
const char s03d_dword_800DB5C0[] = {'L', 'L', 'E', 'T'};
const char s03d_dword_800DB5C4[] = {' ', '*', ' ', '1'};
const char s03d_dword_800DB5C8[] = {'2', 0x0, 0x0, 0x0};

const char s03d_dword_800DB5CC[] = {'R', 'A', 'T', 'I'};
const char s03d_dword_800DB5D0[] = {'O', 'N', 0x0, 0x0};

const char s03d_dword_800DB5D4[] = {'n', 'o', 'i', 's'};
const char s03d_dword_800DB5D8[] = {'e', ' ', 'd', 'i'};
const char s03d_dword_800DB5DC[] = {'s', ' ', ' ', '='};
const char s03d_dword_800DB5E0[] = {'%', 'd', ',', '\n'};
const char s03d_dword_800DB5E4[] = {0x0, 0x0, 0x0, 0x0};

const char s03d_dword_800DB5E8[] = {' ', 'A', 's', 'i'};
const char s03d_dword_800DB5EC[] = {'a', 't', 'o', ' '};
const char s03d_dword_800DB5F0[] = {'m', 'i', 'k', 'k'};
const char s03d_dword_800DB5F4[] = {'e', '!', '!', ' '};
const char s03d_dword_800DB5F8[] = {'[', '%', 'd', ']'};
const char s03d_dword_800DB5FC[] = "\n";

void s03d_800D0324(Work *work, int arg)
{
    if (arg == 0)
    {
        int *base = &s03d_dword_800DC310;
        work->field_B00 = 0;
        work->control.mov = s03d_dword_800C3B88;
        base[work->param.fAF8 * 4 + 0x90 / 4] = 1;
        if (work->field_BA0 == 0)
        {
            unsigned short *lv = (unsigned short *)linkvarbuf;
            lv[0x4F]++;
        }
    }
    {
        int *base = &s03d_dword_800DC310;
        if (base[work->param.fAF8 * 4 + 0x90 / 4] != 2)
        {
            return;
        }
        s03d_800CDB5C(work);
        work->field_8E8 = s03d_800CE12C;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(&work->body, NULL);
    }
}
int Zako_800D0408(Work *work)
{
    return work->control.mov.vx >= 0x1195;
}
void s03d_800D041C(Work *work)
{
    CONTROL          *control;
    volatile TARGET  *target;
    S03D_ZAKO_ACTION  action;
    int               time;
    int              *base;
    short            *state;

    target = work->field_8FC;
    work->field_AEC = 0;
    work->field_B24 = 0;
    target->class = 1;
    action = work->field_8E8;
    control = &work->control;
    work->field_8F8 = 0;
    work->field_B9C = 0;
    control->height = work->body.height;
    control->hzd_height = control->levels[0] + 0x2EE;

    time = work->field_8F0;
    state = (short *)&work->field_8C8;
    work->field_8F0 = time + 1;
    if (action == NULL)
    {
        action = s03d_800CE12C;
        work->field_8E8 = action;
    }
    action(work, time);

    action = (S03D_ZAKO_ACTION)work->field_8EC;
    if (action != NULL)
    {
        time = work->field_8F4;
        work->field_8F4 = time + 1;
        action(work, time);
    }

    if (state[0x1C / 2] == 0)
    {
        control->r_sphere = GV_NearExp2(control->r_sphere, state[0x1A / 2]);
    }
    else
    {
        control->r_sphere = -1;
    }

    if (work->field_8FC->class & 4)
    {
        ((int *)work->hom)[2] = 1;
    }
    else
    {
        ((int *)work->hom)[2] = 0;
    }

    base = &s03d_dword_800DC310;
    if (base[work->param.fAF8 * 4 + 0x90 / 4] == 1)
    {
        ((int *)work->hom)[2] = 0;
    }
    if (!Zako_800D0408(work))
    {
        ((int *)work->hom)[2] = 0;
        work->field_8FC->class = 1;
    }

    if (state[2] < 0 && control->grounded != 0)
    {
        state[2] = 0;
    }
    state[2] -= 0x10;
    control->step.vy = state[2];
    work->field_BA2 = ((TARGET *)work->field_8FC)->vital;
}
void s03d_800D05DC(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, s03d_word_800C39F0[1], 0, 4, 0x3FE);
    }
    if (!(work->field_AD8 & 1))
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else if (arg1 < 4)
    {
        work->field_B20 = (*(unsigned short *)&work->control.rot.vy - (arg1 << 8)) & 0xFFF;
    }
    else
    {
        work->field_B20 = (*(unsigned short *)&work->control.rot.vy - 0x400) & 0xFFF;
    }
}
void s03d_800D0698(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39F4, 0, 4, 0x3FE);
    }
    if (!(work->field_AD8 & 2))
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else if (arg1 < 4)
    {
        work->field_B20 = (*(unsigned short *)&work->control.rot.vy + (arg1 << 8)) & 0xFFF;
    }
    else
    {
        work->field_B20 = (*(unsigned short *)&work->control.rot.vy + 0x400) & 0xFFF;
    }
}
void s03d_800D0754(Work *work, int arg1)
{
    work->field_B24 = 0x7D0;
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, ((short *)&s03d_dword_800C39F4)[1], 0, 4, 0x3FE);
    }
    if (!(work->field_AD8 & 4))
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800D07DC(Work *work, int arg1)
{
    work->field_B24 = 0;
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C3A0C, 0, 4, 0x3FE);
    }
    if (work->body.time2)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800D085C(Work *work, int arg1)
{
    work->field_B24 = 0;
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C3A08, 0, 4, 0x3FE);
    }
    if (work->body.time2)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800D08DC(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, ((short *)&s03d_dword_800C3A08)[1], 0, 4, 0x3FE);
    }
    if (work->body.time2)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800D0958(Work *work, int arg1)
{
    work->field_B24 = 0;
    if (arg1 == 0)
    {
        GM_ConfigObjectOverride(&work->body, s03d_word_800C3A00[1], 0, 4, 0x3FE);
    }
    if (work->body.time2)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
        work->field_8EC = 0;
        work->field_8F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s03d_800D09D8(Work *work, int arg)
{
    OBJECT *body;
    SVECTOR mov;

    work->field_B24 = 0;
    if (arg == 0)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C3A04, 0, 4, 0x3FE);
        if (work->control.map->index == GM_PlayerMap && GV_RandU(0xC) >= 5)
        {
            work->field_AE8 = 0xF0;
        }
    }
    if (arg == 0x14)
    {
        mov = work->control.mov;
        mov.vy += 0x1F4;
        AN_Sleep(&mov);
    }
    if (work->field_AD8 & 0x1000)
    {
        body = &work->body;
        work->field_8E8 = s03d_800CED94;
        work->field_8F0 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust(body, NULL);
        GM_ConfigObjectOverride(body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
    }
    else
    {
        if (arg != 0x82)
        {
            return;
        }
        GM_ConfigObjectOverride(&work->body, *(short *)&s03d_dword_800C39E0, 0, 4, 0);
    }
    work->field_8EC = 0;
    work->field_8F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void Zako_800D0B18(Work *work, int index, int count)
{
    MATRIX m;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos((SVECTOR *)&s03d_dword_800C3A64);
    DG_RotatePos((SVECTOR *)&s03d_dword_800C3A6C);
    ReadRotMatrix(&m);
    NewBlood(&m, count);
}
void Zako_800D0B88(Work *work)
{
    MATRIX  m;
    SVECTOR sv;

    DG_SetPos(&work->body.objs->objs[1].world);
    DG_MovePos((SVECTOR *)&s03d_dword_800C3A74);
    DG_RotatePos((SVECTOR *)&s03d_dword_800C3A7C);
    ReadRotMatrix(&m);
    sv.vx = *(short *)&m.t[0];
    sv.vy = *(short *)&m.t[1];
    sv.vz = *(short *)&m.t[2];
    AN_Fog(&sv);
}
void Zako_800D0BEC(Work *work, int type)
{
    SVECTOR   step = work->field_8D4;
    SVECTOR  *pos = &work->control.mov;
    Item_Info info;

    if (type >= 0)
    {
        if (type < 2)
        {
            info.type = 4;
            info.id = IT_Ration;
            info.num = 1;
            info.message = (const char *)s03d_dword_800C3A84;
        }
        else if (type < 4)
        {
            info.type = 2;
            info.id = WP_Socom;
            info.num = 0xC;
            info.message = (const char *)s03d_dword_800C3A88;
        }
    }
    info.time = 0x384;
    NewItemPut(pos, &step, &info);
}
void s03d_800D0C90(Work *work, int arg)
{
    if (work->control.map->index == GM_PlayerMap)
    {
        AN_Unknown_800CA1EC(&work->body.objs->objs[6].world, arg);
    }
}

void s03d_800D0CD4(Work *work)
{
    int a1;
    int a2;
    int a3;
    int v1;

    a3 = work->field_8E0;
    a2 = work->m_ctrl.info1.frame;
    v1 = ((work->param.fAF8 % 4) * 2) + 0xA0;
    a1 = ((work->param.fAF8 % 4) * 2) + 0xA1;

    if (a3 == 1)
    {
        if (a2 == 0x16)
        {
            GM_SeSet(&work->control.mov, a1);
        }
        else if (a2 == 0xB)
        {
            GM_SeSet(&work->control.mov, v1);
        }
    }
    else if (a3 == 2)
    {
        if (a2 == 0x10)
        {
            GM_SeSet(&work->control.mov, a1);
        }
        else if (a2 == 8)
        {
            GM_SeSet(&work->control.mov, v1);
        }
    }
}

void s03d_800D0D6C(Work *work)
{
    if (s03d_dword_800DC32C == 1)
    {
        return;
    }
    if (work->control.map->index != GM_PlayerMap)
    {
        return;
    }
    if ((GV_Time % 64) != (work->param.fAF8 * 16))
    {
        return;
    }
    AN_Breath(&work->body.objs->objs[6].world);
}

void s03d_800D0DF0(Work *work)
{
    if (work->field_B26 == 2)
    {
        NewLSight(&GM_PlayerPosition, &work->control.mov, 0x8F);
    }
}

void s03d_800D0E2C(Work *work)
{
    MATRIX *mat;
    MATRIX local_mat;

    mat = &work->body.objs->objs[4].world;
    DG_SetPos(mat);
    DG_MovePos((SVECTOR *)&s03d_dword_800C3AA0);
    DG_RotatePos((SVECTOR *)&s03d_dword_800C3AA8);
    ReadRotMatrix(&local_mat);
    NewBulletEx(0x100, &local_mat, 2, 1, 0, 0xA, work->param.faint, 10000, 750);
    GM_SeSet(&work->control.mov, 0x2D);
    AN_BulletSmoke(mat, 0);
    AN_FamasFlash(&local_mat);
    Zako_800D0F38(work, (int)s03d_800D0E2C);
}
int Zako_800D0EF0(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_AA8[i] == 0)
        {
            work->field_AA8[i] = s03d_dword_800C3A90[index];
            return 1;
        }
    }
    return 0;
}
int Zako_800D0F38(Work *work, int value)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_AA8[i] == value)
        {
            work->field_AA8[i] = 0;
            return 1;
        }
    }
    return 0;
}
void Zako_800D0F6C(Work *work)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_AA8[i])
        {
            ((void (*)(Work *))work->field_AA8[i])(work);
        }
    }
}
void Zako_800D0FCC(Work *work)
{
    unsigned short    *src = &work->field_B20;
    RADAR_SIGHT_PARAM *rp = &work->control.radar_param;

    rp->dir = src[0];
    rp->dis = src[2];
    rp->range = src[1];
    rp->r = 0;
}

void Zako_800D0FF4(Work *work)
{
    if (work->field_B2C[7] & 4)
    {
        if (work->field_8FC->damaged & 6)
        {
            work->field_B2C[6] |= 4;
        }
        if (work->field_900.damaged & 0x80)
        {
            work->field_B26 = 2;
        }
    }
}
int s03d_800D1054(HZD_HDL *hzd, SVECTOR *pos1, SVECTOR *pos2)
{
    int from;
    int to;

    from = HZD_GetAddress(hzd, pos1, -1);

    //TODO: fix
    do
    {
        to = HZD_GetAddress(hzd, pos2, -1);
        do {
            return HZD_ZoneDistance(hzd, from & 0xFF, to & 0xFF);
        } while (0);
    } while (0);
}

void s03d_800D10B4(Work *work)
{
    int distance;
    CONTROL *control;

    if (!(work->field_B2C[7] & 1))
    {
        return;
    }
    control = &work->control;
    if (control->map->index != GM_PlayerMap)
    {
        return;
    }
    if (GM_NoisePower == 0)
    {
        return;
    }
    switch (GM_NoisePower)
    {
    case 5:
        distance = GV_DiffVec3(&GM_NoisePosition, (SVECTOR *)control);
        if (distance < 0x1F4)
        {
            break;
        }
        return;
    case 200:
        if (GV_DiffVec3(&GM_NoisePosition, (SVECTOR *)control) < 0xFA0)
        {
            break;
        }
        return;
    case 255:
        break;
    case 100:
        distance = GV_DiffVec3(&GM_NoisePosition, (SVECTOR *)control);
        fprintf(1, s03d_dword_800DB5D4, distance);
        if (distance < 0xFA0)
        {
            if (s03d_800D1054(control->map->hzd, (SVECTOR *)control,
                              &GM_NoisePosition) < 0x12C)
            {
                work->field_B2C[6] |= 1;
                GM_NoiseLength = 0;
                GM_NoisePower = 0;
            }
            return;
        }
        return;
    default:
        return;
    }
    work->field_B2C[6] |= 1;
}

void s03d_800D123C(Work *work)
{
    SVECTOR *player_pos;

    if (!(work->field_B2C[7] & 2))
    {
        return;
    }
    if (work->field_B26 != 2)
    {
        return;
    }
    if (!(GM_PlayerStatus & PLAYER_CB_BOX))
    {
        return;
    }
    player_pos = &GM_PlayerPosition;
    if (GV_DiffVec3(&work->field_B34, player_pos) < 0x33)
    {
        if (work->field_B3C == GM_WhereList[0]->rot.vy)
        {
            goto clear;
        }
    }
    if (s03d_dword_800DC32C == 1)
    {
        return;
    }
    work->field_B34 = *player_pos;
    work->field_B3C = GM_WhereList[0]->rot.vy;
    work->field_B2C[6] |= 2;

clear:
    work->field_B26 = 0;
}

void s03d_800D1324(Work *work)
{
    HZD_HDL *hzd;
    CONTROL *control;
    ZakoVision *vision;

    if (!(work->field_B2C[7] & 0x10))
    {
        return;
    }
    if (work->field_ACA == 5)
    {
        return;
    }
    control = &work->control;
    hzd = work->control.map->hzd;
    vision = (ZakoVision *)&work->field_B20;
    if (!AsiatoCheck(hzd, &control->mov))
    {
        return;
    }
    if (SearchNearAsiato(hzd, &control->mov, vision->facedir,
                         vision->angle, vision->length) < 0)
    {
        return;
    }
    work->field_B2C[6] |= 0x10;
    fprintf(1, s03d_dword_800DB5E8, NearAsiato());
}

void Zako_800D13E8(Work *work)
{
    SVECTOR unused[2];

    (void)unused;
    work->field_B2C[6] = 0;
}
void s03d_800D13F8(Work *work)
{
    switch (work->field_B26)
    {
    case 0:
        if (work->field_B28 != 255 || !(GM_PlayerStatus & PLAYER_INTRUDE))
        {
            work->field_B28 -= 4;
        }
        break;
    case 1:
        work->field_B28--;
        break;
    case 2:
        work->field_B28++;
        break;
    }

    if (work->field_B28 < 0)
    {
        work->field_B28 = 0;
    }
    else if (work->field_B28 > 255)
    {
        work->field_B28 = 255;
    }
}

void s03d_800D14AC(Work *zako)
{
    SVECTOR                diff;
    register Work         *work asm("s2");
    register SVECTOR      *mov asm("s1");
    register SVECTOR      *player asm("s0");
    SVECTOR               *player2;

    work = zako;
    mov = &work->control.mov;

    player2 = &GM_PlayerPosition;
    GV_SubVec3((SVECTOR *)&s03d_dword_800C3AB0, mov, &diff);
    player = &GM_PlayerPosition;
    *(int *)&work->field_B98 = GV_VecDir2(&diff);

    GV_SubVec3(player, mov, &diff);
    diff.vy = 0;
    *(int *)&work->field_B94 = GV_VecDir2(&diff);
    work->field_B90 = GV_VecLen3(&diff);
    work->field_B26 = 2;
}

void s03d_800D153C(Work *work)
{
    if (work->field_8E0 < 0x2D)
    {
        Zako_800D0FCC(work);
        s03d_800D14AC(work);
        Zako_800D13E8(work);
        s03d_800D13F8(work);
        s03d_800D3B5C(work);
        Zako_800D0F6C(work);
    }
    s03d_800D041C(work);
}

void s03d_800D15A8(Work *work)
{
    TARGET  *trg;
    CONTROL *ctrl;
    int      turn;
    int      last_set;

    trg = work->field_8FC;
    turn = 0;
    if (!(trg->damaged & TARGET_PUSH))
    {
        return;
    }

    GV_AddVec3(&trg->offset, &work->control.step, &work->control.step);
    trg->damaged &= ~TARGET_PUSH;

    last_set = work->field_8E0;
    if (last_set == 1 || last_set == 2)
    {
        if (trg->offset.pad != 0)
        {
            if (GV_Time & 0x100)
            {
                if (work->param.fAF8 & 1)
                {
                    turn = trg->offset.pad << 10;
                }
                else
                {
                    turn = (trg->offset.pad + 2) << 10;
                }
            }
            else
            {
                if (work->param.fAF8 & 1)
                {
                    turn = (trg->offset.pad + 2) << 10;
                }
                else
                {
                    turn = trg->offset.pad << 10;
                }
            }
            turn &= 0xFFF;
        }

        ctrl = &work->control;
        ctrl->turn.vy = turn;
        ctrl->r_sphere = GV_NearExp2(ctrl->r_sphere, work->field_8E2);
    }
}
