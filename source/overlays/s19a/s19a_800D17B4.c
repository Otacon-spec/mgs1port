#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern int   GM_PlayerMap;
extern void *AN_Unknown_800CA1EC(MATRIX *world, int flag);

void s14e_800CA49C(char *work, int flag)
{
    MATRIX *world;

    if (((*(MAP **)(work + 0x4C))->index & GM_PlayerMap) != 0)
    {
        world = &((OBJECT *)(work + 0x9C))->objs->objs[6].world;
        if (flag == 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x53);
        }
        if (*(int *)(work + 0xB68) != 0)
        {
            GV_DestroyActor(*(GV_ACT **)(work + 0xB60));
        }
        *(void **)(work + 0xB60) = AN_Unknown_800CA1EC(world, flag);
        *(int *)(work + 0xB68) = 30;
    }
}
