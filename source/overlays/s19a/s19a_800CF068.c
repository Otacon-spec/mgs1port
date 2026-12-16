#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern short          s19a_dword_800C35B4[];
extern unsigned short ZAKO14_EYE_LENGTH;
extern SVECTOR        GM_PlayerPosition;
extern void          *NewGrenadeEnemy(CONTROL *control, OBJECT *parent, int num_parent, u_long *flags, SVECTOR *pos, int side);
extern int            s10a_800CA358(char *work);
extern void           s10a_800CAB78(char *work, int time);

void s14e_800C7CD0(char *work, int time)
{
    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 7;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[7], 0, 4);
        *(void **)(work + 0xB54) = NewGrenadeEnemy((CONTROL *)(work + 0x20), (OBJECT *)(work + 0x9C), 9, (u_long *)(work + 0xB50), &GM_PlayerPosition, 2);
    }

    if (time >= 5)
    {
        *(int *)(work + 0xB50) |= 1;
    }

    if (time == 0x11)
    {
        GM_SeSet((SVECTOR *)(work + 0x20), 0x2C);
    }

    if (time == 0x2D)
    {
        *(int *)(work + 0xB50) |= 4;
    }

    if (s10a_800CA358(work) != 0)
    {
        GV_DestroyActor(*(GV_ACT **)(work + 0xB54));
        return;
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        GV_DestroyActor(*(GV_ACT **)(work + 0xB54));
        *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
