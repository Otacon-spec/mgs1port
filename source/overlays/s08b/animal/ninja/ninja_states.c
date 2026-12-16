#include "overlays/s08b/animal/ninja/ninja.h"

/* This unit preserves the original rdata boundary after the punch-damage
 * message. The linker leaves regional alignment bytes to um/s08b*.bin. */

int s08b_bunsin2_800CF354(Work *work)
{
    int state;

    state = work->field_1A34;
    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_bunsin2_800CDE74(work);
            work->field_19C8 = 7;
            work->field_19CC = 5;
            work->field_1A38 = 2;
            break;
        case 1:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = 1;
            break;
        case 3:
        case 4:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = 3;
            break;
        case 6:
            work->field_19C8 = 7;
            work->field_19CC = 0x22;
            work->field_1A38 = 6;
            break;
        }
        return 1;
    }

    if (work->field_19CC != 3 && work->field_19CC != 4 && (GM_GameStatus & 1))
    {
        work->field_19C8 = 9;
        work->field_19CC = 0x1D;
        return 1;
    }

    return 0;
}

int s08b_bunsin2_800CF464(Work *work)
{
    int state;

    state = work->field_1A34;
    if (state != 0)
    {
        switch (state)
        {
        case 2:
            work->field_19C8 = 4;
            work->field_19CC = 0xA;
            work->field_1A38 = 2;
            break;
        case 1:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = 1;
            break;
        case 3:
        case 4:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = 3;
            break;
        case 6:
            work->field_19C8 = 7;
            work->field_19CC = 0x22;
            work->field_1A38 = 6;
            break;
        }
        return 1;
    }

    if (work->field_19CC != 3 && work->field_19CC != 4 && (GM_GameStatus & 1))
    {
        work->field_19C8 = 9;
        work->field_19CC = 0x1D;
        return 1;
    }

    return 0;
}

int s08b_bunsin2_800CF54C(Work *work)
{
    int state;

    state = work->field_1A34;
    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_dword_800C3448 = 0;
            s08b_bunsin2_800CE2E8(work);
            work->field_19C8 = 7;
            work->field_19CC = 5;
            break;
        case 1:
            s08b_dword_800C3448 = 0;
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            break;
        case 3:
        case 4:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            s08b_dword_800C3448++;
            break;
        case 6:
            work->field_19C8 = 7;
            work->field_19CC = 0x22;
            break;
        }
        return 1;
    }

    if (work->field_19CC != 3 && work->field_19CC != 4 && (GM_GameStatus & 1))
    {
        work->field_19C8 = 9;
        work->field_19CC = 0x1D;
        return 1;
    }

    return 0;
}

const char s08b_aKorekorekor_800E39A8[] = " korekorekor\n";
const char s08b_aDcountd_800E39B8[] = " d_count = %d \n";

void s08b_bunsin2_800CF660(Work *work)
{
    switch (work->field_1A34)
    {
    case 2:
        s08b_dword_800C3448 = 0;
        s08b_bunsin2_800CE2E8(work);
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        break;

    case 1:
        s08b_dword_800C3448 = 0;
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        break;

    case 3:
    case 4:
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        s08b_dword_800C3448++;
        break;
    }
}

void s08b_bunsin2_800CF704(Work *work)
{
    int s = work->field_19D0;
    int r;

    if (s == 0)
    {
        s08b_dword_800C3440 = 0;
        s08b_dword_800C3444 = 0;
        s08b_dword_800C3448 = 0;
        s08b_dword_800C344C = 0;
        s08b_dword_800C3450 = 0;
        GM_AlertModeSet(4);
        s08b_bunsin2_800D53E8(1, 0xEA60);
        GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40;
        GM_VoxStream(work->field_1A98[0], 0);
        s08b_ninja_800C79D4(0);
        work->field_19B4 = work->field_1A28;
    }
    if (s >= 0xB)
    {
        r = GM_StreamStatus();
        if (r == -1)
        {
            s08b_ninja_800C79D4(2);
            s08b_bunsin2_800D5434();
            work->field_1964 = 0;
            work->field_1966 = r;
            work->field_19D4 = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40);
            s08b_bunsin2_800CEB40(work);
            work->field_19C4 = 3;
            work->field_19C8 = 0;
            work->field_19CC = 0x18;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
            return;
        }
    }
    if (s < 0x50)
    {
        work->field_19B0 = 9;
        work->field_19B4 = work->field_1A28;
    }
    else if (s == 0x50)
    {
        work->field_19B0 = 0x15;
    }
    else if (s >= 0xCF)
    {
        work->field_19B0 = 9;
    }
    work->field_19D0 = work->field_19D0 + 1;
}
void s08b_bunsin2_800CF704(Work *work);

void s08b_bunsin2_800CF880(Work *work)
{
    int s;

    if (work->field_19D0 == 0)
    {
        GM_VoxStream(work->field_1A98[1], 0);
        work->field_19B4 = work->field_1A28;
    }
    if (work->field_19D0 >= 0xB)
    {
        s = GM_StreamStatus();
        if (s == -1)
        {
            work->field_1964 = 0;
            work->field_1966 = s;
            work->field_19D4 = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40);
            s08b_bunsin2_800CEB40(work);
            work->field_19C4 = 1;
            work->field_19C8 = 0;
            work->field_19CC = 0x17;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
            return;
        }
    }
    work->field_19B0 = 7;
    work->field_19D0 = work->field_19D0 + 1;
}
void s08b_bunsin2_800CF880(Work *work);

int s08b_bunsin2_800CF950(void)
{
    return 1;
}

int s08b_bunsin2_800CF958(Work *work)
{
    return 1;
}

int s08b_bunsin2_800CF960(Work *work)
{
    CONTROL *control;

    control = &work->control;

    if (work->field_19D0 == 5)
    {
        work->field_1A1C = Bunsin2_800C8F04(control->name, GM_CurrentMap, &control->mov, 2);
    }
    else if (work->field_19D0 == 4)
    {
        work->field_1A18 = Bunsin2_800C8F04(control->name, GM_CurrentMap, &control->mov, 1);
    }

    switch (work->field_19D0 < 6)
    {
    case 0:
        work->field_19C0 |= 4;
        break;
    default:
        work->field_19B4 = work->field_1A28;
        break;
    }

    if (work->field_19D0 >= 21)
    {
        return 1;
    }

    work->field_19B0 = 7;
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800CFA30(Work *work)
{
    int v = ++work->field_19D0;
    if (v == 1)
    {
        work->field_19B0 = 25;
        return 0;
    }
    if (v >= 71)
    {
        work->field_19B0 = 28;
    }
    return work->field_19D0 >= 161;
}

int s08b_bunsin2_800CFA80(Work *work)
{
    int n = work->field_19D0 + 1;
    work->field_19D0 = n;

    if (n == 1)
    {
        work->field_1A14 = 1;
        work->field_19B0 = 0x19;
        if (work->field_1A94 >= 0)
        {
            GCL_ExecProc(work->field_1A94, 0);
        }
        return 0;
    }
    if (n == 0x3C)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[18], 0);
        }
    }
    if (work->field_19D0 == 0x46)
    {
        work->field_1A04 = 1;
        s08b_p_sphere_800D9834(&work->body.objs, &work->field_1A04);
    }
    if (work->field_19D0 >= 0x47)
    {
        work->field_19B0 = 0x1C;
    }
    if (work->field_19D0 >= 0xA1 && GM_StreamStatus() == -1)
    {
        work->field_1A04 = 3;
        return 1;
    }
    return 0;
}
int s08b_bunsin2_800CFA80(Work *work);

