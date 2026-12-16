#include "common.h"
#include "libgv/libgv.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "game/control.h"
#include "linkvar.h"

typedef struct _Work
{
    GV_ACT   actor; 
    CONTROL  control;
    OBJECT   body;
    char     pad_object[0x180 - 0x9C - sizeof(OBJECT)];
    MATRIX   field_180;
    char     pad_1a0[0x1C0 - 0x180 - sizeof(MATRIX)];
    int      field_1C0;
    int      field_1C4;
    u_char   field_1C8;
    char     pad_1c9[0x1CC - 0x1C8 - sizeof(u_char)];
    u_short  field_1CC;
    u_short  field_1CE;
    SVECTOR  field_1D0;
    SVECTOR  field_1D8;
    u_short  field_1E0;
    u_short  field_1E2;
    short    field_1E4;
    char     pad_1e6[0x1E8 - 0x1E6];
    short    field_1E8;
    short    field_1EA;
    short    field_1EC;
    short    field_1EE;
    short    field_1F0;
    short    field_1F2;
    short    field_1F4;
    short    field_1F6;
    SVECTOR  field_1F8;
    u_short  field_200;
    u_short  field_202[8];
    char     pad_212[0x910 - 0x212];
    u_short *field_910;
    u_short  field_914;
    u_short  field_916;
    int      field_918;
    int      field_91C;
    int      field_920;
    DG_PRIM *field_924;
    SVECTOR  field_928;
    RECT     field_930;
    DG_TEX  *field_938;
    int      field_93C[7];
    int      field_958;
    u_short  field_95C;
    char     pad_95e[0x960 - 0x95E];
    int      field_960;
    int      field_964;
    SVECTOR  field_968;
    char     pad_970[0x978 - 0x970];
    short    f978;
    short    f97A;
} Work;

extern void       s11d_hind_800CA6D8(Work *work, int arg1);
extern void      *NewHindBullet(SVECTOR *pos, SVECTOR *trg, int hurt, int damage);
extern int        s11d_dword_800C330C;
extern int        s11d_dword_800C3310;
extern const char s11d_aSocomf_800D1E40[];
extern const char s11d_aInvalidattackmode_800D1E28[];

#define EXEC_LEVEL GV_ACTOR_USER

int s11d_hind_800C976C(short *p, int target, int step)
{
    short val = *p;
    int   diff = target - val;

    if (diff < -step)
    {
        *p = val - step;
    }
    else if (diff > step)
    {
        *p = val + step;
    }
    else
    {
        *p = val + diff;
    }
    return *p == target;
}

void s11d_hind_800C97B8(Work *work)
{
    OBJECT *body;
    int     rot;

    body = &work->body;

    rot = body->rots[1].vy;
    rot = (body->rots[1].vy + work->field_1F4) & 0xFFF;
    body->rots[1].vy = rot;

    rot = body->rots[2].vx;
    rot = (rot + work->field_1F6) & 0xFFF;
    body->rots[2].vx = rot;
}

void s11d_hind_800C97F0(Work *work)
{
    if (work->f978 > 0)
    {
        work->f978--;
        if (work->f978 == 0)
        {
            GM_SeSetMode(&work->control.mov, work->f97A, GM_SEMODE_BOMB);
        }
    }
}

void s11d_hind_800C9838(Work *work)
{
    SVECTOR svec;
    (void)svec;

    if ((GV_Time & 3) == 0)
    {
        GM_SeSetMode(&work->control.mov, 182, GM_SEMODE_BOMB);
    }
}

void s11d_hind_800C9870(Work *work)
{
    int v1 = (work->field_910[3] & 0x300) >> 8;

    if (v1 == 3)
    {
        GV_DestroyActor(work);
        return;
    }

    if (v1 == 1)
    {
        if (*(int *)&work->field_1C8 & 2)
        {
            work->field_1CC = 1;
            work->field_1CE = ((u_char *)work->field_910)[6] >> 5;
            return;
        }
    }
    else if (v1 != 2)
    {
        return;
    }

    work->field_1CC = 0;
    work->field_1CE = 0xFFFF;
    work->field_1C4 = 0;
}

