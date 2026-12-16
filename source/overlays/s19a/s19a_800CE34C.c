#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern OBJECT *GM_PlayerBody;

void s10a_800CA3B4(char *work)
{
    int dy;
    int ang;
    int val;

    dy = GM_PlayerBody->objs->objs[6].world.t[1] - ((OBJECT *)(work + 0x9C))->objs->objs[6].world.t[1];
    ang = (ratan2(*(int *)(work + 0xC28), dy) & 0xFFF) - 0x400;
    val = GV_NearExp8(*(short *)(work + 0x734), ang);
    *(short *)(work + 0x734) = val;
    *(short *)(work + 0x754) = val;
    if (val < 0)
    {
        *(short *)(work + 0x75C) = val * 3;
    }
    else
    {
        *(short *)(work + 0x75C) = (val * 3) / 2;
    }
}
