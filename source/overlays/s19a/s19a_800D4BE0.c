#include "common.h"
#include "libgv/libgv.h"

int s14e_800CD218(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);

    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB28) = GV_RandU(8);
    }

    if (time < 9 && (time & 1) == 0)
    {
        *(int *)(work + 0xB38) |= 0x40000;
    }

    if (time >= 12)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}
