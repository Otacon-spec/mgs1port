#include "game/game.h"

extern int  s19a_800DB950(void *work);
extern void s19b_jeep_sne_800D4500(void *work, int flag);

void s19b_jeep_sne_800D4488(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 8;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 8, 0, 0);
    }
    if (!s19a_800DB950(work) && !(*(int *)(work + 0x800) & 0x20000))
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4500;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}
