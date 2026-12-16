#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern void *Takabe_MakeElevatorPreshade(int a0, void *a1);

void s15c_dyncon_800D3EBC(OBJECT *obj, int id, int flag)
{
    GV_ZeroMemory(obj, sizeof(OBJECT));
    obj->flag = flag;
    obj->map_name = GM_CurrentMap;
    obj->objs = Takabe_MakeElevatorPreshade(id, GM_GetMap(GM_CurrentMap)->lit);
}
