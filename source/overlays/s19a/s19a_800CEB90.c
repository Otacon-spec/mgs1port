#include "common.h"
#include "game/game.h"

extern short s19a_dword_800C35B4[];
extern int   s10a_800CA358(char *work);
extern void  s14e_800C8898(void);

void s14e_800C77F8(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x8DC) = 3;
        *(short *)(work + 0x8E0) = 0x23;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[35], 0, 4);
    }

    if (!s10a_800CA358(work) && *(short *)(work + 0xB6) != 0)
    {
        *(int *)(work + 0xB40) = 0;
        *(void **)(work + 0x8EC) = (void *)s14e_800C8898;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}
