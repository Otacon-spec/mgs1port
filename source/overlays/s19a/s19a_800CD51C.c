#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"

extern void s19a_800D659C(int id);

void s14e_800C6028(char *work)
{
    s19a_800D659C(*(signed char *)(work + 0xB74));
    GM_FreeControl((CONTROL *)(work + 0x20));
    GM_FreeObject((OBJECT *)(work + 0x9C));
    GM_FreeObject((OBJECT *)(work + 0x7A4));
    GM_FreeTarget(*(TARGET **)(work + 0x900));
    GV_DestroyActor(*(GV_ACT **)(work + 0xAF8));
    GV_DestroyActor(*(GV_ACT **)(work + 0xAF0));
    GM_FreeHomingTarget(*(void **)(work + 0x9DC));
}
