#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern void s14e_800CA49C(char *work, int flag);
extern int  s19a_800D3FC0(char *work);
extern int  NextAsiato(void *hdl, int idx);

int s19a_800D49E8(SVECTOR *a, SVECTOR *b, int r)
{
    int dx;
    int dz;

    dx = a->vx - b->vx;
    dz = a->vz - b->vz;

    if (dx > -r || dx < r || dz > -r || dz < r)
    {
        return 0;
    }

    return 1;
}

int s19a_800D4A3C(char *work)
{
    if (*(int *)(work + 0xB28) == 0x14)
    {
        s14e_800CA49C(work, 5);
        *(short *)(work + 0xB4A) = 0xF4;
    }

    return s19a_800D3FC0(work) != 0;
}

int s19a_800D4A88(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 4;

    time = *(int *)(work + 0xB28);

    if (time == 0x14)
    {
        s14e_800CA49C(work, 5);
        *(short *)(work + 0xB4A) = 0xF2;
    }

    time = *(int *)(work + 0xB28);

    if ((unsigned int)time >= 0x79)
    {
        return 1;
    }

    *(int *)(work + 0xB28) = time + 1;
    return 0;
}

int s19a_800D4AF8(char *work)
{
    int idx;

    idx = NextAsiato(*(void **)(*(int *)(work + 0x4C) + 8), *(signed char *)(work + 0xB9C));

    if (idx >= 0)
    {
        *(signed char *)(work + 0xB9C) = idx;
        return 1;
    }

    *(signed char *)(work + 0xB9C) = -1;
    return 0;
}
