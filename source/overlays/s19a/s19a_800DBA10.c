#include "game/game.h"

extern void s19a_800DB950(void *work);

void s19b_jeep_sne_800D424C(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 0;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0, 0, 4);
    }
    s19a_800DB950(work);
}