void s11d_hind_800C9908(Work *work, int arg1)
{
    u_short *event;
    int masked;
    int shifted;

    arg1--;
    work->field_914 = arg1;
    event = (u_short *)((char *)work + (arg1 * 256 + 0x210));
    work->field_916 = 1;
    work->field_910 = event;

    masked = event[3] & 0x1F;
    shifted = masked << 5;
    if (shifted != 0)
    {
        work->field_1F0 = shifted;
    }

    if (*(int *)&work->field_1C8 & 0x10)
    {
        *(int *)&work->field_1C8 |= 0x20;
        work->field_958 = 0;
        work->field_1EA = 0;
        work->field_1E8 = 0;
        work->field_1EC = work->control.mov.vy;
    }

    *(int *)&work->field_1C8 &= ~0x80;
    if ((((u_char *)work->field_910)[6] >> 5) == 4)
    {
        *(int *)&work->field_1C8 |= 0x80;
    }
}

void s11d_hind_800C99A8(Work *work)
{
    int a1 = (work->field_910[3] & 0x1C00) >> 10;
    if (a1 == 0)
    {
        a1 = work->field_914 + 1;
    }

    s11d_hind_800C9908(work, a1);
}

void s11d_hind_800C99F4(Work *work)
{
    SVECTOR diff;
    SVECTOR pos;
    SVECTOR target;
    SVECTOR velocity;
    int     len;
    int     dir;
    int     step;

    work->field_918 = 0;
    pos = work->control.mov;
    target = *(SVECTOR *)work->field_910;

    if (*(int *)&work->field_1C8 & 1)
    {
        target.vy = 0;
        pos.vy = 0;
    }

    GV_SubVec3(&target, &pos, &diff);
    len = GV_VecLen3(&diff);
    if (len < work->field_1F0)
    {
        work->field_918 = 1;
    }

    dir = GV_DiffDirS(work->control.turn.vy, GV_VecDir2(&diff));
    if (dir < -24)
    {
        dir = -24;
    }
    else if (dir > 24)
    {
        dir = 24;
    }

    work->control.interp = 15;
    work->control.turn.vy += dir;
    GV_LenVec3(&diff, &velocity, len, work->field_1F0);

    step = work->field_1F0 / 8;
    s11d_hind_800C976C(&work->control.step.vx, velocity.vx, step);
    s11d_hind_800C976C(&work->control.step.vz, velocity.vz, step);

    if (*(int *)&work->field_1C8 & 1)
    {
        len = GM_PlayerPosition.vy - (work->control.mov.vy + work->field_1D8.vy);
        if (len < -128)
        {
            len = -128;
        }
        if (len > 128)
        {
            len = 128;
        }
        work->control.step.vy = len;
    }
    else
    {
        work->control.step.vy = 0;
    }
}

