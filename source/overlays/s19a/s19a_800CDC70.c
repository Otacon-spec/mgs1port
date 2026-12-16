#include "common.h"
#include "game/game.h"

extern void s19a_800CF340(void);
extern void s19a_800CF6B8(void);

int s14e_800C6A34(char *work)
{
    TARGET *target;

    target = *(TARGET **)(work + 0x900);
    if (target->damaged & 2)
    {
        if (target->a_mode == 0x24)
        {
            *(void **)(work + 0x8EC) = (void *)s19a_800CF340;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
        else
        {
            *(void **)(work + 0x8EC) = (void *)s19a_800CF6B8;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}
