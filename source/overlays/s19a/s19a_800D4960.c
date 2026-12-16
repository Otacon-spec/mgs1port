#include "common.h"
#include "libgv/libgv.h"

int s14e_800CD0FC(char *work, int dist)
{
    SVECTOR diff;
    int     dx, dz;

    dx = *(short *)(work + 0xBDC) - *(short *)(work + 0x20);
    diff.vx = dx;
    dz = *(short *)(work + 0xBE0) - *(short *)(work + 0x24);
    diff.vz = dz;

    if (dx > -dist && dx < dist && dz > -dist && dz < dist)
    {
        return 1;
    }

    *(short *)(work + 0xB48) = GV_VecDir2(&diff);
    (*(int *)(work + 0xB28))++;
    return 0;
}