void s11d_hind_800C9B94(Work *work)
{
    CONTROL *control;
    int dir;
    int diff;
    int value;

    control = &work->control;
    dir = GV_DiffDirS(control->turn.vy, control->rot.vy);
    if (dir == 0)
    {
        value = work->field_964;
        if (value < -4)
        {
            work->field_964 = value + 4;
        }
        else if (value > 4)
        {
            work->field_964 = value - 4;
        }
        else
        {
            work->field_964 = 0;
        }
    }
    else if (dir > 0)
    {
        diff = work->field_1F2 - work->field_964;
        if (diff < -16)
        {
            work->field_964 -= 16;
        }
        else if (diff > 16)
        {
            work->field_964 += 16;
        }
        else
        {
            work->field_964 += diff;
        }
    }
    else
    {
        diff = -work->field_1F2 - work->field_964;
        if (diff < -16)
        {
            work->field_964 -= 16;
        }
        else if (diff > 16)
        {
            work->field_964 += 16;
        }
        else
        {
            work->field_964 += diff;
        }
    }

    control->turn.vz += work->field_964;
}
void s11d_hind_800C9C7C(Work *work)
{
    int phase;
    int angle;
    int delta;
    int scaled;

    phase = GV_Time % 64;
    angle = phase * 64;

    delta = rsin(angle);
    delta -= rsin((phase - 1) * 64);
    scaled = delta / 8;
    work->control.step.vy += scaled;

    scaled = rsin(angle) * 48 / 4096;
    work->control.turn.vx = work->field_95C + scaled;

    scaled = rsin(angle) * 80 / 4096;
    work->control.turn.vz = scaled;
}
void s11d_hind_800C9D60(Work *work)
{
    SVECTOR diff;
    SVECTOR pos;
    SVECTOR target;
    int    *params;
    SVECTOR *step;
    SVECTOR *turn;
    int     x;
    int     quot;
    int     scaled;
    int     t;
    int     shifted;
    int     masked;
    int     len;

    params = work->field_93C;
    step = &work->control.step;
    turn = &work->control.turn;

    if (work->field_1E8 > 0)
    {
        x = GV_Time % params[3];
        quot = 0x1000 / params[3];
        t = params[6] * rsin(quot * x);
        x = t >> 12;
        if (t < 0)
        {
            t = t + 4095;
            x = t >> 12;
        }
        turn->vz = x;
    }

    if (work->field_1E8 < 2)
    {
        x = GV_Time % params[1];
        quot = 0x1000 / params[1];
        x = rsin(quot * x) - rsin(quot * (x - 1));
        t = params[4] * x;
        x = t >> 12;
        if (t < 0)
        {
            t = t + 4095;
            x = t >> 12;
        }
        step->vy = x;
    }

    switch (work->field_1E8)
    {
    case 0:
        if (work->field_1EA == 0)
        {
            target = GM_PlayerPosition;
            pos = work->control.mov;
            if (*(int *)&work->field_1C8 & 1)
            {
                target.vy = 0;
                pos.vy = 0;
            }
            else
            {
                target = *(SVECTOR *)&work->field_910[4];
            }
            GV_SubVec3(&target, &pos, &diff);
            work->field_960 = turn->vy + GV_DiffDirS(turn->vy, GV_VecDir2(&diff));
            GV_LenVec3(&diff, &work->field_968, GV_VecLen3(&diff), work->field_1F0);
            work->field_1EA = 1;
        }
        x = s11d_hind_800C976C(&step->vx, 0, work->field_1F0 / 8);
        x += s11d_hind_800C976C(&step->vz, 0, work->field_1F0 / 8);
        x += s11d_hind_800C976C(&turn->vx, 0, 8);
        x += s11d_hind_800C976C(&turn->vy, work->field_960, 0x18);
        x += s11d_hind_800C976C(&turn->vz, 0, 8);
        if (x == 5)
        {
            work->field_1EA = 0;
            work->field_1E8++;
        }
        break;

    case 1:
        if (work->field_1EA == 0)
        {
            s11d_hind_800C9870(work);
            work->field_1EA++;
        }
        work->field_958++;
        if (work->field_958 == params[0])
        {
            work->field_958 = 0;
            work->field_1EA = 0;
            work->field_1E8++;
        }
        x = GV_Time % params[2];
        quot = 0x1000 / params[2];
        scaled = params[5] * rsin(quot * x);
        x = scaled / 4096;
        turn->vx = work->field_95C + x;
        break;

    case 2:
        if (work->field_1EA == 0)
        {
            target = *(SVECTOR *)&work->field_910[4];
            pos = work->control.mov;
            if (*(int *)&work->field_1C8 & 1)
            {
                target.vy = 0;
                pos.vy = 0;
            }
            GV_SubVec3(&target, &pos, &diff);
            work->field_960 = turn->vy + GV_DiffDirS(turn->vy, GV_VecDir2(&diff));
            GV_LenVec3(&diff, &work->field_968, GV_VecLen3(&diff), work->field_1F0);
            work->field_1EA = 1;
        }
        x = s11d_hind_800C976C(&turn->vx, *(int *)&work->field_95C, 8);
        x += s11d_hind_800C976C(&turn->vy, work->field_960, 0x10);
        if (x == 2)
        {
            work->control.interp = 15;
            work->field_910 += 4;
            work->field_916++;
            masked = work->field_910[3] & 0x1F;
            shifted = masked << 5;
            if (shifted != 0)
            {
                work->field_1F0 = shifted;
            }
            *(int *)&work->field_1C8 &= ~0x80;
            if (((u_char *)work->field_910)[6] >> 5 == 4)
            {
                *(int *)&work->field_1C8 |= 0x80;
            }
            *(int *)&work->field_1C8 &= ~0x20;
            if (*(int *)&work->field_1C8 & 0x200)
            {
                work->f97A = work->control.mov.vx < 0 ? 0xBB : 0xBC;
                work->f978 = 0x10;
            }
            *(int *)&work->field_1C8 |= 0x200;
        }
        break;
    }

    if (*(int *)&work->field_1C8 & 1)
    {
        len = GM_PlayerPosition.vy - (work->field_1EC + work->field_1D8.vy);
        if (len < -128)
        {
            len = -128;
        }
        if (len > 128)
        {
            len = 128;
        }
        step->vy += len;
        work->field_1EC += len;
    }
}

