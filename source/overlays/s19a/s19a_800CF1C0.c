#include "common.h"
#include "game/game.h"

extern short          s19a_dword_800C35B4[];
extern unsigned short ZAKO14_EYE_LENGTH;
extern int            s03d_800CDE1C(char *work);
extern int            s10a_800CA358(char *work);
extern void           s10a_800CAB78(char *work, int time);

void s14e_800C7E28(char *work, int time)
{
    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 8;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[8], 0, 0);
    }

    if (time == 3)
    {
        if (s03d_800CDE1C(work))
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x25);
        }
    }

    *(short *)(work + 0x6E) = *(unsigned short *)(work + 0xC2C);

    if (s10a_800CA358(work) == 0 && *(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
