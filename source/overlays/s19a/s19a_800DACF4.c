#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern short s19a_dword_800C38B0[];

void s19b_jlamp2_800D5820(char *work, int flag)
{
    if (flag == 0 && *(int *)(work + 0x928) != 5)
    {
        *(int *)(work + 0x928) = 5;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[5], 0, 4);
        *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
    }
}
