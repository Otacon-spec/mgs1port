/* s19a_800DBA54.c */
#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* pjeep/gate .bss state (asm/overlays/s19a/s19a_bss_800E0E10.s) */
extern int  s19a_dword_800E0E18;
extern int  s19a_dword_800E0E1C;

extern void s19b_jeep_sne_800D424C(char *work, int flag);

void s19a_800DBB44(char *work, int mode);

void s19a_800DBA54(char *work, int mode)
{
    SVECTOR svec;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0xE;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0xE, 0, 4);
    }

    if (mode == 1)
    {
        svec.vx = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[0];
        svec.vy = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[1];
        svec.vz = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB2);
    }

    if ((mode & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        if (*(int *)(work + 0x800) & 0x10000)
        {
            *(void **)(work + 0x7EC) = (void *)s19a_800DBB44;
            *(int *)(work + 0x7F4) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;
        }
        else
        {
            *(int *)(work + 0x7F4) = 0;
        }
    }
}

void s19a_800DBB44(char *work, int mode)
{
    SVECTOR svec;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0xE;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0xE, 0, 4);
    }

    if (mode == 1)
    {
        svec.vx = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[0];
        svec.vy = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[1];
        svec.vz = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB1);
    }

    if ((mode & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        s19a_dword_800E0E18 = 1;
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}

void s19a_800DBC28(char *work, int mode)
{
    SVECTOR vec;
    int     ang;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0, 0, 4);
    }

    GV_SubVec3(&GM_PlayerPosition, (SVECTOR *)(work + 0x28), &vec);

    ang = -ratan2(vec.vz, vec.vx) - *(short *)(work + 0x32);
    ang &= 0xFFF;
    if (ang & 0x800)
    {
        ang -= 0x1000;
    }
    if (ang < -0x400)
    {
        ang = -0x400;
    }
    if (ang > 0x400)
    {
        ang = 0x400;
    }

    *(int *)(work + 0x7E4) = ang;

    if (!(*(int *)(work + 0x800) & 0x2000))
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        *(int *)(work + 0x7E4) = 0;
    }
}