void s11d_hind_800CA424(Work *work)
{
    SVECTOR svec_b;
    SVECTOR svec_a;

    if (work->field_1C8 >> 7)
    {
        svec_a = GM_PlayerPosition;
        svec_a.vx = 0;
        GV_SubVec3(&svec_a, &work->control.mov, &svec_b);
        work->control.turn.vy = GV_VecDir2(&svec_b);
    }
}

void s11d_hind_800CA49C(Work *work)
{
    if (work->control.mov.vz < -14000 && work->control.mov.vx >= -3999 && work->control.mov.vx < 3000)
    {
        DG_InvisibleObjs(work->body.objs);
    }
    else
    {
        DG_VisibleObjs(work->body.objs);
    }
}

void s11d_hind_800CA504(Work *work)
{
    GV_MSG *message;
    int     count;
    int     code;
    int     value;
    int     temp;
    int     code_5A47;
    int     code_983F;
    int     code_6A3E;
    int     clear_2;
    int     clear_11;

    if (*(int *)&work->field_1C8 & 4)
    {
        return;
    }

    code_5A47 = 0x5A47;
    if (GM_CurrentWeaponId == WP_Stinger)
    {
        work->field_1CC = 0;
        s11d_hind_800C9908(work, work->field_91C);
        *(int *)&work->field_1C8 |= 4;
        return;
    }

    code_983F = 0x983F;
    code_6A3E = 0x6A3E;
    if (work->control.n_msg == 0)
    {
        return;
    }

    count = work->control.n_msg;
    message = work->control.msg + count - 1;
    if (count <= 0)
    {
        return;
    }

    clear_2 = ~2;
    clear_11 = ~0x11;
    do
    {
        code = message->message[0];
        if (code == code_5A47)
        {
            if (message->message[1] == 0)
            {
                *(int *)&work->field_1C8 &= clear_2;
            }
            else
            {
                *(int *)&work->field_1C8 |= 2;
            }
        }
        else if (code == code_983F)
        {
            if (message->message[1] == 0)
            {
                *(int *)&work->field_1C8 &= clear_11;
            }
            else
            {
                *(int *)&work->field_1C8 |= 1;
            }
        }
        else if (code == code_6A3E)
        {
            value = message->message[1];
            if (value >= 0 || value < work->field_200)
            {
                work->field_1CC = 0;
                s11d_hind_800C9908(work, value);
            }
        }
        else if (code == 0xFFFA)
        {
            temp = message->message[1];
            work->field_1E0 = temp;
            temp = *(int *)&work->field_1C8;
            code = message->message[2];
            temp |= 0x100;
            *(int *)&work->field_1C8 = temp;
            work->field_1E2 = code;
        }

        count--;
        message--;
    } while (count > 0);
}
void s11d_hind_800CA6D8(Work *work, int arg1)
{
    SVECTOR vec;
    int     diff;
    int     range;

    switch (work->field_1CE)
    {
    case 0:
        *(int *)&work->field_1C8 &= ~0x8;
        vec = DG_ZeroVector;
        vec.vz = 30000;
        DG_PutVector(&vec, &work->field_1D0, 1);
        return;

    case 1:
        if (arg1 == 0)
        {
            *(int *)&work->field_1C8 &= ~0x8;
            if ((work->control.rot.vy & 0xFFF) < 0x800)
            {
                work->field_1D0.vx = work->field_1F8.vx;
                work->field_1EE = 0xA0;
            }
            else
            {
                work->field_1D0.vx = work->field_1F8.vy;
                work->field_1EE = -0xA0;
            }
            *(int *)&work->field_1C8 &= ~0x40;
            if (*(int *)&work->field_1C8 & 0x100)
            {
                work->field_1D0.vy = work->field_1E0;
                diff = (short)work->field_1E2 - (short)work->field_1E0;
                if (diff != 0)
                {
                    *(int *)&work->field_1C8 |= 0x40;
                    range = work->field_1F8.vy - work->field_1F8.vx;
                    if (range < 0)
                    {
                        range = work->field_1F8.vx - work->field_1F8.vy;
                    }
                    work->field_1E4 = -diff / (range / 160);
                }
            }
            else
            {
                work->field_1D0.vy = GM_PlayerPosition.vy - 450;
            }
            work->field_1D0.vz = work->field_1F8.vz;
            if (GV_Time & 1)
            {
                if (!(*(int *)&work->field_1C8 & 0x100))
                {
                    *(int *)&work->field_1C8 |= 0x40;
                    range = work->field_1D0.vx - GM_PlayerPosition.vx;
                    if (range < 0)
                    {
                        range = GM_PlayerPosition.vx - work->field_1D0.vx;
                    }
                    work->field_1D0.vy += (range / 160) * 64;
                    work->field_1E4 = 0x40;
                }
            }
            *(int *)&work->field_1C8 &= ~0x100;
        }
        else
        {
            if (*(int *)&work->field_1C8 & 0x40)
            {
                work->field_1D0.vy -= work->field_1E4;
            }
            work->field_1D0.vx += work->field_1EE;
        }
        return;

    case 2:
        if (arg1 == 0)
        {
            *(int *)&work->field_1C8 |= 0x8;
            vec = GM_PlayerPosition;
            vec.vy = GM_PlayerControl->levels[0] - 2000;
            range = GM_PlayerPosition.vz - work->control.mov.vz;
            if (range > 0)
            {
                vec.vz -= 0x960;
            }
            else
            {
                vec.vz += 0x960;
            }
            vec.vx -= work->control.step.vx * 4;
            work->field_1D0 = vec;
        }
        else
        {
            range = GM_PlayerPosition.vz - work->control.mov.vz;
            if (range > 0)
            {
                vec.vz -= 0x960;
            }
            else
            {
                vec.vz += 0x960;
            }
            work->field_1D0.vx += work->control.step.vx / 2;
        }
        return;

    case 3:
        if (arg1 == 0)
        {
            *(int *)&work->field_1C8 |= 0x8;
            vec = GM_PlayerPosition;
            vec.vy = GM_PlayerControl->levels[0] - 2000;
            range = GM_PlayerPosition.vx - work->control.mov.vx;
            if (range > 0)
            {
                vec.vx -= 0x960;
            }
            else
            {
                vec.vx += 0x960;
            }
            vec.vz -= work->control.step.vz * 4;
            work->field_1D0 = vec;
        }
        else
        {
            range = GM_PlayerPosition.vx - work->control.mov.vx;
            if (range > 0)
            {
                vec.vx -= 0x960;
            }
            else
            {
                vec.vx += 0x960;
            }
            work->field_1D0.vz += work->control.step.vz / 2;
        }
        return;

    default:
        printf(s11d_aInvalidattackmode_800D1E28);
        return;
    }
}

