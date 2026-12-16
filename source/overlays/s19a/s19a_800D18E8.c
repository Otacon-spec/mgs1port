#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

typedef struct
{
    char pad00[0x20];
    int  alert_mode;
} ZAKO_COMMAND;

extern ZAKO_COMMAND ZAKO14Command;
extern int          GM_PlayerMap;
extern void         AN_Breath(MATRIX *world);

void s14e_800CA5D0(char *work)
{
    int frame;

    if (ZAKO14Command.alert_mode == 1)
    {
        return;
    }

    if (((*(MAP **)(work + 0x4C))->index & GM_PlayerMap) == 0)
    {
        return;
    }

    if (*(short *)(work + 0x8E2) == 20)
    {
        if (*(short *)(work + 0x1AA) == 31)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else if (*(short *)(work + 0x8E2) == 22)
    {
        frame = *(short *)(work + 0x1AA);

        if (frame == 15 || frame == 35 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 74 || frame == 78)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else if (*(short *)(work + 0x8E2) == 19)
    {
        frame = *(short *)(work + 0x1AA);

        if (frame == 30 || frame == 40 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 80 || frame == 90 || frame == 95 ||
            frame == 100 || frame == 105)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else
    {
        if ((GV_Time % 64) == (*(signed char *)(work + 0xB74) * 16))
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
}
