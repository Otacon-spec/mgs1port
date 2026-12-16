#include "common.h"
#include "game/game.h"

typedef struct
{
    int   field_0;
    int   field_4;
    int   field_8;
    void *work;
} WATCHER;

typedef struct
{
    char    pad00[0x90];
    WATCHER watchers[8];
} ZAKO_COMMAND;

extern ZAKO_COMMAND ZAKO14Command;
extern SVECTOR      ZAKO14_NO_POINT;
extern void         s19a_800CE134(char *work);
extern void         s10a_800CA640(char *work, int time);

void s14e_800C95B8(char *work, int time)
{
    *(int *)(work + 0xB6C) |= 0x40;

    if (time == 0)
    {
        *(int *)(work + 0x9E4) = 0;
        *(SVECTOR *)(work + 0x20) = ZAKO14_NO_POINT;
        ZAKO14Command.watchers[*(signed char *)(work + 0xB74)].field_4 = 1;

        if (*(short *)(work + 0xC3C) == 0)
        {
            GM_EnemyKillCount++;
        }
    }

    if (ZAKO14Command.watchers[*(signed char *)(work + 0xB74)].field_4 == 2)
    {
        s19a_800CE134(work);

        *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
