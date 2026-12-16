#include "common.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern void  s19a_800D073C(void);

void s14e_800C86D4(char *work, int flag)
{
    if (flag == 0)
    {
        *(short *)(work + 0x8E0) = 0x26;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[38], 0, 4);
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s19a_800D073C;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
