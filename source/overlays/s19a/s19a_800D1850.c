#include "common.h"
#include "game/game.h"

void s14e_800CA538(char *work)
{
    int a, b;
    int action;
    int frame;
    int id;

    id = *(signed char *)(work + 0xB74);
    action = *(short *)(work + 0x8E0);
    frame = *(short *)(work + 0x192);

    a = ((signed char)(id % 4)) * 2 + 0xA0;
    b = ((signed char)(id % 4)) * 2 + 0xA1;

    if (action == 1)
    {
        if (frame == 22)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), b);
        }
        else if (frame == 11)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), a);
        }
    }
    else if (action == 2)
    {
        if (frame == 16)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), b);
        }
        else if (frame == 8)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), a);
        }
    }
}
