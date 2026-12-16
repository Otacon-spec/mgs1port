#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern short s19a_dword_800C38B0[];
extern short linkvarbuf[];
extern void  s19a_800DA728(char *work, int mode, int arg);
extern void  s19b_jlamp2_800D5328(char *work, int time);
extern void  s19b_jlamp2_800D571C(char *work, int time);

void s19a_800DAA9C(char *work, int arg1)
{
    int mode;

    *(int *)(work + 0x944) = 4;

    if (arg1 == 0)
    {
        mode = *(int *)(work + 0x928);
        *(int *)(work + 0x940) = 1;

        if (mode != 1)
        {
            *(int *)(work + 0x928) = 1;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[1], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }

        s19a_800DA728(work, 5, 0);

        if (linkvarbuf[0xB] > 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x28), 0x88);
        }
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        if (*(int *)(work + 0x950) == 0)
        {
            *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D5328;
            *(int *)(work + 0x920) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;

            if (*(int *)(work + 0x928) != 0)
            {
                *(int *)(work + 0x928) = 0;
                GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
                *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
            }

            *(int *)(work + 0x940) = 0;
            *(int *)(work + 0x944) = 0x2D;
        }
        else
        {
            *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D571C;
            *(int *)(work + 0x920) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;
        }
    }
}