void s11d_hind_800CABA8(Work *work, int index)
{
    char     matrix[0x20];
    u_short  coords[3];
    DG_PRIM *prim;
    DG_TEX   *tex;
    int      rand_x;
    int      rand_y;
    int      x;
    int      y;
    int      w;
    int      h;
    POLY_FT4 *pack;

    s11d_hind_800CA6D8(work, index);
    prim = work->field_924;
    prim->type |= 0x100;

    if ((GV_Time & 1) == 0)
    {
        return;
    }

    if (*(short *)((char *)work + 0x1D0) < *(short *)((char *)work + 0x1F8))
    {
        return;
    }
    if (*(short *)((char *)work + 0x1FA) < *(short *)((char *)work + 0x1D0))
    {
        return;
    }

    DG_MovePos((SVECTOR *)((char *)work + 0x1D8));
    ReadRotMatrix((MATRIX *)matrix);

    prim->type &= ~0x100;
    DG_PutPrim(prim);

    rand_x = GV_RandU(0x400) % 2;
    rand_y = GV_RandU(0x400) % 2;
    tex = *(DG_TEX **)((char *)work + 0x938);
    x = tex->off_x;
    w = tex->w;
    y = tex->off_y;
    h = tex->h;

    pack = prim->packs[GV_Time & 1];
    pack->u0 = pack->u2 = x + (w * rand_x) / 2;
    pack->u1 = pack->u3 = x + (w * (rand_x + 1)) / 2 - 1;
    pack->v0 = pack->v1 = y + (h * rand_y) / 2;
    pack->v2 = pack->v3 = y + (h * (rand_y + 1)) / 2 - 1;

    coords[0] = *(u_short *)(matrix + 0x14);
    coords[1] = *(u_short *)(matrix + 0x18);
    coords[2] = *(u_short *)(matrix + 0x1C);
    NewHindBullet(
        (SVECTOR *)coords,
        (SVECTOR *)((char *)work + 0x1D0),
        (*(int *)((char *)work + 0x1C8) & 8) < 1,
        s11d_dword_800C330C);
    GM_SeSetMode((SVECTOR *)((char *)work + 0x20), 0xB4, 1);
}

