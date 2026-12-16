/* Metal Gear REX demo actor (mgrex.c) - tail of the mgrex core TU. */
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "menu/menuman.h"
#include "game/game.h"
#include "game/target.h"
#include "takabe/thing.h"

typedef struct
{
    /* 0x0000 */ GV_ACT         actor;
    /* 0x0020 */ SVECTOR        field_0020;
    /* 0x0028 */ short          pad_0028;
    /* 0x002A */ short          field_002A;
    /* 0x002C */ char           pad_002C[0x70];
    /* 0x009C */ OBJECT         body[3];
    /* 0x0348 */ char           pad_0348[0x40];
    /* 0x0388 */ int            field_0388;
    /* 0x038C */ char           pad_038C[0x19C];
    /* 0x0528 */ TARGET        *target;
    /* 0x052C */ char           pad_052C[0x98];
    /* 0x05C4 */ int            field_05C4;
    /* 0x05C8 */ char           pad_05C8[0x144];
    /* 0x070C */ int            field_070C;
    /* 0x0710 */ char           pad_0710[0x10];
    /* 0x0720 */ int            field_0720;
    /* 0x0724 */ int            field_0724;
    /* 0x0728 */ char           pad_0728[0x103C];
    /* 0x1764 */ int            proc_a;
    /* 0x1768 */ int            proc_b;
    /* 0x176C */ char           pad_176C[0x28];
    /* 0x1794 */ OBJECT         body3;
    /* 0x1878 */ char           pad_1878[0xD8];
    /* 0x1950 */ int            field_1950;
    /* 0x1954 */ char           pad_1954[0xC];
    /* 0x1960 */ int            field_1960;
    /* 0x1964 */ int            field_1964;
    /* 0x1968 */ int            field_1968;
    /* 0x196C */ int            field_196C;
    /* 0x1970 */ char           pad_1970[0x10];
    /* 0x1980 */ int            field_1980;
    /* 0x1984 */ char           pad_1984[0x8];
    /* 0x198C */ short          field_198C;
    /* 0x198E */ short          field_198E;
    /* 0x1990 */ char           pad_1990[0x9C];
    /* 0x1A2C */ SVECTOR        field_1A2C;
    /* 0x1A34 */ char           pad_1A34[0x30];
    /* 0x1A64 */ int            field_1A64;
    /* 0x1A68 */ char           pad_1A68[0x40];
    /* 0x1AA8 */ int            field_1AA8;
    /* 0x1AAC */ int            pad_1AAC;
    /* 0x1AB0 */ MENU_BAR_CONF  field_1AB0;
    /* 0x1ABC */ int            field_1ABC;
    /* 0x1AC0 */ int            field_1AC0;
    /* 0x1AC4 */ int            field_1AC4;
    /* 0x1AC8 */ int            pad_1AC8;
    /* 0x1ACC */ int            field_1ACC;
    /* 0x1AD0 */ char           pad_1AD0[0x28];
} MGRexWork;

/* 16-byte / 8-byte units used to back up the whole actor state. */
typedef struct { int d[4]; } SAVE16;
typedef struct { int d[2]; } SAVE8;

extern char    s17a_800C36D4[];
int     s17a_800C522C = 0;
SVECTOR s17a_800C5230 = { 0, -2990, 500 };
SVECTOR s17a_800C5238 = { 0, -600, 300 };
SVECTOR s17a_800C5240 = { 0, -2459, 907 };

SVECTOR s17a_800C5248[ 14 ] = {
    { -320, 0, -780, 113 },
    { -780, 0, -1490, 227 },
    { -1360, 0, -1970, 341 },
    { -2040, 0, -1960, 455 },
    { -2100, 0, -1550, 568 },
    { -1910, 0, -1200, 682 },
    { 320, 0, -860, -113 },
    { 790, 0, -1530, -227 },
    { 1380, 0, -1970, -341 },
    { 2050, 0, -1960, -455 },
    { 1620, 0, -1610, -568 },
    { 2430, 0, -1460, -682 },
    { 0, 0, 5000, 0 },
    { 0, 0, -5000, 0 },
};
int s17a_800C52B8 = 0;

int SECTION(".bss") s17a_800E5E58;
int SECTION(".bss") s17a_800E5E5C;          /* unreferenced */

extern void s17a_800DEBB4(MGRexWork *work, int action, int arg);

extern void *s17a_800DD1F8(MATRIX *mat, SVECTOR *offset, SVECTOR *vec, int time);
extern void *s17a_800DC7C4(MATRIX *world);

