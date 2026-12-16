#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern short s19a_dword_800C38B0[];
extern int   s19a_800DA840(char *work);
extern void  s19a_800DA8A0(char *work);

void s19b_jlamp2_800D5328(char *work, int time)
{
    int flags;

    flags = *(int *)(work + 0x92C);

    if (s19a_800DA840(work) != 0)
    {
        return;
    }

    if (flags & 1)
    {
        s19a_800DA8A0(work);
    }

    if (time == 0)
    {
        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }

    if (flags & 2)
    {
        if (*(int *)(work + 0x928) != 2)
        {
            *(int *)(work + 0x928) = 2;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[2], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
    else if (flags & 4)
    {
        if (*(int *)(work + 0x928) != 3)
        {
            *(int *)(work + 0x928) = 3;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[3], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
    else
    {
        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
}