void s11d_hind_800CAD9C(Work *work)
{
    int masked;
    int shifted;

    s11d_hind_800C99F4(work);
    if (work->field_918 == 0)
    {
        return;
    }

    s11d_hind_800C9870(work);

    if (work->field_916 == work->field_202[work->field_914])
    {
        s11d_hind_800C99A8(work);
        return;
    }

    work->control.interp = 0xF;
    work->field_910 += 4;
    work->field_916++;

    masked = work->field_910[3] & 0x1F;
    shifted = masked << 5;
    if (shifted != 0)
    {
        work->field_1F0 = shifted;
    }

    *(int *)&work->field_1C8 &= ~0x80;
    if ((((u_char *)work->field_910)[6] >> 5) == 4)
    {
        *(int *)&work->field_1C8 |= 0x80;
    }
}

void s11d_hind_800CAE6C(Work *work)
{
    int index;

    s11d_hind_800CA49C(work);
    s11d_hind_800CA504(work);

    if (*(int *)&work->field_1C8 & 0x20)
    {
        s11d_hind_800C9D60(work);
    }
    else
    {
        s11d_hind_800CAD9C(work);
        s11d_hind_800C9C7C(work);
        s11d_hind_800C9B94(work);
    }

    s11d_hind_800CA424(work);
    work->field_924->type |= 0x100;

    if (work->field_1CC == 1)
    {
        index = work->field_1C4;
        work->field_1C4 = index + 1;
        s11d_hind_800CABA8(work, index);
    }

    s11d_hind_800C97F0(work);
}

