#include "libgv/libgv.h"

int s14e_800C6F40(int a0, int a1)
{
    int diff;

    if (a1 < 0 || a0 < 0)
    {
        return 0;
    }

    diff = GV_DiffDirS(a0, a1);
    if (diff < -0x380 || diff > 0x380)
    {
        return 0;
    }

    if (diff >= 0)
    {
        return 1;
    }

    return 2;
}
