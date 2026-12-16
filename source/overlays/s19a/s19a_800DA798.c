#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern void *NewPadVibration(unsigned char *data, int mode);
extern unsigned char s19a_dword_800C38C0[];
extern unsigned char s19a_dword_800C38C4[];
extern void s19a_800DAA9C(void);

int s19b_jlamp2_800D50F4(char *work)
{
    TARGET *target;

    target = *(TARGET **)(work + 0x910);
    if (target->damaged & 4)
    {
        *(SVECTOR *)((char *)target + 0x2C) = DG_ZeroVector;
        *(void **)(work + 0x918) = (void *)s19a_800DAA9C;
        *(int *)(work + 0x920) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        *(short *)((char *)target + 0x28) = 0;
        target->damaged = 0;
        NewPadVibration(s19a_dword_800C38C0, 1);
        NewPadVibration(s19a_dword_800C38C4, 2);
        return 1;
    }
    return 0;
}