void s11d_hind_800CAF20(Work *work)
{
    CONTROL *ctrl = &work->control;
    OBJECT  *body = &work->body;

    GM_ActControl(ctrl);
    work->control.mov.vy += work->control.step.vy;
    GM_ActObject2(body);
    DG_GetLightMatrix(&ctrl->mov, &work->field_180);
    s11d_hind_800C97B8(work);
    s11d_hind_800C9838(work);
    s11d_hind_800CAE6C(work);
}

void s11d_hind_800CAF9C(Work *work)
{
    DG_PRIM *prim;

    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    prim = work->field_924;
    if (prim)
    {
        DG_DequeuePrim(prim);
        DG_FreePrim(prim);
    }
}

int s11d_hind_800CAFEC(char *arg0, char *arg1, char *arg2)
{
    unsigned short count;
    int            n;
    short         *d;

    d = (short *)arg2;
    count = *(unsigned short *)arg0;
    *(short *)arg1 = count;
    arg0 = *(char **)(arg0 + 4);
    n = count;
    n--;

    if (n >= 0)
    {
        do
        {
            d[0] = ((unsigned short *)arg0)[0];
            d[1] = ((unsigned short *)arg0)[2];
            d[2] = ((unsigned short *)arg0)[1];
            d[3] = ((unsigned short *)arg0)[3];
            arg0 += 8;
            d += 4;
            n--;
        } while (n >= 0);
    }

    return 0;
}
int s11d_hind_800CB054(Work *work)
{
    HZD_DEF *def;
    HZD_PAT *route;
    int      count;
    u_short *cnt;
    int      i;
    int      vy;

    def = work->control.map->hzd->def;
    route = def->routes;
    count = def->n_routes;
    cnt = work->field_202;
    work->field_200 = count;
    for (i = 0; i < count; i++, route++, cnt++)
    {
        if (s11d_hind_800CAFEC((char *)route, (char *)cnt, (char *)work + (i * 0x100 + 0x210)) < 0)
        {
            return -1;
        }
    }
    work->field_1F0 = 0x20;
    if (!GCL_GetOption('r'))
    {
        return -1;
    }
    s11d_hind_800C9908(work, GCL_StrToInt(GCL_NextStr()));
    vy = work->control.mov.vy;
    work->control.mov = *(SVECTOR *)work->field_910;
    work->control.mov.vy = vy;
    work->field_918 = 0;
    *(int *)&work->field_1C8 &= ~0x20;
    return 0;
}
int s11d_hind_800CB178(Work *work)
{
    DG_PRIM  *prim;
    DG_TEX   *tex;
    POLY_FT4 *pack;
    RECT     *rect;
    int       i;

    rect = &work->field_930;
    rect->x = rect->y = 0x190;
    rect->w = rect->h = 0x320;
    work->field_928 = DG_ZeroVector;

    prim = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_POLY_FT4, 1, &work->field_928, rect);
    work->field_924 = prim;
    if (prim == NULL)
    {
        return -1;
    }

    work->field_938 = DG_GetTexture(GV_StrCode(s11d_aSocomf_800D1E40));
    tex = work->field_938;

    for (i = 0; i < 2; i++)
    {
        pack = (POLY_FT4 *)prim->packs[i];
        setPolyFT4(pack);
        setRGB0(pack, 0x80, 0x80, 0x80);
        setSemiTrans(pack, 1);
        pack->u1 = pack->u3 = (tex->w + 1) / 2 + (pack->u0 = pack->u2 = tex->off_x) - 1;
        pack->v2 = pack->v3 = (tex->h + 1) / 2 + (pack->v0 = pack->v1 = tex->off_y) - 1;
        pack->tpage = tex->tpage;
        pack->clut = tex->clut;
        pack->tpage &= ~0x60;
        pack->tpage |= 0x20;
    }

    prim->type |= 0x100;
    return 0;
}

