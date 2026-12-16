#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern int   s19a_800CDCFC(char *work);
extern void  s14e_800C8A10(char *work, int time);
extern void  s19a_800CFE30(char *work, int time);

void s14e_800C8898(char *work, int time)
{
    int x;

    *(int *)(work + 0xB6C) |= 0x20;

    if (time == 0)
    {
        if (*(int *)(work + 0x8DC) < 3)
        {
            if (*(int *)(work + 0x8DC) == 1)
            {
                *(short *)(work + 0x8E0) = 0x29;
                GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[41], 0, 4);
            }
            else
            {
                *(short *)(work + 0x8E0) = 0x27;
                GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[39], 0, 4);
            }
        }
        else
        {
            *(short *)(work + 0x8E0) = 0x28;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[40], 0, 4);
        }

        x = (short)(*(short *)(work + 0x20) % 30);
        if (x < 0)
        {
            x = -x;
        }
        *(short *)(work + 0xB5A) = x + 10;
    }

    if (s19a_800CDCFC(work))
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8A10;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
    else if (*(short *)(work + 0xB5A) < time)
    {
        if ((*(TARGET **)(work + 0x900))->faint <= 0)
        {
            (*(TARGET **)(work + 0x900))->faint = *(unsigned short *)(work + 0xB80);
        }

        *(void **)(work + 0x8EC) = (void *)s19a_800CFE30;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
