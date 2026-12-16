#include "common.h"
#include "game/game.h"

extern short          s19a_dword_800C35B4[];
extern unsigned short ZAKO14_EYE_LENGTH;
extern int            s10a_800CA358(char *work);
extern int            s10a_800CB370(char *work, int idx);
extern void           s10a_800CAB78(char *work, int time);

void s14e_800C7B9C(char *work, int time)
{
    SVECTOR *rot;

    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 5;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[5], 0, 4);
        *(short *)(work + 0x6E) = *(short *)(work + 0xB48);
    }

    if (s10a_800CA358(work))
    {
        return;
    }

    if (time >= 16)
    {
        rot = (SVECTOR *)(work + 0x28);
        if (time < 31)
        {
            rot->vy = (rot->vy - 0x20) & 0xFFF;
        }
        else if (time < 61)
        {
            rot->vy = (rot->vy + 0x20) & 0xFFF;
        }
        else if (time < 76)
        {
            rot->vy = (rot->vy - 0x20) & 0xFFF;
        }

        if ((time & 1) == 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x2E);
            s10a_800CB370(work, 3);
        }

        if (time >= 77)
        {
            *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }

        *(short *)(work + 0x6E) = rot->vy;
    }
}