void s11d_hind_800CB310(Work *work)
{
    int *p;
    int  i;
    u_char *param;

    if (!GCL_GetOption('h'))
    {
        return;
    }

    i = 0;
    p = work->field_93C;
    while ((param = GCL_NextStr()))
    {
        if (i == 7)
        {
            break;
        }
        *p = GCL_StrToInt(param);
        p++;
        i++;
    }

    *(int *)&work->field_1C8 |= 0x10;
}

int s11d_hind_800CB3A0(Work *work, int name, int where)
{
    CONTROL *control = &work->control;
    OBJECT  *object;
    char    *str;
    int      diff;
    int      i;

    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }
    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, 1);
    GM_ConfigControlTrapCheck(control);
    GM_ConfigControlHazard(control, 0, -2, -2);
    control->seg_flag = 2;

    str = GCL_GetOption('m');
    if (str == NULL)
    {
        return -1;
    }
    object = &work->body;
    GM_InitObject(object, GCL_StrToInt(str), 0x2D, 0);
    GM_ConfigObjectJoint(object);
    GM_ConfigObjectLight(object, &work->field_180);

    work->field_1CE = 1;
    work->field_1CC = 0;
    work->field_1D0 = DG_ZeroVector;
    *(int *)&work->field_1C8 = 0;
    work->field_1C0 = 0;
    work->field_1C4 = 0;
    work->field_1EA = 0;
    work->field_1E8 = 0;
    work->field_1EE = 0;
    work->field_1EC = 0;

    if (GCL_GetOption('w'))
    {
        work->field_1F4 = GCL_StrToInt(GCL_NextStr());
        work->field_1F6 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_1F4 = 0;
        work->field_1F6 = 0;
    }

    if (GCL_GetOption('s'))
    {
        if (GCL_StrToInt(GCL_NextStr()))
        {
            *(int *)&work->field_1C8 |= 1;
        }
    }

    if (GCL_GetOption('x'))
    {
        *(int *)&work->field_95C = control->turn.vx = GCL_StrToInt(GCL_NextStr());
    }

    if (GCL_GetOption('z'))
    {
        work->field_1F2 = GCL_StrToInt(GCL_NextStr());
    }

    str = GCL_GetOption('b');
    if (str)
    {
        GCL_StrToSV(str, (short *)&work->field_1F8);
    }
    else
    {
        work->field_1F8 = DG_ZeroVector;
    }

    str = GCL_GetOption('e');
    if (str)
    {
        work->field_920 = GCL_StrToInt(str);
    }
    else
    {
        work->field_920 = -1;
    }

    if (GCL_GetOption('g'))
    {
        GCL_StrToSV(GCL_NextStr(), (short *)&work->field_1D8);
    }
    else
    {
        work->field_1D8 = *(SVECTOR *)&s11d_dword_800C3310;
    }

    if (GCL_GetOption('a'))
    {
        work->field_91C = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_91C = 0;
    }

    if (s11d_hind_800CB054(work) < 0)
    {
        return -1;
    }
    if (s11d_hind_800CB178(work) < 0)
    {
        return -1;
    }
    s11d_hind_800CB310(work);

    diff = GM_DifficultyFlag;
    if (diff < 0)
    {
        diff = 0;
    }

    if (GCL_GetOption('y'))
    {
        for (i = 0; i < diff; i++)
        {
            GCL_GetNextInt();
        }
        s11d_dword_800C330C = GCL_GetNextInt();
    }
    return 0;
}

void *NewHind(int name, int where)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work == NULL)
    {
        return NULL;
    }

    GV_SetNamedActor(work, s11d_hind_800CAF20, s11d_hind_800CAF9C, "hind.c");

    if (s11d_hind_800CB3A0(work, name, where) < 0)
    {
        GV_DestroyActor(work);
        return NULL;
    }

    return work;
}