int s08b_bunsin2_800CFB98(Work *work)
{
    CONTROL *control;
    SVECTOR  step;
    int      angle;

    control = &work->control;

    if (work->field_19D0 < 10)
    {
        if (work->field_7D8 == 1)
        {
            angle = control->rot.vy + 0x400;
        }
        else
        {
            angle = control->rot.vy - 0x400;
        }

        GV_DirVec2(angle & 0xFFF, 100, &step);
        control->mov.vx += step.vx;
        control->mov.vz += step.vz;
    }

    if (s08b_dword_800E4340 == 1)
    {
        return 1;
    }

    work->field_19B0 = 7;
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800CFC64(Work *work)
{
    work->field_19D0++;
    return s08b_bunsin2_800CEEB8(work, 500);
}

int s08b_bunsin2_800CFC90(Work *work)
{
    s08b_bunsin2_800CEEB8(work, 0x64);
    if (work->field_19D0 == 0)
    {
        work->field_19B0 = 1;
        work->field_19D0++;
        return 0;
    }
    if (++work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800CFCF8(Work *work)
{
    if (work->field_19D0 == 0)
    {
        work->field_1B28 = -1;
        s08b_bunsin2_800CE800(work, s08b_bunsin2_800CE584(work));
        work->field_19D0 = work->field_19D0 + 1;
        return 0;
    }
    if (work->field_19D0 == 1)
    {
        work->field_19B4 = work->field_1B28;
    }
    work->field_19D0 = work->field_19D0 + 1;
    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}
int s08b_bunsin2_800CFD88(Work *work)
{
    if (work->field_19D0 == 0)
    {
        work->field_19B0 = 5;
    }
    if (work->field_19D0 >= 0x3D && work->body.is_end != 0)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}
int s08b_bunsin2_800CFDE0(Work *work)
{
    if (work->field_19D0 == 0)
    {
        work->field_19B0 = 6;
    }
    if (work->field_19D0 >= 0x3D)
    {
        printf(s08b_aKorekorekor_800E39A8);
        return 1;
    }
    if (work->body.is_end != 0)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

void s08b_bunsin2_800CFE54(Work *work)
{
    CONTROL *control;
    int difficulty;
    int limit;

    if (work->field_19D0 < 12)
    {
        work->field_19B0 = 7;
    }

    if ((unsigned int)(work->field_19D0 - 7) < 9)
    {
        work->field_19C0 |= 2;
    }

    if (work->field_19D0 == 10)
    {
        s08b_bunsin2_800CE398(work);
        work->control.mov = work->field_1968;
    }
    else if (work->field_19D0 == 11)
    {
        control = &work->control;
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
    }

    difficulty = GM_DifficultyFlag;
    if (difficulty == 1)
    {
        limit = 15;
    }
    else if (difficulty <= 0)
    {
        limit = 20;
    }
    else if (difficulty < 4)
    {
        limit = 15;
    }
    else
    {
        limit = 20;
    }

    if (limit < work->field_19D0)
    {
        if (work->field_19DC != 0)
        {
            work->field_19CC = 0x20;
            work->field_19DC = 0;
            work->field_19D0 = 0;
            return;
        }

        if (GM_PlayerStatus & 0x1060)
        {
            work->field_19CC = 0x13;
        }
        else
        {
            work->field_19CC = 0x14;
        }

        if (GM_DifficultyFlag > 0)
        {
            if (work->field_19E4 < 41)
            {
                work->field_19DC = GV_Time % 2;
                printf(s08b_aDcountd_800E39B8, work->field_19DC);
                work->field_19D0 = 0;
                goto increment;
            }
        }
        else
        {
            work->field_19DC = 0;
        }
        work->field_19D0 = 0;
    }

increment:
    work->field_19D0++;
}

int s08b_bunsin2_800D0004(Work *work)
{
    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800CE398(work);
        work->field_19B0 = 6;
    }
    if (work->field_19D0 >= 0x1F && work->body.is_end != 0)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D0078(Work *work)
{
    if (work->field_19D0 == 0)
    {
        work->field_19B0 = 5;
    }

    if (work->field_19D0 == 30)
    {
        if (GM_ItemTypes[GM_CurrentItemId + 1] & 2)
        {
            GM_CurrentItemId = -1;
        }
        if (GM_WeaponTypes[GM_CurrentWeaponId + 1] & 0x200)
        {
            GM_CurrentWeaponId = -1;
        }
        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_GameStatus |= 0x100A2040;
            s08b_ninja_800C79D4(5);
        }
        s08b_bunsin2_800D53E8(0, 0xEA60);
    }

    if (work->body.is_end != 0)
    {
        return 1;
    }

    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D018C(Work *work)
{
    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800CE21C(work);
        work->field_19B0 = 5;
    }
    if (work->field_19D0 >= 0x3D && work->body.is_end != 0)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D0200(Work *work)
{
    int v;

    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800CDE74(work);
    }
    s08b_bunsin2_800CEEB8(work, 0x64);

    v = work->field_19D0;
    if (v == 0)
    {
        work->field_19B0 = 1;
        work->field_19D0 = work->field_19D0 + 1;
        return 0;
    }
    {
        int ret = work->body.is_end;
        work->field_19D0 = v + 1;
        return ret;
    }
}
int s08b_bunsin2_800D0278(Work *work)
{
    if (work->field_19D0 >= 0x79)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D02A0(Work *work)
{
    int v = ++work->field_19D0;
    if (v == 1)
    {
        work->field_19B0 = 25;
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D02E8(Work *work)
{
    int v = ++work->field_19D0;
    if (v == 1)
    {
        work->field_19B0 = 25;
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D0330(Work *work)
{
    if (work->field_1A34 != 0)
    {
        GM_StreamPlayStop();
        work->field_19CC = 0x17;
        return 1;
    }
    if (okajima_CHAF_LIFE < 0x5A)
    {
        GM_StreamPlayStop();
        work->field_19CC = 0x1C;
        return 1;
    }
    if (work->field_19D0 == 0 &&
        GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_SnakeCurrentHealth > 0)
    {
        GM_VoxStream(work->field_1A98[17], 0);
    }
    work->field_19B0 = 0x1A;
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D0410(Work *work)
{
    if (!(GM_GameStatus & STATE_CHAFF))
    {
        return 1;
    }
    work->field_19B0 = 27;
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D044C(Work *work)
{
    extern BLAST_DATA blast_data_8009F4B8[8];
    int               timer;

    timer = ++work->field_19D0;

    if (timer == 1)
    {
        work->field_19B0 = 0x19;
        return 0;
    }

    if (timer == 0x32)
    {
        NewBlast(&work->body.objs->objs[4].world, &blast_data_8009F4B8[0]);
    }

    if (timer == 0x3C)
    {
        NewBlast(&work->body.objs->objs[7].world, &blast_data_8009F4B8[0]);
    }

    if (timer == 0x41)
    {
        NewBlast(&work->body.objs->objs[12].world, &blast_data_8009F4B8[0]);
    }

    if (timer == 0x45)
    {
        NewBlast(&work->body.objs->objs[1].world, &blast_data_8009F4B8[0]);
    }

    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }

    return work->field_19A8;
}

int s08b_bunsin2_800D0530(Work *work)
{
    int v;

    v = work->field_19D0;
    work->field_19B0 = 22;
    v++;
    work->field_19D0 = v;
    return v >= 0x1F;
}

int s08b_bunsin2_800D0550(Work *work)
{
    int stream;

    stream = 7;
    if (work->field_19D0 == 0 && GM_StreamStatus() == -1)
    {
        switch (s08b_dword_800C344C)
        {
        case 2:
            stream = 9;
            break;
        case 3:
            stream = 4;
            break;
        case 4:
            stream = 12;
            break;
        case 0:
        case 5:
            stream = 7;
            break;
        case 1:
        case 6:
            stream = 8;
            break;
        }

        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[stream], 0);
        }

        if (++s08b_dword_800C344C >= 6)
        {
            s08b_dword_800C344C = 4;
        }
    }
    else if (work->field_19D0 > 60 && GM_StreamStatus() == -1)
    {
        return 1;
    }

    work->field_19D0++;
    return 0;
}

const char s08b_dword_800E39E4[] = {0x0, 0x0, 0x0, 0x0};

int s08b_bunsin2_800D0688(Work *work)
{
    return work->field_19D0++;
}

int s08b_bunsin2_800D06A0(Work *work)
{
    int count = work->field_19D0;
    int n;

    if (count == 0)
    {
        GM_StreamPlayStop();
        work->field_19D0++;
        return 0;
    }
    n = count + 1;
    work->field_19D0 = n;
    if (n >= 0x12D)
    {
        return 1;
    }
    if (n >= 0x79 && work->field_19A4 == 0)
    {
        return 1;
    }
    return work->field_19A8;
}
int s08b_bunsin2_800D0720(Work *work)
{
    int val;

    val = work->field_1968.pad;
    return val & 0x1F;
}

int s08b_bunsin2_800D072C(Work *work)
{
    int r1;
    int a0, a1;

    s08b_bunsin2_800CDF68(work);
    r1 = s08b_bunsin2_800CEE18(work);
    a0 = *(unsigned char *)&work->field_1978;
    a1 = *(unsigned char *)&work->field_197C;
    work->field_19D0++;
    if (s08b_bunsin2_800CEF34(a0, a1))
    {
        return 2;
    }
    return r1;
}

int s08b_bunsin2_800D0784(char *work)
{
    int addr;
    int reach;

    s08b_bunsin2_800CDF68((Work *)work);
    if ((*(int *)(work + 0x19D0) & 0x10) != 0)
    {
        addr = HZD_GetAddress(*(HZD_HDL **)(*(int *)(work + 0x4C) + 8), (SVECTOR *)(work + 0x20), -1);
        *(int *)(work + 0x1978) = addr;
        reach = HZD_ReachTo(*(HZD_HDL **)(*(int *)(work + 0x4C) + 8), addr, *(int *)(work + 0x1970));
        if (reach >= 2)
        {
            return 1;
        }
    }

    *(int *)(work + 0x19B4) = *(int *)(work + 0x1A28);
    *(int *)(work + 0x19D0) = *(int *)(work + 0x19D0) + 1;
    return 0;
}

int s08b_bunsin2_800D0814(Work *work)
{
    int r1 = s08b_bunsin2_800CEE68(work);
    int a0 = *(unsigned char *)&work->field_1978;
    int a1 = *(unsigned char *)&work->field_197C;
    int r2;

    work->field_19D0++;
    r2 = s08b_bunsin2_800CEF34(a0, a1);
    if (r2 != 0)
    {
        return 2;
    }
    return r1;
}

int s08b_bunsin2_800D0864(Work *work)
{
    SVECTOR vec;

    GV_SubVec3(&work->field_1968, &work->control.mov, &vec);
    vec.vy = 0;
    work->field_19B4 = GV_VecDir2(&vec);
    if (GV_VecLen3(&vec) < 0x12C)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D08C8(Work *work)
{
    int result;
    int a0;
    int a1;

    result = s08b_bunsin2_800CEE68(work);
    a0 = *(unsigned char *)&work->field_1978;
    a1 = *(unsigned char *)&work->field_197C;
    work->field_19D0++;

    if (s08b_bunsin2_800CEF34(a0, a1))
    {
        return 2;
    }

    if (result != 0)
    {
        if ((unsigned int)s08b_bunsin2_800CEA34(work, GM_PlayerAddress) >= 3)
        {
            return 1;
        }
    }

    return 0;
}
int s08b_bunsin2_800D093C(Work *work)
{
    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800CE0A4();
        work->field_19B0 = 5;
    }
    if (work->field_19D0 >= 0xB)
    {
        work->field_19C0 |= 2;
    }
    if (work->field_19D0 >= 0x3D)
    {
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D09C4(Work *work)
{
    int g;
    int threshold;

    if (work->field_19D0 == 0)
    {
        work->field_19B4 = work->field_1A28;
        s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
    }
    work->field_19C0 |= 2;

    g = GM_DifficultyFlag;
    if (g == 1)
    {
        threshold = 0x96;
    }
    else if (g <= 0)
    {
        threshold = 0x1C2;
    }
    else if (g < 4)
    {
        threshold = 0x5A;
    }
    else
    {
        threshold = 0x1C2;
    }

    if (threshold < work->field_19D0)
    {
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D0A54(Work *work)
{
    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;
    if (work->field_1A2C < 2000)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

void s08b_bunsin2_800D0A90(Work *work)
{
    int g;
    int threshold;

    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;
    if (work->field_19D0 == 0)
    {
        work->field_19DC = work->field_19DC + 1;
    }

    g = GM_DifficultyFlag;
    if (g == 1)
    {
        threshold = 0xF;
    }
    else if (g <= 0)
    {
        threshold = 0x3C;
    }
    else if (g < 4)
    {
        threshold = 1;
    }
    else
    {
        threshold = 0x3C;
    }

    if (threshold < work->field_19D0)
    {
        work->field_19C8 = 3;
        work->field_19CC = 8;
        work->field_19D0 = 0;
    }
    else
    {
        work->field_19D0 = work->field_19D0 + 1;
    }
}
void s08b_bunsin2_800D0B1C(Work *work)
{
    work->field_19B0 = 7;
    if (work->field_19D0 >= 11)
    {
        work->field_19CC = 5;
        work->field_19D0 = 0;
    }
    else
    {
        work->field_19D0++;
    }
}

void s08b_bunsin2_800D0B4C(Work *work)
{
    int distance;
    int difficulty;
    int threshold;

    work->field_19B4 = work->field_1A28;
    distance = work->field_1A2C;

    if (work->field_19D0 == 0)
    {
        work->field_19E0 = 0;
        work->field_1A0C = 0;
    }

    if (GM_CurrentWeaponId != WP_None)
    {
        work->field_19CC = 0x20;
        work->field_19D0 = 0;
        work->field_1A0C = 1;
        return;
    }

    if (s08b_bunsin2_800CF354(work) != 0)
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }

    if (distance >= 0xFA1)
    {
        work->field_19C8 = 2;
        work->field_19CC = 8;
        work->field_19D0 = 0;
        return;
    }

    if (distance < 0x3E8 && (!(GM_PlayerStatus & 0x1060) || !(GV_Time & 3)))
    {
        work->field_19E0++;
    }

    if (distance < 0x1F4 || work->field_19E0 >= 0x10)
    {
        work->field_19C8 = 6;
        work->field_19CC = 0xF;
        work->field_19D0 = 0;
        return;
    }

    threshold = 0xF;
    difficulty = GM_DifficultyFlag;
    if (difficulty != 1)
    {
        threshold = 0x1E;
        if (difficulty > 0)
        {
            if (difficulty < 4)
            {
                threshold = 2;
            }
        }
    }

    if (threshold < work->field_19D0)
    {
        work->field_19C8 = 6;
        work->field_19CC = distance < 0x3E8 ? 0xF : 0x10;
        work->field_19D0 = 0;
        return;
    }

    work->field_19B0 = 9;
    work->field_19D0++;
}
void s08b_bunsin2_800D0CD8(Work *work)
{
    work->field_19B4 = work->field_1A28;
    if (s08b_bunsin2_800CF354(work))
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }
    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800D4FBC(&work->body.objs->objs[6], 0);
    }
    if (work->field_19D0 >= 0x1F)
    {
        s08b_bunsin2_800CDE74(work);
        work->field_19C8 = 1;
        work->field_19CC = 0x1A;
        work->field_19D0 = 0;
    }
    else
    {
        work->field_19B0 = 9;
        work->field_19D0 = work->field_19D0 + 1;
    }
}
void s08b_bunsin2_800D0D80(Work *work)
{
    int distance;

    work->field_19B4 = work->field_1A28;
    distance = work->field_1A2C;

    if (work->field_19D0 == 0)
    {
        work->field_19E0 = 0;
    }

    if (s08b_bunsin2_800CF54C(work) != 0)
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }

    if (distance >= 0xBB9)
    {
        work->field_19C8 = 3;
        work->field_19CC = 8;
        work->field_19D0 = 0;
        return;
    }

    if (distance < 0x3E8 && (!(GM_PlayerStatus & 0x1060) || !(GV_Time & 3)))
    {
        work->field_19E0++;
    }

    if (distance < 0x1F4 || work->field_19E0 >= 0x10)
    {
        work->field_19C8 = 6;
        work->field_19CC = 0xF;
        work->field_19D0 = 0;
        return;
    }

    if (work->field_19D0 >= 0x1F)
    {
        work->field_19C8 = 6;
        if (distance < 0x3E8)
        {
            work->field_19CC = 0xF;
        }
        else
        {
            work->field_19CC = 0x10;
        }
        work->field_19D0 = 0;
        return;
    }

    work->field_19B0 = 9;
    work->field_19D0++;
}
void s08b_bunsin2_800D0EB8(Work *work)
{
    int g;
    int threshold;

    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;

    g = GM_DifficultyFlag;
    if (g == 1)
    {
        threshold = 15;
    }
    else if (g <= 0)
    {
        threshold = 30;
    }
    else if (g < 4)
    {
        threshold = 5;
    }
    else
    {
        threshold = 30;
    }

    if (threshold < work->field_19D0 && !(GM_PlayerStatus & PLAYER_DOWNED))
    {
        work->field_19C8 = 5;
        work->field_19CC = 24;
        work->field_19D0 = 0;
        return;
    }

    if (work->field_19D0 >= 61)
    {
        work->field_19CC = 19;
        work->field_19D0 = 0;
    }
    else
    {
        work->field_19D0++;
    }
}

int s08b_bunsin2_800D0F54(Work *work)
{
    work->field_19B0 = 7;
    work->field_19B4 = work->field_1A28;
    if (work->field_19D0 >= 11)
    {
        return 1;
    }
    work->field_19D0++;
    return 0;
}

int s08b_bunsin2_800D0F88(Work *work)
{
    int difficulty;
    int threshold;

    if (work->field_19D0 == 0)
    {
        work->field_19B4 = work->field_1A28;
    }

    difficulty = GM_DifficultyFlag;
    threshold = 5;

    if (difficulty == 1)
    {
        work->field_19C0 |= 2;
    }
    else if (difficulty > 0)
    {
        if (difficulty < 4)
        {
            threshold = 1;
            work->field_19C0 |= 2;
        }
        else
        {
            threshold = 10;
        }
    }
    else
    {
        threshold = 10;
    }

    if (threshold < work->field_19D0)
    {
        return 1;
    }

    work->field_19D0++;
    return 0;
}
int s08b_bunsin2_800D1014(Work *work)
{
    int g;
    int threshold;
    int n;

    g = GM_DifficultyFlag;
    if (g == 1)
    {
        threshold = 4;
    }
    else if (g <= 0)
    {
        threshold = 0xA;
    }
    else if (g < 4)
    {
        threshold = 1;
    }
    else
    {
        threshold = 0xA;
    }

    if (threshold < work->field_19D0)
    {
        if (GM_PlayerStatus & 0x1060)
        {
            work->field_19B0 = 0x12;
        }
        else if (GM_CurrentWeaponId == -1)
        {
            work->field_19B0 = 0x11;
        }
        else
        {
            work->field_19B0 = 0xC;
        }
    }
    else
    {
        work->field_19B0 = 7;
    }

    n = work->field_19D0 + 1;
    work->field_19D0 = n;
    if (n >= 0x12D)
    {
        return 1;
    }
    if (n >= 9)
    {
        return work->field_19A8;
    }
    return 0;
}
int s08b_bunsin2_800D10C4(Work *work)
{
    if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
    {
        work->field_19B0 = 0x12;
    }
    else if (GM_CurrentWeaponId == WP_None)
    {
        work->field_19B0 = 0x10;
    }
    else
    {
        work->field_19B0 = 0xD;
    }
    if (++work->field_19D0 == 1)
    {
        return 0;
    }
    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D1138(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
        {
            work->field_19B0 = 0x12;
        }
        else
        {
            work->field_19B0 = 0xE;
        }
    }
    if (++work->field_19D0 == 1)
    {
        return 0;
    }
    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D11A8(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
        {
            work->field_19B0 = 0x12;
        }
        else
        {
            work->field_19B0 = 0xF;
        }
    }
    if (++work->field_19D0 == 1)
    {
        return 0;
    }
    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D1218(Work *work)
{
    int v;
    work->field_19B0 = 16;
    v = ++work->field_19D0;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D125C(Work *work)
{
    int v;
    work->field_19B0 = 17;
    v = ++work->field_19D0;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D12A0(Work *work)
{
    work->field_19B0 = 0x12;
    if (work->field_19D0 == 0)
    {
        work->field_19B0 = 0x12;
        work->field_19D0++;
        return 0;
    }
    work->field_19D0++;
    if (work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D12EC(Work *work)
{
    work->field_19B0 = 0x13;
    if (work->field_19D0 == 0)
    {
        work->field_19B4 = work->field_1A28;
        work->field_19D0 = 1;
        s08b_bunsin2_800CDF68(work);
        return 0;
    }
    if (++work->field_19D0 >= 0x12D)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D1348(Work *work)
{
    int v;
    work->field_19B0 = 20;
    v = ++work->field_19D0;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->field_19A8;
}

int s08b_bunsin2_800D138C(Work *work)
{
    if (work->field_19D0 == 0)
    {
        work->field_1A04 = 1;
        s08b_p_sphere_800D9834(&work->body.objs, &work->field_1A04);
    }
    if (work->field_19D0 >= 0x1F)
    {
        return 1;
    }
    work->field_19B0 = 0x1C;
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1400(Work *work)
{
    int cond;

    switch (work->field_19E0)
    {
    case 1:
        cond = work->field_19D0 < 0x1F;
        break;
    case 2:
        cond = work->field_19D0 < 0x10;
        break;
    default:
        cond = work->field_19D0 < 0xB;
        break;
    }

    if (!cond)
    {
        return 1;
    }

    if (work->field_19D0 == 4 &&
        work->field_19DC % 3 == 0 &&
        GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_SnakeCurrentHealth > 0)
    {
        GM_VoxStream(work->field_1A98[7], 0);
    }
    work->field_19B0 = 0x1D;
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1514(Work *work)
{
    int below;

    switch (work->field_19E0)
    {
    case 1:
        below = work->field_19D0 < 0x3D;
        break;
    case 2:
        below = work->field_19D0 < 0x2E;
        break;
    default:
        below = work->field_19D0 < 0x1F;
        break;
    }
    if (below)
    {
        work->field_19B0 = 0x1E;
        work->field_19D0++;
        return 0;
    }
    return 1;
}

int s08b_bunsin2_800D1588(Work *work)
{
    int s = work->field_19D0;

    if (s == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[6], 0);
        }
    }
    if (s == 1)
    {
        return 1;
    }
    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1638(Work *work)
{
    int s = work->field_19D0;

    if (s == 0xA)
    {
        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[3], 0);
        }
    }
    if (s >= 0x83 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(2);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->field_19B4 = work->field_1A28;
    if (s < 0x64)
    {
        work->field_19B0 = 8;
    }
    else if (s == 0x64)
    {
        work->field_19B0 = 0xA;
    }
    else if (s >= 0xCD)
    {
        work->field_19B0 = 8;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1738(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[1], 0);
        }
        if (work->field_1A90 >= 0)
        {
            GCL_ExecProc(work->field_1A90, 0);
        }
    }
    if (work->field_19D0 >= 2)
    {
        return 1;
    }
    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D17F8(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_ItemTypes[GM_CurrentItemId + 1] & 2)
        {
            GM_CurrentItemId = -1;
        }
        if (GM_WeaponTypes[GM_CurrentWeaponId + 1] & 0x200)
        {
            GM_CurrentWeaponId = -1;
        }
        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40;
            s08b_ninja_800C79D4(7);
        }
    }
    if (work->field_19D0 == 0x1E)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[12], 0);
        }
    }
    work->field_19B0 = 8;
    work->field_19B4 = work->field_1A28;
    if (work->field_19D0 >= 0x1F && GM_StreamStatus() == -1)
    {
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D195C(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[14], 0);
        }
    }
    work->field_19B0 = 9;
    work->field_19B4 = work->field_1A28;
    work->field_19C0 |= 2;
    if (work->field_19D0 >= 0x1F && GM_StreamStatus() == -1)
    {
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1A18(Work *work)
{
    work->field_19C0 |= 2;
    if (work->field_19D0 == 0)
    {
        s08b_bunsin2_800CE0A4();
        work->field_19B0 = 5;
    }
    if (work->field_19D0 == 0x1E)
    {
        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            s08b_ninja_800C79D4(6);
        }
    }
    if (work->field_19D0 >= 0x83 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
int s08b_bunsin2_800D1AF8(Work *work)
{
    if (work->field_19D0 == 0)
    {
        if (GM_ItemTypes[GM_CurrentItemId + 1] & 2)
        {
            GM_CurrentItemId = -1;
        }
        if (GM_WeaponTypes[GM_CurrentWeaponId + 1] & 0x200)
        {
            GM_CurrentWeaponId = -1;
        }
        if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40;
            s08b_ninja_800C79D4(8);
        }
    }
    if (work->field_19D0 == 0x1E)
    {
        if (GM_StreamStatus() == -1 && GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[5], 0);
        }
    }
    if (work->field_19D0 == 0x82)
    {
        if (GM_StreamStatus() == -1 && GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
        {
            GM_VoxStream(work->field_1A98[10], 0);
        }
    }
    work->field_19B4 = work->field_1A28;
    if (work->field_19D0 >= 0x83)
    {
        work->field_19B0 = 0x17;
    }
    else
    {
        work->field_19B0 = 0x18;
    }
    if (work->field_19D0 >= 0xE7 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFEBAR_OFF | STATE_MENU_OFF | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->field_19D0 = work->field_19D0 + 1;
    return 0;
}
void s08b_bunsin2_800D1CF4(Work *work)
{
    switch (work->field_19CC)
    {
    case 0:
        s08b_bunsin2_800CF704(work);
        break;
    case 1:
        s08b_bunsin2_800CF880(work);
        break;
    }
}

void s08b_bunsin2_800D1D44(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x18:
        s08b_bunsin2_800D0B4C(work);
        break;
    case 7:
        if (s08b_bunsin2_800CFCF8(work) != 0)
        {
            work->field_19CC = 0x18;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 0x20:
        s08b_bunsin2_800D0CD8(work);
        break;
    }
}
void s08b_bunsin2_800D1DE0(Work *work)
{
    switch (work->field_19CC)
    {
    case 0:
        if (s08b_bunsin2_800CF958(work))
        {
            work->field_19C8 = 7;
            work->field_19CC = 24;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 24:
        s08b_bunsin2_800D0D80(work);
        break;
    case 36:
        if (s08b_bunsin2_800D1588(work))
        {
            work->field_19CC = 24;
            work->field_19D0 = 0;
        }
        if (s08b_bunsin2_800CF54C(work))
        {
            work->field_19D0 = 0;
            work->field_19D4 = 0;
            work->field_19B8 = 1;
        }
        break;
    case 5:
        if (s08b_bunsin2_800D0004(work))
        {
            work->field_19CC = 24;
            work->field_19D0 = 0;
        }
        break;
    case 7:
        if (s08b_bunsin2_800CFCF8(work))
        {
            work->field_19CC = 24;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}


void s08b_bunsin2_800D1EC8(Work *work)
{
    extern int s08b_bunsin2_800CF950();
    switch (work->field_19CC)
    {
    case 0:
#ifdef MGS_PC_PORT
        if (s08b_bunsin2_800CF950() != 0)
#else
        if (s08b_bunsin2_800CF950(work) != 0)
#endif
        {
            s08b_bunsin2_800CE024(work);
            work->field_19CC = 5;
            work->field_19D0 = 0;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work) != 0)
        {
            work->field_19CC = 0x17;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 0x17:
        if (s08b_bunsin2_800D0688(work) >= 0x97)
        {
            work->field_19C8 = 4;
            work->field_19CC = 0xA;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        else
        {
            work->field_19B0 = 0x16;
        }
        break;
    }
}
void s08b_bunsin2_800D1F9C(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800D018C(work))
        {
            work->field_19CC = 23;
            work->field_19D0 = 0;
        }
        break;
    case 23:
        if (s08b_bunsin2_800D0688(work) >= 151 || work->field_1A2C < 3000)
        {
            work->field_19CC = 0;
            work->field_19D0 = 0;
            return;
        }
        work->field_19B0 = 22;
        break;
    case 0:
        if (s08b_bunsin2_800CF960(work))
        {
            s08b_dword_800E4340 = 1;
            s08b_bunsin2_800CE180(work);
            work->field_19CC = 3;
            work->field_19D0 = 0;
            return;
        }
        break;
    case 3:
        work->field_19C0 |= 4;
        if (s08b_bunsin2_800CFD88(work))
        {
            work->field_19C8 = 2;
            work->field_19CC = 8;
            work->field_19D0 = 0;
        }
        break;
    }

    if (work->field_1A34 != 0)
    {
        work->field_19C8 = 7;
        work->field_19CC = 31;
        if (work->field_1A18 != 0)
        {
            GV_DestroyActor(work->field_1A18);
            work->field_1A18 = 0;
        }
        if (work->field_1A1C != 0)
        {
            GV_DestroyActor(work->field_1A1C);
            work->field_1A1C = 0;
        }
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}

void s08b_bunsin2_800D2104(Work *work)
{
    if (work->field_19CC == 0 && s08b_bunsin2_800CFA30(work))
    {
        work->field_19C8 = 1;
        work->field_19CC = 6;
        work->field_19D0 = 0;
        work->field_19E0 = 0;
    }
}

void s08b_bunsin2_800D2158(Work *work)
{
    if (work->field_19CC == 0 && s08b_bunsin2_800CFA80(work))
    {
        work->field_19E0 = 0;
        work->field_19DC = 0;
        s08b_bunsin2_800CE9BC(work);
        work->field_19C8 = 1;
        work->field_19CC = 5;
        work->field_19D0 = 0;
    }
}

void s08b_bunsin2_800D21B8(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_1A38 == 1)
            {
                if (work->field_1A2C < 0x4B0)
                {
                    work->field_19C8 = 5;
                    work->field_19CC = 5;
                }
                else
                {
                    work->field_19C8 = 3;
                    work->field_19CC = 8;
                }
            }
            else
            {
                if (work->field_19E4 < 6)
                {
                    work->field_19C4 = 7;
                    work->field_19C8 = 0;
                    work->field_19CC = 0;
                }
                else
                {
                    work->field_19CC = 0x23;
                }
            }
            work->field_19D0 = 0;
        }
        break;
    case 0x1C:
        if (s08b_bunsin2_800D02E8(work))
        {
            work->field_19CC = 0x23;
            work->field_19D0 = 0;
        }
        break;
    case 0x23:
        if (s08b_bunsin2_800D0550(work))
        {
            if (work->field_1A2C < 0x4B0)
            {
                work->field_19C8 = 5;
                work->field_19CC = 5;
            }
            else
            {
                work->field_19C8 = 3;
                work->field_19CC = 8;
            }
            work->field_19D0 = 0;
        }
        else
        {
            work->field_19B0 = 0x16;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work))
        {
            work->field_19C8 = 3;
            work->field_19CC = 8;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D231C(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_19E4 < 6)
            {
                work->field_19C4 = 7;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else
            {
                work->field_19CC = 0x1C;
            }
            work->field_19D0 = 0;
        }
        break;
    case 0x1D:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work))
        {
            work->field_19D0 = 0;
        }
        break;
    case 0x1C:
        if (s08b_bunsin2_800D0410(work))
        {
            if (work->field_1A2C < 0x4B0)
            {
                work->field_19C8 = 5;
                work->field_19CC = 5;
            }
            else
            {
                work->field_19C8 = 3;
                work->field_19CC = 8;
            }
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2420(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_19E4 < 6)
            {
                work->field_19C4 = 7;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else
            {
                work->field_19CC = 0x1C;
            }
            work->field_19D0 = 0;
        }
        break;

    case 0x1D:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work))
        {
            work->field_19D0 = 0;
        }
        break;

    case 0x1C:
        if (s08b_bunsin2_800D0410(work))
        {
            s08b_bunsin2_800CDE74(work);
            work->field_19C8 = 1;
            work->field_19CC = 0x1A;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2510(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_19E4 < 6)
            {
                work->field_19C4 = 7;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else
            {
                work->field_19CC = 0x1C;
            }
            work->field_19D0 = 0;
        }
        break;

    case 0x1D:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work))
        {
            work->field_19D0 = 0;
        }
        else
        {
            work->field_19C0 |= 2;
        }
        break;

    case 0x1C:
        if (s08b_bunsin2_800D0410(work))
        {
            work->field_19C8 = 4;
            work->field_19CC = 0xA;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2600(Work *work)
{
    int difficulty;
    int period;

    switch (work->field_19CC)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_19E4 < 6)
            {
                work->field_19C4 = 7;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else if (GM_GameStatus & 1)
            {
                work->field_19C8 = 9;
                work->field_19CC = 28;
            }
            else if (work->field_1A38 == 3)
            {
                if (s08b_dword_800C3448 == 0)
                {
                    s08b_dword_800C3448 = 2;
                    s08b_bunsin2_800CE2E8(work);
                    work->field_19C8 = 8;
                    work->field_19CC = 5;
                }
                else if (work->field_19E4 < 121)
                {
                    s08b_bunsin2_800CE2E8(work);
                    work->field_19C4 = 2;
                    work->field_19C8 = 8;
                    work->field_19CC = 5;
                }
                else
                {
                    work->field_19DC++;
                    difficulty = GM_DifficultyFlag;
                    period = 3;
                    if (difficulty != 1)
                    {
                        period = 4;
                        if (difficulty > 0)
                        {
                            if (difficulty < 4)
                            {
                                period = 2;
                            }
                        }
                    }
                    if (work->field_19DC % period == 0)
                    {
                        work->field_19C8 = 6;
                        work->field_19CC = 19;
                    }
                    else
                    {
                        work->field_19CC = 7;
                    }
                }
            }
            else
            {
                goto reposition;
            }
            goto reset;
        }
        break;
    case 34:
        if (s08b_bunsin2_800D06A0(work))
        {
            work->field_19CC = 7;
            goto reset;
        }
        break;
    case 7:
        if (s08b_bunsin2_800CFCF8(work))
        {
            if (work->field_1A2C < 1000)
            {
                work->field_19C8 = 6;
                work->field_19CC = 15;
            }
            else if (work->field_1A2C < 5000)
            {
                work->field_19C8 = 6;
                work->field_19CC = 16;
            }
            else if (work->field_1A0C == 0)
            {
                work->field_19C8 = 0;
                work->field_19CC = 24;
            }
            else
            {
                goto reposition;
            }
            goto reset;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work))
        {
reposition:
            s08b_bunsin2_800CDE74(work);
            work->field_19C8 = 1;
            work->field_19CC = 26;
reset:
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2860(Work *work)
{
    switch (work->field_19CC)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->field_1A38 == 3)
            {
                work->field_19DC++;
            }
            if (work->field_19E4 < 6)
            {
                work->field_19C4 = 7;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else if (work->field_19DC >= 3)
            {
                s08b_bunsin2_800CE2E8(work);
                work->field_19C8 = 8;
                work->field_19C4 = 0;
                work->field_19CC = 5;
            }
            else
            {
                work->field_19C8 = 4;
                work->field_19CC = 10;
            }
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 34:
        if (s08b_bunsin2_800D06A0(work))
        {
            work->field_19C8 = 4;
            work->field_19CC = 10;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 28:
        if (s08b_bunsin2_800D02A0(work))
        {
            work->field_19C8 = 3;
            work->field_19C4 = 0;
            work->field_19CC = 8;
            work->field_19D0 = 0;
        }
        break;
    case 25:
        if (s08b_bunsin2_800D0200(work))
        {
            if (work->field_19E4 < 91)
            {
                work->field_19C4 = 4;
                work->field_19C8 = 0;
                work->field_19CC = 0;
            }
            else
            {
                work->field_19C8 = 1;
                work->field_19CC = 6;
            }
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D29DC(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work))
        {
            work->field_19CC = 0x1C;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        else
        {
            work->field_1A08 = 1;
        }
        break;

    case 0x1D:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work))
        {
            s08b_dword_800C3448 = 0;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;

    case 0x1C:
        if (s08b_bunsin2_800D0410(work))
        {
            work->field_19C8 = 8;
            work->field_19CC = 0x26;
            s08b_dword_800C3448 = 0;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2AB4(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        if (s08b_bunsin2_800D06A0(work))
        {
            if (GM_GameStatus & 1)
            {
                work->field_19C8 = 9;
                work->field_19CC = 0x1C;
            }
            else if (s08b_dword_800C3448 < 2)
            {
                work->field_19CC = 7;
            }
            else
            {
                s08b_bunsin2_800CE2E8(work);
                work->field_19C8 = 8;
                work->field_19CC = 5;
            }
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;

    case 0x22:
        if (s08b_bunsin2_800D06A0(work))
        {
            work->field_19C8 = 0;
            work->field_19CC = 0x18;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;

    case 5:
        if (s08b_bunsin2_800CFDE0(work))
        {
            work->field_19C8 = 8;
            work->field_19CC = 0x26;
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;

    case 7:
        if (s08b_bunsin2_800CFCF8(work))
        {
            if (s08b_dword_800C3448 == 0)
            {
                work->field_19C8 = 8;
                work->field_19CC = 0x26;
            }
            else
            {
                work->field_19C8 = 0;
                work->field_19CC = 0x24;
            }
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2BFC(Work *work)
{
    int state;

    state = work->field_19CC;
    switch (state)
    {
    case 23:
        if (s08b_bunsin2_800D0688(work) >= 31)
        {
            work->field_19C8 = 0;
            work->field_19CC = 5;
            work->field_19D0 = 0;
        }
        else
        {
            work->field_19B0 = state;
            if (work->field_1A34 != 0)
            {
                work->field_19C8 = 7;
                work->field_19CC = 25;
                work->field_19D0 = 0;
                work->field_19D4 = 0;
            }
        }
        break;
    case 25:
        if (s08b_bunsin2_800D0200(work))
        {
            if (work->field_19E4 < 61)
            {
                work->field_19C8 = 3;
                work->field_19C4 = 0;
                work->field_19CC = 8;
            }
            else
            {
                work->field_19C8 = 0;
                work->field_19CC = 5;
            }
            work->field_19D4 = 0;
            work->field_19D0 = 0;
        }
        break;
    case 29:
        if (s08b_bunsin2_800D044C(work))
        {
            GV_DestroyActor(work);
        }
        break;
    case 31:
        if (s08b_bunsin2_800D0F54(work))
        {
            work->field_19C8 = 6;
            work->field_19CC = 14;
            work->field_19D0 = 0;
        }
        break;
    }
}

void s08b_bunsin2_800D2D3C(Work *work)
{
    switch (work->field_19CC)
    {
    case 0x17:
        if (s08b_bunsin2_800D0278(work))
        {
            work->field_19CC = 0x1D;
            work->field_19D0 = 0;
        }
        break;
    case 0x1D:
        if (s08b_bunsin2_800D044C(work))
        {
            GV_DestroyActor(&work->actor);
        }
        break;
    }
}

void s08b_bunsin2_800D2DB0(Work *work)
{
    int x;

    switch (work->field_19CC)
    {
    case 0x17:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work) == 0)
        {
            return;
        }
        if (work->field_19E0 >= 3)
        {
            s08b_bunsin2_800CE064(work);
            x = work->field_1A8C;
            work->field_19CC = 0x1B;
            work->field_19C8 = 1;
            work->field_19B8 = 3;
            if (x >= 0 && GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GCL_ExecProc(x, 0);
            }
        }
        else
        {
            s08b_bunsin2_800CE9BC(work);
            work->field_19C8 = 1;
            work->field_19CC = 5;
        }
        work->field_19D0 = 0;
        break;
    case 0x1D:
        s08b_bunsin2_800D0530(work);
        break;
    }
}
void s08b_bunsin2_800D2EA0(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x24;
        work->field_19D4 = 0;
        work->field_19D0 = 0;
        return;

    case 0x24:
        if (s08b_bunsin2_800D1638(work) == 0)
        {
            return;
        }
        work->field_19C4 = 1;
        work->field_19C8 = 2;
        work->field_19CC = 8;
        break;

    case 0x26:
        if (s08b_bunsin2_800D1738(work) == 0)
        {
            return;
        }
        s08b_bunsin2_800CDE74(work);
        work->field_19C4 = 1;
        work->field_19C8 = 1;
        work->field_19CC = 0x1A;
        work->field_1A0C = 1;
        break;

    default:
        return;
    }

    work->field_19DC = 0;
    work->field_19D4 = 0;
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D2F80(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x24;
        work->field_19D4 = 0;
        work->field_19D0 = 0;
        work->field_19DC = 0;
        return;

    case 0x24:
        if (s08b_bunsin2_800D17F8(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x25;
        break;

    case 0x25:
        if (s08b_bunsin2_800D195C(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x26;
        break;

    case 0x26:
        if (s08b_bunsin2_800D1A18(work) == 0)
        {
            return;
        }
        work->field_19C8 = 4;
        work->field_19CC = 0xB;
        break;

    default:
        return;
    }

    work->field_19D4 = 0;
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D3064(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x24;
        break;
    case 0x24:
        if (s08b_bunsin2_800D1638(work) == 0)
        {
            return;
        }
        work->field_19C8 = 2;
        work->field_19CC = 8;
        break;
    default:
        return;
    }
    work->field_19D4 = 0;
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D30E0(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x24;
        break;
    case 0x24:
        if (s08b_bunsin2_800D1AF8(work) == 0)
        {
            return;
        }
        work->field_19C8 = 3;
        work->field_19CC = 8;
        work->field_19DC = 0;
        break;
    default:
        return;
    }
    work->field_19D4 = 0;
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D3160(Work *work)
{
    switch (work->field_19CC)
    {
    case 0:
        if (s08b_bunsin2_800CFB98(work) == 0)
        {
            return;
        }
        s08b_bunsin2_800CE180(work);
        work->field_19CC = 5;
        break;
    case 5:
        work->field_19C0 |= 4;
        if (s08b_bunsin2_800CFD88(work) == 0)
        {
            return;
        }
        work->field_19C8 = 2;
        work->field_19CC = 8;
        break;
    default:
        return;
    }
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D31EC(Work *work)
{
    extern int s08b_bunsin2_800D0A54();
    extern int s08b_bunsin2_800D08C8();
    int        ret;

    switch (work->field_19CC)
    {
    case 26:
        ret = s08b_bunsin2_800D0814(work);
        switch (ret)
        {
        case 1:
            work->field_19CC = 0x1B;
            work->field_19D0 = 0;
            break;
        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->field_19CC = 3;
            work->field_19D0 = 0;
            break;
        }
        break;
    case 27:
        if (s08b_bunsin2_800D0864(work))
        {
            work->field_19CC = 0x18;
            work->field_19D0 = 0;
        }
        break;
    case 24:
#ifdef MGS_PC_PORT
        if (s08b_bunsin2_800D0A54(work))
#else
        if (s08b_bunsin2_800D0A54())
#endif
        {
            if (s08b_bunsin2_800CEA34(work, GM_PlayerAddress) < 0)
            {
                s08b_bunsin2_800CE21C(work);
                work->field_19CC = 5;
            }
            else
            {
                work->field_19CC = 0x19;
            }
            work->field_19B0 = -1;
            work->field_19D0 = 0;
        }
        break;
    case 25:
        #ifdef MGS_PC_PORT
                ret = s08b_bunsin2_800D08C8(work);
        #else
        ret = s08b_bunsin2_800D08C8();
        #endif
        if (ret == 1)
        {
            work->field_19CC = 0x18;
            work->field_19D0 = 0;
        }
        else if (ret == 2)
        {
            s08b_bunsin2_800CDFA0(work);
            work->field_19CC = 4;
            work->field_19D0 = 0;
        }
        break;
    case 3:
        if (s08b_bunsin2_800CFC90(work))
        {
            s08b_bunsin2_800CDFF8(work);
            work->field_19CC = 0x1A;
            work->field_19D0 = 0;
        }
        break;
    case 4:
        if (s08b_bunsin2_800CFC90(work))
        {
            work->field_19CC = 0x18;
            work->field_19D0 = 0;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFD88(work))
        {
            work->field_19CC = 0x18;
            work->field_19D0 = 0;
        }
        break;
    }

    if (work->field_1A34 == 2)
    {
        s08b_bunsin2_800CE21C(work);
        work->field_19CC = 5;
        work->field_19B0 = -1;
        work->field_19D0 = 0;
    }
    else if ((unsigned int)(work->field_1A34 - 3) < 2)
    {
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        work->field_19D0 = 0;
    }
}
const char s08b_dword_800E3AE4[] = {0x0, 0x0, 0x0, 0x0};

void s08b_bunsin2_800D3394(Work *work)
{
    int state;

    if (work->field_19D4 >= 0x97 && GM_CurrentWeaponId == -1)
    {
        work->field_19C8 = 2;
        work->field_19CC = 8;
        work->field_19B0 = -1;
        work->field_19D4 = 0;
        work->field_19D0 = 0;
        return;
    }

    s08b_bunsin2_800CEFF4(work);
    state = s08b_bunsin2_800D0720(work);
    switch (state)
    {
    case 0:
        work->field_19CC = 2;
        break;
    case 1:
        work->field_19CC = 3;
        break;
    case 5:
        work->field_19CC = 5;
        break;
    }

    s08b_bunsin2_800CDDD8(work);
    s08b_bunsin2_800CEEB8(work, 0x1F4);
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D3468(Work *work)
{
    int state;

    switch (work->field_19CC)
    {
    case 26:
        switch (s08b_bunsin2_800D0814(work))
        {
        case 1:
            work->field_19CC = 2;
            work->field_19D0 = 0;
            break;
        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->field_19CC = 4;
            work->field_19D0 = 0;
            break;
        }
        break;
    case 4:
        if (s08b_bunsin2_800CFC90(work))
        {
            s08b_bunsin2_800CDFF8(work);
            work->field_19CC = 26;
            work->field_19D0 = 0;
        }
        break;
    case 2:
        if (s08b_bunsin2_800CFC64(work))
        {
            s08b_bunsin2_800D3394(work);
            s08b_dword_800C3444++;
            if (s08b_dword_800C3444 == 20)
            {
                s08b_bunsin2_800CDB54(work->field_1A98[2]);
            }
            else if (s08b_dword_800C3444 == 40)
            {
                s08b_bunsin2_800CDB54(work->field_1A98[1]);
                s08b_dword_800C3444 = 0;
            }
        }
        if (work->field_19D4 >= 451)
        {
            work->field_19C8 = 5;
            work->field_19CC = 8;
            work->field_19D0 = 0;
        }
        else if (work->field_19D4 >= 151 && work->field_1A2C < 3000 && work->field_19AC == 1 &&
                 GM_CurrentWeaponId != -1)
        {
            work->field_19C8 = 6;
            if (work->field_1A2C < 1500)
            {
                work->field_19CC = 14;
            }
            else
            {
                work->field_19CC = 13;
            }
            work->field_19D0 = 0;
        }
        break;
    case 3:
        if (s08b_bunsin2_800CFC90(work))
        {
            s08b_bunsin2_800D3394(work);
        }
        break;
    }
    if (s08b_bunsin2_800CF354(work))
    {
        state = work->field_1A38;
        if (state == 3)
        {
            work->field_1A0C = 0;
            work->field_19D0 = 0;
        }
        else if (state == 1)
        {
            work->field_19D0 = 1;
        }
        else
        {
            work->field_19D0 = 0;
        }
        work->field_19B0 = -1;
    }
}

void s08b_bunsin2_800D367C(Work *work)
{
    int state;

    switch (work->field_19CC)
    {
    case 2:
        if (s08b_bunsin2_800CFC64(work))
        {
            work->field_19CC = 6;
            work->field_19D0 = 0;
        }
        break;
    case 3:
        if (s08b_bunsin2_800CFC90(work))
        {
            work->field_19CC = 6;
            work->field_19D0 = 0;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work))
        {
            work->field_19CC = 6;
            work->field_19D0 = 0;
        }
        break;
    case 6:
        if (work->field_19D4 >= 301)
        {
            work->field_19C8 = 4;
            work->field_19CC = 10;
            work->field_19D4 = 0;
            return;
        }
        state = s08b_bunsin2_800D0720(work);
        switch (state)
        {
        case 0:
            work->field_19CC = 2;
            break;
        case 1:
            work->field_19CC = 3;
            break;
        case 5:
            work->field_19CC = state;
            break;
        }
        s08b_bunsin2_800CEFF4(work);
        s08b_bunsin2_800CDDD8(work);
        work->field_19D0 = 0;
        break;
    }

    if (work->field_1A34 == 3 || work->field_1A34 == 4)
    {
        work->field_19C8 = 7;
        work->field_19CC = 25;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}
void s08b_bunsin2_800D37F0(Work *work)
{
    if (GM_PlayerPosition.vx >= -1999)
    {
        if (GM_PlayerPosition.vz >= 2501)
        {
            work->field_1968 = s08b_dword_800C3568[0];
            work->field_1970 = 0x2828;
            return;
        }

        work->field_1968 = s08b_dword_800C3568[1];
        work->field_1970 = 0x1F1F;
        return;
    }

    if (GM_PlayerPosition.vz >= 2501)
    {
        work->field_1968 = s08b_dword_800C3568[2];
        work->field_1970 = 0x0202;
        return;
    }

    work->field_1968 = s08b_dword_800C3568[3];
    work->field_1970 = 0x4040;
}
void s08b_bunsin2_800D38F0(Work *work)
{
    int state;

    s08b_bunsin2_800D37F0(work);
    switch (work->field_19CC)
    {
    case 0x1A:
        state = s08b_bunsin2_800D0814(work);
        switch (state)
        {
        case 1:
            work->field_19CC = 0x1B;
            break;
        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->field_19CC = 3;
            break;
        default:
            return;
        }
        break;
    case 0x1B:
        if (s08b_bunsin2_800D0864(work) == 0)
        {
            return;
        }
        work->field_19CC = 0x18;
        break;
    case 0x18:
        if (work->field_1A2C >= 3000)
        {
            return;
        }
        work->field_19CC = 0x1A;
        break;
    case 3:
        if (s08b_bunsin2_800CFC90(work) == 0)
        {
            return;
        }
        s08b_bunsin2_800CDFF8(work);
        work->field_19CC = 0x1A;
        break;
    default:
        return;
    }
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D39F8(Work *work)
{
    int state = work->field_19CC;
    switch (state)
    {
    case 5:
        if (s08b_bunsin2_800CFDE0(work) == 0)
        {
            return;
        }
        work->field_19CC = 6;
        break;
    case 6:
        if (s08b_bunsin2_800CE8A0(work) != 0)
        {
            work->field_19C8 = state;
            work->field_19CC = 0x15;
        }
        else
        {
            work->field_19CC = 5;
        }
        break;
    default:
        return;
    }
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D3A84(Work *work)
{
    switch (work->field_19CC)
    {
    case 5:
        if (s08b_bunsin2_800CFDE0(work) == 0)
        {
            return;
        }
        work->field_19C8 = 6;
        work->field_19CC = 0;
        break;
    case 0x1B:
        if (s08b_bunsin2_800D0864(work) == 0)
        {
            return;
        }
        work->field_19C8 = 7;
        work->field_19CC = 0x1D;
        break;
    default:
        return;
    }
    work->field_19D0 = 0;
}
void s08b_bunsin2_800D3B00(Work *work)
{
    int state;

    switch (work->field_19CC)
    {
    case 8:
        state = s08b_bunsin2_800D072C(work);
        switch (state)
        {
        case 1:
            work->field_19CC = 9;
            break;
        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->field_19CC = 3;
            break;
        default:
            return;
        }
        break;

    case 9:
        if (s08b_bunsin2_800D0784(work) == 0)
        {
            return;
        }
        work->field_19CC = 8;
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) == 0)
        {
            return;
        }
        work->field_19CC = 8;
        break;

    default:
        return;
    }

    work->field_19D0 = 0;
}

void s08b_bunsin2_800D3BD4(Work *work)
{
    if (s08b_bunsin2_800CF254(work))
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
    }
    else
    {
        s08b_bunsin2_800D3B00(work);
        work->field_19B8 = 0;

        if (work->field_1A2C < 0x4B0)
        {
            work->field_19C8 = 5;
            work->field_19CC = 5;
            work->field_19B8 = 1;
            work->field_19D0 = 0;
        }
    }
}

void s08b_bunsin2_800D3C44(Work *work)
{
    if (s08b_bunsin2_800CF354(work))
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }
    s08b_bunsin2_800D3B00(work);
    if (work->field_1A2C < 0xBB8 && work->field_19CC != 3 && work->field_19AC == 1)
    {
        work->field_19C8 = 0;
        work->field_19CC = 0x18;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}
void s08b_bunsin2_800D3CCC(Work *work)
{
    int mode;

    if (s08b_bunsin2_800CF354(work) != 0)
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }

    s08b_bunsin2_800D3B00(work);
    if (work->field_1A2C >= 0xBB8 || work->field_19CC == 3 || work->field_19AC != 1)
    {
        return;
    }

    if (GM_CurrentWeaponId != -1)
    {
        mode = s08b_dword_800C3444;
        if ((unsigned int)(mode - 6) < 9 || (unsigned int)(mode - 0x1A) < 9)
        {
            s08b_bunsin2_800CDB54(work->field_1A98[11]);
        }

        work->field_19C8 = 6;
        if (work->field_1A2C < 0x5DC)
        {
            work->field_19CC = 0xE;
        }
        else
        {
            work->field_19CC = 0xD;
        }
    }
    else
    {
        work->field_19C8 = 0;
        work->field_19CC = 0x18;
    }

    work->field_19D0 = 0;
    work->field_19D4 = 0;
}
void s08b_bunsin2_800D3DBC(Work *work)
{
    int threshold;

    if (s08b_bunsin2_800CF464(work) != 0)
    {
        work->field_19B8 = 1;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19C0 &= ~2;
        return;
    }

    s08b_bunsin2_800D3B00(work);
    work->field_19C0 |= 2;

    threshold = 3000;
    if (GM_DifficultyFlag < 4)
    {
        if (GM_DifficultyFlag > 0)
        {
            threshold = 2000;
        }
    }

    if (work->field_1A2C < threshold && work->field_19CC != 3 && work->field_19AC == 1)
    {
        work->field_19C8 = 6;
        if (work->field_1A2C < 1500)
        {
            work->field_19CC = 14;
        }
        else
        {
            work->field_19CC = 13;
        }
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}
void s08b_bunsin2_800D3EA4(Work *work)
{
    s08b_bunsin2_800D3B00(work);

    if (work->field_1A2C < 2000 && work->field_19CC != 3)
    {
        work->field_19C8 = 4;
        work->field_19CC = 10;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
    }
    else if (work->field_1A34 == 2)
    {
        work->field_19C8 = 4;
        work->field_19CC = 10;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
    }
    else if ((unsigned int)(work->field_1A34 - 3) < 2)
    {
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        work->field_19D0 = 0;
        work->field_19B8 = 1;
    }
}
void s08b_bunsin2_800D3F5C(Work *work)
{
    if (s08b_bunsin2_800CF54C(work) != 0)
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }
    s08b_bunsin2_800D3B00(work);
    work->field_19B8 = 0;
    if (work->field_1A2C < 0x7D0 && work->field_19AC == 1 && work->field_19CC != 3)
    {
        work->field_19C8 = 0;
        work->field_19CC = 0x18;
        work->field_19D0 = 0;
        work->field_19B8 = 1;
        return;
    }
    if (work->field_1A2C >= 0x1771 && work->field_19CC != 3)
    {
        work->field_19CC = 5;
        work->field_19C8 = 0;
        work->field_19D0 = 0;
        work->field_19B8 = 1;
    }
}
void s08b_bunsin2_800D401C(Work *work)
{
    int next;

    s08b_bunsin2_800D3B00(work);

    if (work->field_19CC != 3 && (next = s08b_bunsin2_800CF150(work)) != 0)
    {
        work->field_19C8 = 6;

        switch (next)
        {
        case 12:
            work->field_19CC = 13;
            break;
        case 13:
            work->field_19CC = 14;
            break;
        case 16:
            work->field_19CC = 17;
            break;
        case 17:
            work->field_19CC = 18;
            break;
        default:
            work->field_19CC = 19;
            break;
        }

        work->field_19D0 = 0;
        work->field_19D4 = 0;
        return;
    }

    work->field_19C0 |= 4;

    if (work->field_1A34 != 0)
    {
        work->field_19C8 = 7;
        work->field_19CC = 0x19;

        if (work->field_1A18 != 0)
        {
            GV_DestroyActor(work->field_1A18);
            work->field_1A18 = 0;
        }

        if (work->field_1A1C != 0)
        {
            GV_DestroyActor(work->field_1A1C);
            work->field_1A1C = 0;
        }

        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}
void s08b_bunsin2_800D4128(Work *work)
{
    int r;

    s08b_bunsin2_800D3B00(work);
    if (work->field_19CC == 3)
    {
        return;
    }
    r = s08b_bunsin2_800CF150(work);
    if (r == 0)
    {
        return;
    }
    work->field_19C8 = 6;
    switch (r)
    {
    case 0xC:
        work->field_19CC = 0xD;
        break;
    case 0xD:
        work->field_19CC = 0xE;
        break;
    case 0x10:
        work->field_19CC = 0x11;
        break;
    case 0x11:
        work->field_19CC = 0x12;
        break;
    default:
        work->field_19CC = 0x13;
        break;
    }
    work->field_19D0 = 0;
    work->field_19D4 = 0;
}
void s08b_bunsin2_800D41DC(Work *work)
{
    switch (work->field_19CC)
    {
    case 10:
        if (s08b_bunsin2_800D093C(work))
        {
            work->field_19CC = 11;
            work->field_19D0 = 0;
        }
        break;

    case 11:
        if (s08b_bunsin2_800D09C4(work))
        {
            work->field_19C8 = 2;
            work->field_19CC = 8;
            work->field_19D0 = 0;
            work->field_19D4 = 0;
        }

        if (work->field_1A2C < 0x3E8)
        {
            work->field_19CC = 12;
            work->field_19D0 = 0;
            work->field_19D4 = 0;
        }
        break;

    case 12:
        if (s08b_bunsin2_800D0F88(work))
        {
            work->field_19C8 = 6;
            work->field_19CC = 14;
            work->field_19D0 = 0;
            work->field_19D4 = 0;
        }
        break;
    }

    if (s08b_bunsin2_800CF464(work))
    {
        work->field_19B8 = 1;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19C0 &= ~2;
    }
}

int s08b_bunsin2_800D42D8(Work *work)
{
    int result;

    switch (work->field_19CC)
    {
    case 13:
        result = s08b_bunsin2_800D1014(work);
        goto completed;
    case 14:
        result = s08b_bunsin2_800D10C4(work);
        goto completed;
    case 15:
        result = s08b_bunsin2_800D1138(work);
        goto completed;
    case 16:
        result = s08b_bunsin2_800D11A8(work);
        goto completed;
    case 17:
        result = s08b_bunsin2_800D1218(work);
        goto completed;
    case 18:
        result = s08b_bunsin2_800D125C(work);
        goto completed;
    case 19:
        result = s08b_bunsin2_800D12A0(work);
completed:
        if (result)
        {
            work->field_19B0 = -1;
            work->field_19CC = 23;
            work->field_19D0 = 0;
        }
        break;
    case 23:
        if (s08b_bunsin2_800D0688(work) >= 6)
        {
            work->field_19D0 = 0;
            return 1;
        }
        work->field_19B0 = 8;
        break;
    }
    return 0;
}

const char s08b_dword_800E3B14[] = {0x0, 0x0, 0x0, 0x0};

void s08b_bunsin2_800D43D8(Work *work)
{
    if (s08b_bunsin2_800CF354(work))
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
        return;
    }
    if (s08b_bunsin2_800D42D8(work) == 0)
    {
        return;
    }
    if (work->field_1A0C != 0)
    {
        s08b_bunsin2_800CDE74(work);
        work->field_19C8 = 1;
        work->field_19CC = 0x1A;
    }
    else
    {
        work->field_19C8 = 0;
        work->field_19CC = 7;
    }
    work->field_19D0 = 0;
    work->field_19D4 = 0;
}
void s08b_bunsin2_800D4460(Work *work)
{
    if (s08b_bunsin2_800CF464(work))
    {
        work->field_19B8 = 1;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19C0 &= ~2;
    }
    else if (s08b_bunsin2_800D42D8(work))
    {
        work->field_19C8 = 4;
        work->field_19CC = 10;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}

void s08b_bunsin2_800D44D0(Work *work)
{
    if (s08b_bunsin2_800CF54C(work))
    {
        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->field_19B8 = 1;
    }
    else if (s08b_bunsin2_800D42D8(work))
    {
        work->field_19C8 = 0;
        work->field_19CC = 7;
        work->field_19D0 = 0;
        work->field_19D4 = 0;
    }
}

void s08b_bunsin2_800D452C(Work *work)
{
    if (s08b_bunsin2_800D42D8(work))
    {
        s08b_dword_800E4340 = 0;
        work->field_19C8 = 7;
        work->field_19CC = 0x17;

        if (work->field_1A18 != 0)
        {
            GV_DestroyActor(work->field_1A18);
            work->field_1A18 = 0;
        }

        if (work->field_1A1C != 0)
        {
            GV_DestroyActor(work->field_1A1C);
            work->field_1A1C = 0;
        }

        work->body.objs->flag &= ~0x80;
        work->field_19D0 = 0;
    }
    else if (work->field_1A34 != 0)
    {
        work->field_19C8 = 7;
        work->field_19CC = 0x19;

        if (work->field_1A18 != 0)
        {
            GV_DestroyActor(work->field_1A18);
            work->field_1A18 = 0;
        }

        if (work->field_1A1C != 0)
        {
            GV_DestroyActor(work->field_1A1C);
            work->field_1A1C = 0;
        }

        work->field_19D0 = 0;
        work->field_19D4 = 0;
        work->body.objs->flag &= ~0x80;
    }
    else
    {
        work->field_19C0 |= 4;
    }
}

void s08b_bunsin2_800D4638(Work *work)
{
    if (s08b_bunsin2_800D42D8(work))
    {
        GV_DestroyActor(work);
        work->field_19D0 = 0;
    }

    if (work->field_19D0 >= 31)
    {
        GV_DestroyActor(work);
    }
}

void s08b_bunsin2_800D468C(Work *work)
{
    int result;

    switch (work->field_19CC)
    {
    case 24:
        s08b_bunsin2_800D0A90(work);
        break;
    case 5:
        s08b_bunsin2_800CFE54(work);
        break;
    case 32:
        s08b_bunsin2_800D0B1C(work);
        break;
    case 20:
        result = s08b_bunsin2_800D12EC(work);
        goto completed;
    case 13:
        result = s08b_bunsin2_800D1014(work);
        goto completed;
    case 17:
        result = s08b_bunsin2_800D1218(work);
        goto completed;
    case 16:
        result = s08b_bunsin2_800D11A8(work);
        goto completed;
    case 19:
        result = s08b_bunsin2_800D12A0(work);
completed:
        if (result)
        {
            work->field_19B0 = -1;
            work->field_19CC = 23;
            work->field_19D0 = 0;
        }
        break;
    case 23:
        s08b_bunsin2_800D0EB8(work);
        break;
    }

    if (work->field_19B0 != 7 && work->field_19D0 != 0)
    {
        if (s08b_bunsin2_800CF254(work))
        {
            work->field_19D0 = 0;
            work->field_19D4 = 0;
            work->field_19B8 = 1;
            return;
        }
    }
    if (GM_DifficultyFlag == 3)
    {
        work->field_19C0 |= 2;
    }
}
void s08b_bunsin2_800D47E0(Work *work)
{
    if (work->field_19CC == 0x15 && s08b_bunsin2_800D1348(work) != 0)
    {
        if (work->field_19E0 < 0xF)
        {
            work->field_19C8 = 1;
            work->field_19CC = 6;
        }
        else
        {
            work->field_19C8 = 7;
            work->field_19CC = 0x1D;
        }
        work->field_19B0 = -1;
        work->field_19D0 = 0;
    }
    if (work->field_1A34 > 2 && work->field_1A34 < 5)
    {
        work->field_19C8 = 7;
        work->field_19CC = 0x17;
        work->field_19D0 = 0;
    }
}
void s08b_bunsin2_800D4884(Work *work)
{
    switch (work->field_19CC)
    {
    case 0:
        if (s08b_bunsin2_800D138C(work))
        {
            work->field_1A04 = 2;
            work->field_19CC = 0x17;
            work->field_19D0 = 0;
        }
        break;
    case 0x16:
        if (s08b_bunsin2_800D1400(work))
        {
            work->field_1A04 = 2;
            work->field_19CC = 0x17;
            work->field_19D0 = 0;
            work->field_19DC = work->field_19DC + 1;
        }
        if (work->field_19D0 == 5)
        {
            work->field_1A04 = 1;
        }
        break;
    case 0x17:
        if (s08b_bunsin2_800D1514(work))
        {
            work->field_19CC = 0x16;
            work->field_19D0 = 0;
        }
        break;
    }

    work->field_1A08 = 1;
    if (work->field_1A34 != 0)
    {
        work->field_1A04 = 3;
        s08b_bunsin2_800CF660(work);
        work->field_19D0 = 0;
    }
}
void s08b_bunsin2_800D4984(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D1CF4(work);
        break;
    case 1:
        s08b_bunsin2_800D31EC(work);
        break;
    case 5:
        s08b_bunsin2_800D468C(work);
        break;
    case 3:
        s08b_bunsin2_800D3BD4(work);
        break;
    case 7:
        s08b_bunsin2_800D21B8(work);
        break;
    case 9:
        s08b_bunsin2_800D231C(work);
        break;
    case 8:
        s08b_bunsin2_800D30E0(work);
        break;
    }
}

void s08b_bunsin2_800D4A34(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D1D44(work);
        break;
    case 1:
        s08b_bunsin2_800D3468(work);
        break;
    case 2:
        s08b_bunsin2_800D3C44(work);
        break;
    case 5:
        s08b_bunsin2_800D3CCC(work);
        break;
    case 6:
        s08b_bunsin2_800D43D8(work);
        break;
    case 7:
        s08b_bunsin2_800D2600(work);
        break;
    case 9:
        s08b_bunsin2_800D2420(work);
        break;
    case 8:
        s08b_bunsin2_800D3064(work);
        break;
    }
}

void s08b_bunsin2_800D4AF4(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D1EC8(work);
        break;
    case 1:
        s08b_bunsin2_800D367C(work);
        break;
    case 2:
        s08b_bunsin2_800D3DBC(work);
        break;
    case 3:
        s08b_bunsin2_800D3EA4(work);
        break;
    case 4:
        s08b_bunsin2_800D41DC(work);
        break;
    case 6:
        s08b_bunsin2_800D4460(work);
        break;
    case 7:
        s08b_bunsin2_800D2860(work);
        break;
    case 9:
        s08b_bunsin2_800D2510(work);
        break;
    case 8:
        s08b_bunsin2_800D2F80(work);
        break;
    }

    s08b_bunsin2_800CDBAC(work);
}
void s08b_bunsin2_800D4BD4(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D1DE0(work);
        break;
    case 1:
        s08b_bunsin2_800D38F0(work);
        break;
    case 3:
        s08b_bunsin2_800D3F5C(work);
        break;
    case 6:
        s08b_bunsin2_800D44D0(work);
        break;
    case 7:
        s08b_bunsin2_800D2AB4(work);
        break;
    case 9:
        s08b_bunsin2_800D29DC(work);
        break;
    case 8:
        s08b_bunsin2_800D2EA0(work);
        break;
    }
}
void s08b_bunsin2_800D4C84(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D1F9C(work);
        break;
    case 2:
        s08b_bunsin2_800D401C(work);
        break;
    case 6:
        s08b_bunsin2_800D452C(work);
        break;
    case 7:
        s08b_bunsin2_800D2BFC(work);
        break;
    }
}
void s08b_bunsin2_800D4D18(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D3160(work);
        break;
    case 2:
        s08b_bunsin2_800D4128(work);
        break;
    case 6:
        s08b_bunsin2_800D4638(work);
        break;
    }
    work->field_19C0 |= 4;
}
void s08b_bunsin2_800D4DA8(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D2104(work);
        break;
    case 1:
        s08b_bunsin2_800D39F8(work);
        break;
    case 6:
        s08b_bunsin2_800D47E0(work);
        break;
    case 7:
        s08b_bunsin2_800D2D3C(work);
        break;
    }
}
void s08b_bunsin2_800D4E3C(Work *work)
{
    switch (work->field_19C8)
    {
    case 0:
        s08b_bunsin2_800D2158(work);
        break;
    case 1:
        s08b_bunsin2_800D3A84(work);
        break;
    case 6:
        s08b_bunsin2_800D4884(work);
        break;
    case 7:
        s08b_bunsin2_800D2DB0(work);
        break;
    }
}
void s08b_bunsin2_800D4ED0(Work *work)
{
    work->field_19B4 = -1;
    work->field_19B0 = -1;
    work->field_19C0 = 0;
    work->field_1A08 = 0;
    work->field_1A98[34] = -1;
    switch (work->field_19C4)
    {
    case 0:
        s08b_bunsin2_800D4984(work);
        break;
    case 1:
        s08b_bunsin2_800D4A34(work);
        break;
    case 2:
        s08b_bunsin2_800D4AF4(work);
        break;
    case 3:
        s08b_bunsin2_800D4BD4(work);
        break;
    case 4:
        s08b_bunsin2_800D4C84(work);
        break;
    case 5:
        s08b_bunsin2_800D4D18(work);
        break;
    case 6:
        s08b_bunsin2_800D4DA8(work);
        break;
    case 7:
        s08b_bunsin2_800D4E3C(work);
        break;
    }
    work->field_19D4++;
}

const char s08b_dword_800E3C48[] = {0x1, 'V', 0x4, 0x0};
const char s08b_dword_800E3C4C[] = {0xb, 0x0, '^', 0x0};
const char s08b_dword_800E3C50[] = {0xb1, 0x1, 0x9, 0x1};
const char s08b_dword_800E3C54[] = {0x0, 0xc, 0x0, 0x4};
const char s08b_dword_800E3C58[] = {'\n', 0x0, 'd', 0x0};
const char s08b_dword_800E3C5C[] = {'d', 0x8, '2', 0x19};
const char s08b_dword_800E3C60[] = {0x14, 0x2, 0x0, 0x1};
const char s08b_dword_800E3C64[] = {0xd, '\n', 0x0, 'd'};
const char s08b_dword_800E3C68[] = {0x0, 'd', 0x8, '2'};
const char s08b_dword_800E3C6C[] = {0x96, 0xaa, 0x2, 0x0};
const char s08b_dword_800E3C70[] = {0x3, '\n', 0xff, 0x9c};
const char s08b_dword_800E3C74[] = {0xff, 0x9c, 0x8, 0xce};
const char s08b_dword_800E3C78[] = {'j', 'V', 0x2, 0x0};
const char s08b_dword_800E3C7C[] = {0x16, '\n', 0x1, ','};
const char s08b_dword_800E3C80[] = {0xfe, 0x98, 0x8, 0xce};
const char s08b_dword_800E3C84[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3C88[] = {0x1, '\n', 0x1, ','};
const char s08b_dword_800E3C8C[] = {0xff, 0xe2, 0x8, 0xce};
const char s08b_dword_800E3C90[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3C94[] = {0x1, '\n', 0x1, ','};
const char s08b_dword_800E3C98[] = {0xff, 0xf4, 0x2, 0x0};
const char s08b_dword_800E3C9C[] = {0x1, '\n', 0xfa, 0xba};
const char s08b_dword_800E3CA0[] = {0x0, 0xf0, 0x2, 0x0};
const char s08b_dword_800E3CA4[] = {0x1, 0xf, 0x1, 0x0};
const char s08b_dword_800E3CA8[] = {0xc, 0x0, 0x4, '\n'};
const char s08b_dword_800E3CAC[] = {0x0, '2', 0x0, '2'};
const char s08b_dword_800E3CB0[] = {0x8, '2', 0x19, 0x14};
const char s08b_dword_800E3CB4[] = {0x2, 0x0, 0x1, 0xd};
const char s08b_dword_800E3CB8[] = {'\n', 0x0, '2', 0x0};
const char s08b_dword_800E3CBC[] = {'2', 0x8, '2', 0x96};
const char s08b_dword_800E3CC0[] = {0xaa, 0x2, 0x0, 0x3};
const char s08b_dword_800E3CC4[] = {'\n', 0xff, 0xce, 0xff};
const char s08b_dword_800E3CC8[] = {0xce, 0x8, 0xce, 'j'};
const char s08b_dword_800E3CCC[] = {'V', 0x2, 0x0, 0x16};
const char s08b_dword_800E3CD0[] = {'\n', 0x0, 0x96, 0xff};
const char s08b_dword_800E3CD4[] = {'L', 0x8, 0xce, 0xe7};
const char s08b_dword_800E3CD8[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3CDC[] = {'\n', 0x0, 0x96, 0xff};
const char s08b_dword_800E3CE0[] = {0xf1, 0x8, 0xce, 0xe7};
const char s08b_dword_800E3CE4[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3CE8[] = {'\n', 0x0, 0x96, 0xff};
const char s08b_dword_800E3CEC[] = {0xfa, 0x2, 0x0, 0x1};
const char s08b_dword_800E3CF0[] = {'\n', 0xfd, ']', 0x0};
const char s08b_dword_800E3CF4[] = {'x', 0x2, 0x0, 0x1};
const char s08b_dword_800E3CF8[] = {0xf, '\n', 0xff, 0xd8};
const char s08b_dword_800E3CFC[] = {0xff, 0xd8, 0x1, 0x0};
const char s08b_dword_800E3D00[] = {0xc, 0x0, 0x4, '\n'};
const char s08b_dword_800E3D04[] = {0x0, 0x19, 0x0, 0x19};
const char s08b_dword_800E3D08[] = {0x8, '2', 0x19, 0x14};
const char s08b_dword_800E3D0C[] = {0x2, 0x0, 0x1, 0xd};
const char s08b_dword_800E3D10[] = {'\n', 0x0, 0x19, 0x0};
const char s08b_dword_800E3D14[] = {0x19, 0x8, '2', 0x96};
const char s08b_dword_800E3D18[] = {0xaa, 0x2, 0x0, 0x3};
const char s08b_dword_800E3D1C[] = {'\n', 0xff, 0xe7, 0xff};
const char s08b_dword_800E3D20[] = {0xe7, 0x8, 0xce, 'j'};
const char s08b_dword_800E3D24[] = {'V', 0x2, 0x0, 0x16};
const char s08b_dword_800E3D28[] = {'\n', 0x0, 'K', 0xff};
const char s08b_dword_800E3D2C[] = {0xa6, 0x8, 0xce, 0xe7};
const char s08b_dword_800E3D30[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3D34[] = {'\n', 0x0, 'K', 0xff};
const char s08b_dword_800E3D38[] = {0xf9, 0x8, 0xce, 0xe7};
const char s08b_dword_800E3D3C[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3D40[] = {'\n', 0x0, 'K', 0xff};
const char s08b_dword_800E3D44[] = {0xf9, 0x2, 0x0, 0x1};
const char s08b_dword_800E3D48[] = {'\n', 0xfe, 0xd4, 0x0};
const char s08b_dword_800E3D4C[] = {'<', 0x2, 0x0, 0x1};
const char s08b_dword_800E3D50[] = {0xf, '\n', 0xff, 0xc4};
const char s08b_dword_800E3D54[] = {0xff, 0xc4, 0x1, 0x0};
const char s08b_dword_800E3D58[] = {0xc, 0x0, 0x4, '\n'};
const char s08b_dword_800E3D5C[] = {0x0, '\n', 0x0, '\n'};
const char s08b_dword_800E3D60[] = {0x8, '2', 0x19, 0x14};
const char s08b_dword_800E3D64[] = {0x2, 0x0, 0x1, 0xd};
const char s08b_dword_800E3D68[] = {'\n', 0x0, '\n', 0x0};
const char s08b_dword_800E3D6C[] = {'\n', 0x8, '2', 0x96};
const char s08b_dword_800E3D70[] = {0xaa, 0x2, 0x0, 0x3};
const char s08b_dword_800E3D74[] = {'\n', 0xff, 0xf6, 0xff};
const char s08b_dword_800E3D78[] = {0xf6, 0x8, 0xce, 'j'};
const char s08b_dword_800E3D7C[] = {'V', 0x2, 0x0, 0x16};
const char s08b_dword_800E3D80[] = {'\n', 0x0, 0x1e, 0xff};
const char s08b_dword_800E3D84[] = {0xdc, 0x8, 0xce, 0xe7};
const char s08b_dword_800E3D88[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3D8C[] = {'\n', 0x0, 0x1e, 0xff};
const char s08b_dword_800E3D90[] = {0xfe, 0x8, 0xce, 0xe7};
const char s08b_dword_800E3D94[] = {0xec, 0x2, 0x0, 0x1};
const char s08b_dword_800E3D98[] = {'\n', 0x0, 0x1e, 0xff};
const char s08b_dword_800E3D9C[] = {0xfe, 0x2, 0x0, 0x1};
const char s08b_dword_800E3DA0[] = {'\n', 0xff, 0xb0, 0x0};
const char s08b_dword_800E3DA4[] = {'\n', 0x2, 0x0, 0x1};
const char s08b_dword_800E3DA8[] = {0xf, 0x0, 0x0, 0x0};
const char s08b_dword_800E3DAC[] = {0x0, 0xf9, 0x3, 0x0};
const char s08b_dword_800E3DB0[] = {0x9, 0x0, '\\', 0x0};
const char s08b_dword_800E3DB4[] = {0xaf, 0x1, 0x0, 0xc};
const char s08b_dword_800E3DB8[] = {0x0, 0x4, '\n', 0x0};
const char s08b_dword_800E3DBC[] = {'d', 0x0, 'd', 0x8};
const char s08b_dword_800E3DC0[] = {'-', '#', 0x14, 0x2};
const char s08b_dword_800E3DC4[] = {0x0, 0x1, 0xd, '\n'};
const char s08b_dword_800E3DC8[] = {0x0, 'd', 0x0, 'd'};
const char s08b_dword_800E3DCC[] = {0x8, 'F', 'n', 0xaa};
const char s08b_dword_800E3DD0[] = {0x2, 0x0, 0x3, '\n'};
const char s08b_dword_800E3DD4[] = {0xff, 0x9c, 0xff, 0x9c};
const char s08b_dword_800E3DD8[] = {0x8, 0xba, 0x92, 'V'};
const char s08b_dword_800E3DDC[] = {0x2, 0x0, 0x16, '\n'};
const char s08b_dword_800E3DE0[] = {0x1, ',', 0xfe, 0x98};
const char s08b_dword_800E3DE4[] = {0x8, 0xd3, 0xdd, 0xec};
const char s08b_dword_800E3DE8[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3DEC[] = {0x1, ',', 0xff, 0xe2};
const char s08b_dword_800E3DF0[] = {0x8, 0xd3, 0xdd, 0xec};
const char s08b_dword_800E3DF4[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3DF8[] = {0x1, ',', 0xff, 0xf4};
const char s08b_dword_800E3DFC[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3E00[] = {0xfa, 0xba, 0x0, 0xf0};
const char s08b_dword_800E3E04[] = {0x2, 0x0, 0x1, 0xf};
const char s08b_dword_800E3E08[] = {0x1, 0x0, 0xc, 0x0};
const char s08b_dword_800E3E0C[] = {0x4, '\n', 0x0, '2'};
const char s08b_dword_800E3E10[] = {0x0, '2', 0x8, '-'};
const char s08b_dword_800E3E14[] = {'#', 0x14, 0x2, 0x0};
const char s08b_dword_800E3E18[] = {0x1, 0xd, '\n', 0x0};
const char s08b_dword_800E3E1C[] = {'2', 0x0, '2', 0x8};
const char s08b_dword_800E3E20[] = {'F', 'n', 0xaa, 0x2};
const char s08b_dword_800E3E24[] = {0x0, 0x3, '\n', 0xff};
const char s08b_dword_800E3E28[] = {0xce, 0xff, 0xce, 0x8};
const char s08b_dword_800E3E2C[] = {0xba, 0x92, 'V', 0x2};
const char s08b_dword_800E3E30[] = {0x0, 0x16, '\n', 0x0};
const char s08b_dword_800E3E34[] = {0x96, 0xff, 'L', 0x8};
const char s08b_dword_800E3E38[] = {0xd3, 0xdd, 0xec, 0x2};
const char s08b_dword_800E3E3C[] = {0x0, 0x1, '\n', 0x0};
const char s08b_dword_800E3E40[] = {0x96, 0xff, 0xf1, 0x8};
const char s08b_dword_800E3E44[] = {0xd3, 0xdd, 0xec, 0x2};
const char s08b_dword_800E3E48[] = {0x0, 0x1, '\n', 0x0};
const char s08b_dword_800E3E4C[] = {0x96, 0xff, 0xfa, 0x2};
const char s08b_dword_800E3E50[] = {0x0, 0x1, '\n', 0xfd};
const char s08b_dword_800E3E54[] = {']', 0x0, 'x', 0x2};
const char s08b_dword_800E3E58[] = {0x0, 0x1, 0xf, 0x1};
const char s08b_dword_800E3E5C[] = {0x0, 0xc, 0x0, 0x4};
const char s08b_dword_800E3E60[] = {'\n', 0x0, 0x19, 0x0};
const char s08b_dword_800E3E64[] = {0x19, 0x8, '2', 0x19};
const char s08b_dword_800E3E68[] = {0x14, 0x2, 0x0, 0x1};
const char s08b_dword_800E3E6C[] = {0xd, '\n', 0x0, 0x19};
const char s08b_dword_800E3E70[] = {0x0, 0x19, 0x8, '2'};
const char s08b_dword_800E3E74[] = {0x96, 0xaa, 0x2, 0x0};
const char s08b_dword_800E3E78[] = {0x3, '\n', 0xff, 0xe7};
const char s08b_dword_800E3E7C[] = {0xff, 0xe7, 0x8, 0xce};
const char s08b_dword_800E3E80[] = {'j', 'V', 0x2, 0x0};
const char s08b_dword_800E3E84[] = {0x16, '\n', 0x0, 'K'};
const char s08b_dword_800E3E88[] = {0xff, 0xa6, 0x8, 0xce};
const char s08b_dword_800E3E8C[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3E90[] = {0x1, '\n', 0x0, 'K'};
const char s08b_dword_800E3E94[] = {0xff, 0xf9, 0x8, 0xce};
const char s08b_dword_800E3E98[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3E9C[] = {0x1, '\n', 0x0, 'K'};
const char s08b_dword_800E3EA0[] = {0xff, 0xf9, 0x2, 0x0};
const char s08b_dword_800E3EA4[] = {0x1, '\n', 0xfe, 0xd4};
const char s08b_dword_800E3EA8[] = {0x0, '<', 0x2, 0x0};
const char s08b_dword_800E3EAC[] = {0x1, 0xf, 0x0, 0x0};
const char s08b_dword_800E3EB0[] = {0x0, 0xf9, 0x3, 0x0};
const char s08b_dword_800E3EB4[] = {0x9, 0x0, '\\', 0x0};
const char s08b_dword_800E3EB8[] = {0xaf, 0x1, 0x0, 0xc};
const char s08b_dword_800E3EBC[] = {0x0, 0x4, '\n', 0x0};
const char s08b_dword_800E3EC0[] = {'d', 0x0, 'd', 0x8};
const char s08b_dword_800E3EC4[] = {0x19, '&', '-', 0x2};
const char s08b_dword_800E3EC8[] = {0x0, 0x1, 0xd, '\n'};
const char s08b_dword_800E3ECC[] = {0x0, 'd', 0x0, 'd'};
const char s08b_dword_800E3ED0[] = {0x8, 0x96, 'b', 'F'};
const char s08b_dword_800E3ED4[] = {0x2, 0x0, 0x3, '\n'};
const char s08b_dword_800E3ED8[] = {0xff, 0x9c, 0xff, 0x9c};
const char s08b_dword_800E3EDC[] = {0x8, 'j', 0x9e, 0xba};
const char s08b_dword_800E3EE0[] = {0x2, 0x0, 0x16, '\n'};
const char s08b_dword_800E3EE4[] = {0x1, ',', 0xfe, 0x98};
const char s08b_dword_800E3EE8[] = {0x8, 0xe7, 0xda, 0xd3};
const char s08b_dword_800E3EEC[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3EF0[] = {0x1, ',', 0xff, 0xe2};
const char s08b_dword_800E3EF4[] = {0x8, 0xe7, 0xda, 0xd3};
const char s08b_dword_800E3EF8[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3EFC[] = {0x1, ',', 0xff, 0xf4};
const char s08b_dword_800E3F00[] = {0x2, 0x0, 0x1, '\n'};
const char s08b_dword_800E3F04[] = {0xfa, 0xba, 0x0, 0xf0};
const char s08b_dword_800E3F08[] = {0x2, 0x0, 0x1, 0xf};
const char s08b_dword_800E3F0C[] = {0x1, 0x0, 0xc, 0x0};
const char s08b_dword_800E3F10[] = {0x4, '\n', 0x0, '2'};
const char s08b_dword_800E3F14[] = {0x0, '2', 0x8, '-'};
const char s08b_dword_800E3F18[] = {'#', 0x14, 0x2, 0x0};
const char s08b_dword_800E3F1C[] = {0x1, 0xd, '\n', 0x0};
const char s08b_dword_800E3F20[] = {'2', 0x0, '2', 0x8};
const char s08b_dword_800E3F24[] = {'F', 'n', 0xaa, 0x2};
const char s08b_dword_800E3F28[] = {0x0, 0x3, '\n', 0xff};
const char s08b_dword_800E3F2C[] = {0xce, 0xff, 0xce, 0x8};
const char s08b_dword_800E3F30[] = {0xba, 0x92, 'V', 0x2};
const char s08b_dword_800E3F34[] = {0x0, 0x16, '\n', 0x0};
const char s08b_dword_800E3F38[] = {0x96, 0xff, 'L', 0x8};
const char s08b_dword_800E3F3C[] = {0xd3, 0xdd, 0xec, 0x2};
const char s08b_dword_800E3F40[] = {0x0, 0x1, '\n', 0x0};
const char s08b_dword_800E3F44[] = {0x96, 0xff, 0xf1, 0x8};
const char s08b_dword_800E3F48[] = {0xd3, 0xdd, 0xec, 0x2};
const char s08b_dword_800E3F4C[] = {0x0, 0x1, '\n', 0x0};
const char s08b_dword_800E3F50[] = {0x96, 0xff, 0xfa, 0x2};
const char s08b_dword_800E3F54[] = {0x0, 0x1, '\n', 0xfd};
const char s08b_dword_800E3F58[] = {']', 0x0, 'x', 0x2};
const char s08b_dword_800E3F5C[] = {0x0, 0x1, 0xf, 0x1};
const char s08b_dword_800E3F60[] = {0x0, 0xc, 0x0, 0x4};
const char s08b_dword_800E3F64[] = {'\n', 0x0, 0x19, 0x0};
const char s08b_dword_800E3F68[] = {0x19, 0x8, '2', 0x19};
const char s08b_dword_800E3F6C[] = {0x14, 0x2, 0x0, 0x1};
const char s08b_dword_800E3F70[] = {0xd, '\n', 0x0, 0x19};
const char s08b_dword_800E3F74[] = {0x0, 0x19, 0x8, '2'};
const char s08b_dword_800E3F78[] = {0x96, 0xaa, 0x2, 0x0};
const char s08b_dword_800E3F7C[] = {0x3, '\n', 0xff, 0xe7};
const char s08b_dword_800E3F80[] = {0xff, 0xe7, 0x8, 0xce};
const char s08b_dword_800E3F84[] = {'j', 'V', 0x2, 0x0};
const char s08b_dword_800E3F88[] = {0x16, '\n', 0x0, 'K'};
const char s08b_dword_800E3F8C[] = {0xff, 0xa6, 0x8, 0xce};
const char s08b_dword_800E3F90[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3F94[] = {0x1, '\n', 0x0, 'K'};
const char s08b_dword_800E3F98[] = {0xff, 0xf9, 0x8, 0xce};
const char s08b_dword_800E3F9C[] = {0xe7, 0xec, 0x2, 0x0};
const char s08b_dword_800E3FA0[] = {0x1, '\n', 0x0, 'K'};
const char s08b_dword_800E3FA4[] = {0xff, 0xf9, 0x2, 0x0};
const char s08b_dword_800E3FA8[] = {0x1, '\n', 0xfe, 0xd4};
const char s08b_dword_800E3FAC[] = {0x0, '<', 0x2, 0x0};
const char s08b_dword_800E3FB0[] = {0x1, 0xf, 0x0, 0x0};
const char s08b_dword_800E3FB4[] = {0x0, 0x4, 0x1, 0x0};
const char s08b_dword_800E3FB8[] = {0x5, 0x2, 0x0, 0x1};
const char s08b_dword_800E3FBC[] = {0xf, 0x0, 0x0, 0x0};


extern ANIMATION      s08b_dword_800C3598;
extern ANIMATION      s08b_dword_800C35B4;
extern ANIMATION      s08b_dword_800C35D0;
extern ANIMATION      s08b_dword_800C35EC;
extern unsigned short s08b_dword_800C3608[4];

void s08b_bunsin2_800D4FBC(DG_OBJ *obj, int type)
{
    PRESCRIPT  pre;
    ANIMATION *anime = NULL;
    SVECTOR   *pos = &pre.pos;

    pos->vx = 0;
    pos->vy = 800;
    pos->vz = 0;
    pre.speed = DG_ZeroVector;
    pre.scr_num = 0;
    pre.s_anim = 0;
    switch (type)
    {
    case 0:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C3598;
        break;
    case 1:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C3598;
        break;
    case 2:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35B4;
        break;
    case 3:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35B4;
        break;
    case 4:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35D0;
        break;
    case 5:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35D0;
        break;
    case 6:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[2];
        anime = &s08b_dword_800C3598;
        pre.scr_num = 1;
        break;
    }
    anime->pre_script = &pre;
    NewAnime((MATRIX *)obj, 0, anime);
}

const char s08b_dword_800E3FDC[] = {0, 0, 0, 0};

void s08b_bunsin2_800D50F0(DG_OBJ *obj, int type)
{
    PRESCRIPT  pre;
    ANIMATION *anime = NULL;
    SVECTOR   *pos = &pre.pos;

    pos->vx = 0;
    pos->vy = 600;
    pos->vz = 0;
    pre.speed = DG_ZeroVector;
    pre.scr_num = 1;
    pre.s_anim = 0;
    switch (type)
    {
    case 0:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C3598;
        break;
    case 1:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C3598;
        break;
    case 2:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35B4;
        break;
    case 3:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35B4;
        break;
    case 4:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35D0;
        break;
    case 5:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35D0;
        break;
    case 6:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[2];
        anime = &s08b_dword_800C3598;
        pre.scr_num = 2;
        break;
    }
    anime->pre_script = &pre;
    NewAnime((MATRIX *)obj, 0, anime);
}

const char s08b_dword_800E3FFC[] = {0, 0, 0, 0};

void s08b_bunsin2_800D5228(DG_OBJ *obj, int type)
{
    PRESCRIPT  pre;
    ANIMATION *anime = NULL;
    SVECTOR   *pos = &pre.pos;

    pos->vx = 0;
    pos->vy = 120;
    pos->vz = 0;
    pre.speed = DG_ZeroVector;
    pre.scr_num = 2;
    pre.s_anim = 0;
    switch (type)
    {
    case 0:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C3598;
        pre.scr_num = 3;
        break;
    case 1:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C3598;
        break;
    case 2:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35B4;
        break;
    case 3:
        s08b_dword_800C35B4.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35B4;
        break;
    case 4:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[0];
        anime = &s08b_dword_800C35D0;
        break;
    case 5:
        s08b_dword_800C35D0.tex = s08b_dword_800C3608[1];
        anime = &s08b_dword_800C35D0;
        break;
    case 6:
        s08b_dword_800C3598.tex = s08b_dword_800C3608[2];
        anime = &s08b_dword_800C3598;
        pre.scr_num = 3;
        break;
    }
    anime->pre_script = &pre;
    NewAnime((MATRIX *)obj, 0, anime);
}

void s08b_bunsin2_800D5364(SVECTOR *pos)
{
    PRESCRIPT pre;

    pre.pos = *pos;
    pre.speed = DG_ZeroVector;
    pre.scr_num = 0;
    pre.s_anim = 0;
    s08b_dword_800C35EC.pre_script = &pre;
    NewAnime(NULL, 0, &s08b_dword_800C35EC);
}

void s08b_bunsin2_800D53E8(int type, int time)
{
    void *screen;

    if (s08b_dword_800C3610 == 0)
    {
        s08b_dword_800C3610 = TRUE;
        s08b_dword_800C3614 = time;
        screen = NewCinemaScreen(time, type);
        s08b_dword_800C3618 = (int)screen;
    }
}
void s08b_bunsin2_800D5434(void)
{
    if (s08b_dword_800C3614 == 0)
    {
        return;
    }
    if (s08b_dword_800C3610 == 0)
    {
        return;
    }
    if (s08b_dword_800C3618 == 0)
    {
        return;
    }
    NewCinemaScreenClose((void *)s08b_dword_800C3618);
    s08b_dword_800C3618 = 0;
    s08b_dword_800C3610 = 0;
}
void s08b_bunsin2_800D5498(void)
{
    int v;

    v = s08b_dword_800C3614;
    if (v != 0)
    {
        v--;
        s08b_dword_800C3614 = v;
        if (v == 0)
        {
            s08b_dword_800C3618 = 0;
            s08b_dword_800C3610 = 0;
        }
    }
}
