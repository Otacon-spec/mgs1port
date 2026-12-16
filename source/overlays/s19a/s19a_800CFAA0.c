#include "common.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern int   s10a_800CA358(char *work);
extern void  s14e_800C8898(char *work, int time);

void s14e_800C8748(char *work, int time)
{
    SVECTOR *mov;
    int      base;

    mov = (SVECTOR *)(work + 0x20);

    *(short *)(work + 0x8E6) = 0;
    *(short *)(work + 0xB8C) = 0;
    *(int *)(work + 0xB6C) |= 8;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 32;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[32], 0, 4);
        (*(TARGET **)(work + 0x900))->faint = 0;
    }

    if (s10a_800CA358(work) != 0)
    {
        return;
    }

    base = 10;

    if (time == base)
    {
        *(int *)(work + 0x8DC) = 1;
        *(short *)(work + 0x8E0) = 37;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[37], 0, 4);
    }
    else
    {
        (*(TARGET **)(work + 0x900))->class |= 0x9F;
    }

    if (time == base + 24)
    {
        GM_SeSet(mov, 81);
    }

    if (time == base + 46)
    {
        GM_SeSet(mov, 51);
    }

    if (time < base + 50)
    {
        return;
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8898;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
