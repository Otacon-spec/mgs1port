#include "game/game.h"

extern int  GM_GameStatus;
extern void s14e_800C8748(void);

int s14e_800C6DB0(char *work)
{
    if (GM_GameStatus & 2)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8748;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return 1;
    }

    return 0;
}