void s17a_800DB478(MGRexWork *work)
{
    SAVE16 *src;
    SAVE16 *dst;
    SAVE16 *end;

    work->field_0724 = -1;
    if (work->field_1960 != 0)
    {
        s17a_800DEBB4(work, 0xB, 0);
    }

    MENU_DrawBar2(0x1C, 1500 * work->field_1AC0 / work->field_1ABC,
                  1500 * work->field_1AC4 / work->field_1ABC, 0x5DC,
                  &work->field_1AB0);

    if (++work->field_1AA8 < 0x28)
    {
        return;
    }
    if (GM_GameOverTimer != 0)
    {
        s17a_800DEBB4(work, 0, 0);
        return;
    }

    THING_Msg_SendMessage(0x62FE, 0x71F1);
    THING_Msg_SendMessage(0x7169, 0x3223);
    work->field_0720 = 0;

    dst = (SAVE16 *)s17a_800C36D4;
    src = (SAVE16 *)work;
    end = (SAVE16 *)((char *)work + 0x1AF0);
    do
    {
        *dst++ = *src++;
    } while ((int *)src != (int *)end);
    *(SAVE8 *)dst = *(SAVE8 *)src;

    GV_DestroyActor(&work->actor);
    GM_GameStatus &= ~0x8000;
    GCL_ExecProc(work->proc_b, NULL);
}

void s17a_800DB63C(MGRexWork *work)
{
    SVECTOR vec;

    if (work->field_1964 >= 0x12D)
    {
        work->field_1A2C = GM_PlayerPosition;
        work->field_196C = 1;
    }

    if (work->field_1964 == 0xB4)
    {
        s17a_800DEBB4(work, 0, 0);
    }
    else if (work->field_1964 == 0x10E)
    {
        vec.vx = *(u_short *)&work->body[0].objs->objs[3].world.t[0];
        vec.vy = *(u_short *)&work->body[0].objs->objs[3].world.t[1];
        vec.vz = *(u_short *)&work->body[0].objs->objs[3].world.t[2];
        GM_SeSetPan(&vec, 0xB1, 0x3F);
    }

    if (work->field_1964 == 0x78)
    {
        GM_SeSetMode(&work->field_0020, 0xB3, 1);
    }
}

void s17a_800DB728(MGRexWork *work)
{
    SVECTOR  vec;
    GV_MSG  *msg;
    int      count;

    if (work->target == NULL)
    {
        work->target = GM_AllocTarget();
        vec.vx = 0x190;
        vec.vy = 0x258;
        vec.vz = 0x190;
        GM_SetTarget(work->target, 0x94, 2, &vec);
        GM_SetPowerTarget(work->target, 1, -1, work->field_05C4, 0,
                          &DG_ZeroVector);
    }

    vec.vx = *(u_short *)&work->body3.objs->objs[1].world.t[0];
    vec.vy = *(u_short *)&work->body3.objs->objs[1].world.t[1];
    vec.vz = *(u_short *)&work->body3.objs->objs[1].world.t[2];
    GM_MoveTarget(work->target, &vec);

    count = GV_ReceiveMessage(work->field_0388, &msg);
    if (count > 0)
    {
        do
        {
            if (msg->message[0] == 0x3223)
            {
                GM_FreeTarget(work->target);
                GV_DestroyActor(&work->actor);
                break;
            }
            msg++;
            count--;
        } while (count > 0);
    }
}

void s17a_800DB854(void)
{
}

