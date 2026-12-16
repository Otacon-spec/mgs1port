#include "common.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern int   s10a_800CA358(char *work);
extern void  s10a_800CA640(void);

void s11a_800CB964(char *work, int flag)
{
    *(short *)(work + 0xB8C) = 0;

    if (flag == 0)
    {
        *(short *)(work + 0x8E0) = 0x15;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[21], 0, 4);
    }

    if (!s10a_800CA358(work))
    {
        (*(TARGET **)(work + 0x900))->class |= 0x9F;
        if (*(short *)(work + 0xB6) != 0)
        {
            *(int *)(work + 0x8FC) = 1;
            *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
    }
}
