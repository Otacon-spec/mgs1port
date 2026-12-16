#include "common.h"
#include "libhzd/libhzd.h"
#include "game/game.h"

extern void s10a_800CC480(char *work);
extern int  s14e_800CD0FC(char *work, int dist);

int s14e_800CD184(char *work)
{
    int addr;

    s10a_800CC480(work);
    if ((*(MAP **)(work + 0x4C))->index != *(int *)(work + 0xBF4))
    {
        return -1;
    }

    if (*(int *)(work + 0xB28) & 0x10)
    {
        addr = HZD_GetAddress((*(MAP **)(work + 0x4C))->hzd, (SVECTOR *)(work + 0x20), -1);
        *(int *)(work + 0xC08) = addr;
        if (HZD_ReachTo((*(MAP **)(work + 0x4C))->hzd, addr, *(int *)(work + 0xBF0)) >= 2)
        {
            return -1;
        }
    }

    return s14e_800CD0FC(work, 1500);
}
