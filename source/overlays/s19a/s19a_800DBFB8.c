#include "game/game.h"

extern void s19b_jeep_sne_800D424C(void *work, int flag);

void s19b_jeep_sne_800D46D4(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 13;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 13, 0, 4);
        GM_SeSet((SVECTOR *)(work + 0x28), *(short *)(work + 0x818));
    }
    if (*(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}