void s17a_800DB85C(MGRexWork *work)
{
    SVECTOR  vec;
    SVECTOR  vec2;
    MATRIX  *mat;
    DG_OBJ  *pos;
    int      flags;
    int      se;
    int      snd;

    flags = work->field_1ACC;
    mat = &work->body[1].objs->objs[8].world;

    if (flags & 1)
    {
        if (mat->t[1] >= 0x2EF)
        {
            work->field_1ACC &= ~1;
        }
    }
    else if (mat->t[1] < 0x2EF)
    {
        work->field_1ACC |= 1;
        vec.vx = *(u_short *)&mat->t[0];
        vec.vy = *(u_short *)&mat->t[1];
        vec.vz = *(u_short *)&mat->t[2];
        if (work->field_1950 == 7 || work->field_1950 == 9)
        {
            se = 0xC0;
        }
        else
        {
            se = 0xB8;
        }
        GM_SeSetMode(&vec, se, 1);
        vec.vy = -0x7D00;
        GM_SetNoise(0xFF, 0x10, &vec);
    }

    mat = &work->body[2].objs->objs[8].world;
    if (flags & 2)
    {
        if (mat->t[1] >= 0x2EF)
        {
            work->field_1ACC &= ~2;
        }
    }
    else if (mat->t[1] < 0x2EF)
    {
        work->field_1ACC |= 2;
        vec2.vx = *(u_short *)&mat->t[0];
        vec2.vy = *(u_short *)&mat->t[1];
        vec2.vz = *(u_short *)&mat->t[2];
        if (work->field_1950 == 8 || work->field_1950 == 9)
        {
            se = 0xC0;
        }
        else
        {
            se = 0xB8;
        }
        GM_SeSetMode(&vec2, se, 1);
        vec2.vy = -0x7D00;
        GM_SetNoise(0xFF, 0x10, &vec2);
    }

    pos = NULL;
    snd = 0;
    if (work->body[1].action2 == 0x2D)
    {
        if (work->body[1].m_ctrl->info2.frame == 0)
        {
            snd = 1;
            pos = &work->body[1].objs->objs[12];
        }
        if (work->body[1].m_ctrl->info2.frame == 5)
        {
            snd = 1;
            pos = &work->body[1].objs->objs[10];
        }
    }
    if (work->body[2].action2 == 0x2E)
    {
        if (work->body[2].m_ctrl->info2.frame == 0)
        {
            snd = 1;
            pos = &work->body[2].objs->objs[12];
        }
        if (work->body[2].m_ctrl->info2.frame == 5)
        {
            snd = 1;
            pos = &work->body[2].objs->objs[10];
        }
    }
    if (snd)
    {
        vec.vx = *(u_short *)&pos->world.t[0];
        vec.vy = *(u_short *)&pos->world.t[1];
        vec.vz = *(u_short *)&pos->world.t[2];
        GM_SeSetMode(&vec, 0xC6, 1);
    }

    if (work->field_196C < 3)
    {
        if ((work->field_1ACC & 4) && work->field_1980 != 2)
        {
            work->field_1ACC &= ~4;
            s17a_800C522C += GV_PassageTime;
            if (s17a_800C522C >= 6)
            {
                vec.vx = *(u_short *)&work->body[0].objs->objs[6].world.t[0];
                vec.vy = *(u_short *)&work->body[0].objs->objs[6].world.t[1];
                vec.vz = *(u_short *)&work->body[0].objs->objs[6].world.t[2];
                s17a_800C522C = 0;
                GM_SeSetMode(&vec, 0xC7, 1);
            }
        }
    }
}

void s17a_800DBC24(MGRexWork *work)
{
    MATRIX mtx;
    MATRIX mat;

    if (work->body[0].action == 0x30)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x3B)
        {
            s17a_800DD1F8(&work->body[1].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 0x1E);
            s17a_800DD1F8(&work->body[2].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 0x1E);
        }
    }
    if (work->body[0].action == 0xC)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x12)
        {
            s17a_800DD1F8(&work->body[1].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 8);
            s17a_800DD1F8(&work->body[2].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 8);
        }
    }
    if (work->body[0].action == 9)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x18)
        {
            s17a_800DD1F8(&work->body[1].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 0xA);
            s17a_800DD1F8(&work->body[2].objs->objs[7].world,
                          &s17a_800C5230, &s17a_800C5238, 0xA);
        }
    }

    if (work->body[1].action == 0xD)
    {
        if (work->body[1].m_ctrl->info1.frame >= 0x19)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;
            if (s17a_800E5E58 == 1)
            {
                DG_SetPos(&work->body[1].objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&work->body[1].objs->objs[12].world);
            }
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0xC8, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);
        }
        if (work->field_1A64 == 0x19)
        {
            DG_SetPos(&work->body[1].objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);

            DG_SetPos(&work->body[1].objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);
        }
    }

    if (work->body[2].action == 0xE)
    {
        if (work->body[2].m_ctrl->info1.frame >= 0x19)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;
            if (s17a_800E5E58 != 0)
            {
                DG_SetPos(&work->body[2].objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&work->body[2].objs->objs[12].world);
            }
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0xC8, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);
        }
        if (work->field_1A64 == 0x19)
        {
            DG_SetPos(&work->body[2].objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);

            DG_SetPos(&work->body[2].objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            s17a_800DC7C4(&mtx);
        }
    }
}
