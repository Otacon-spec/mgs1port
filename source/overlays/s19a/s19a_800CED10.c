#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern short          s19a_dword_800C35B4[];
extern unsigned short ZAKO14_EYE_LENGTH;
extern void           s10a_800CA640(char *work, int time);
extern void           s10a_800CACFC(char *work, int time);
extern void           s10a_800CA3B4(char *work);
extern int            s10a_800CA358(char *work);
extern void           s14e_800C7B9C(char *work, int time);
extern void           s14e_800C7CD0(char *work, int time);
extern void           s14e_800C7E28(char *work, int time);

void s10a_800CAB78(char *work, int time)
{
    int press;

    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    press = *(int *)(work + 0xB38);
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        if (press & 0x10000)
        {
            *(short *)(work + 0x8E0) = 3;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[3], 0, 4);
        }
        else
        {
            *(short *)(work + 0x8E0) = 5;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[5], 0, 4);
        }

        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), (SVECTOR *)(work + 0x724));
    }

    s10a_800CA3B4(work);

    if (s10a_800CA358(work) != 0)
    {
        return;
    }

    if (!(press & 0x30000))
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return;
    }

    if (press & 0x40000)
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CACFC;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    if (press & 0x80000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7B9C;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return;
    }

    if (press & 0x100000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7CD0;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    if (press & 0x200000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7E28;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    *(short *)(work + 0x6E) = *(unsigned short *)(work + 0xB48);
    *(short *)(work + 0xB88) = *(unsigned short *)(work + 0x2A);
}
