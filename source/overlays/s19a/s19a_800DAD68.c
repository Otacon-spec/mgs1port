#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern short s19a_dword_800C38B0[];
extern void  s19b_jlamp2_800D5328(char *work, int time);

void s19b_jlamp2_800D5894(char *work)
{
    void (*fn)(char *, int);
    int old;

    (*(TARGET **)(work + 0x910))->class = 1;

    old = *(int *)(work + 0x920);
    fn = (void (*)(char *, int))*(int *)(work + 0x918);
    *(int *)(work + 0x920) = old + 1;

    if (fn == NULL)
    {
        fn = s19b_jlamp2_800D5328;
        *(void **)(work + 0x918) = (void *)fn;

        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }

    fn(work, old);

    if (GM_PlayerStatus & 0x800000)
    {
        (*(TARGET **)(work + 0x910))->class = 1;
    }
}
