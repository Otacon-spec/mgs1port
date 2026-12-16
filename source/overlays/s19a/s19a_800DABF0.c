#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern short         s19a_dword_800C38B0[];
extern unsigned char s19a_dword_800C38CC[];
extern unsigned char s19a_dword_800C38D0[];
extern void          Voicesys_800CE310(void);
extern void          Voicesys_800CE5F8(int a0, int a1);
extern void          Voicesys_800CE734(void);
extern void          s19b_jlamp2_800D5820(void *work, int flag);
extern void         *NewPadVibration(unsigned char *data, int mode);
extern int           GM_GameOverTimer;

void s19b_jlamp2_800D571C(char *work, int time)
{
    if (time == 0)
    {
        if (*(int *)(work + 0x928) != 4)
        {
            *(int *)(work + 0x928) = 4;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[4], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
        Voicesys_800CE310();
        Voicesys_800CE5F8(12, 1);
        Voicesys_800CE734();
    }

    if (time == 0x3D)
    {
        NewPadVibration(s19a_dword_800C38CC, 1);
        NewPadVibration(s19a_dword_800C38D0, 2);
        GM_SeSetMode((SVECTOR *)(work + 0x28), 0x33, 1);
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        GM_GameOverTimer = 1;
        *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D5820;
        *(int *)(work + 0x920) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}
