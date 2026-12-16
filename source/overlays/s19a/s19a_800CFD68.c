#include "common.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern void  s19a_800D1638(char *work);
extern void  s19a_800D073C(char *work, int time);

void s14e_800C8A10(char *work, int time)
{
    if (time == 0)
    {
        if (*(int *)(work + 0x8DC) < 3)
        {
            *(short *)(work + 0x8E0) = 0x2E;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[46], 0, 4);
        }
        else
        {
            *(short *)(work + 0x8E0) = 0x2F;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[47], 0, 4);
        }

        GM_SeSet((SVECTOR *)(work + 0x20), 0x36);
    }

    if (time == 4)
    {
        s19a_800D1638(work);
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
