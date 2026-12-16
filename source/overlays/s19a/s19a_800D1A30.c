#include "common.h"
#include "libgv/libgv.h"

extern SVECTOR GM_PlayerPosition;
extern void NewLSight(SVECTOR *a0, void *a1, int a2);

void s14e_800CA718(char *work)
{
    if (*(short *)(work + 0xB8E) == 2)
    {
        NewLSight(&GM_PlayerPosition, work + 0x20, 0x8F);
    }
}
